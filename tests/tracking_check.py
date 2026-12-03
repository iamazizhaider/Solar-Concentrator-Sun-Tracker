"""Compiles the motor move and homing blocks from esp32-controller/main/http_server.c and steps_required
from stepper_motor.c on the host, with mock motors that turn in whole microsteps. Checks that the mirror
ends every update within half a motor microstep of the angles from get_concentrator_position, so rounding
errors do not build up.

Motor polarity follows the firmware: homing turns both axes CW towards the origin angles, so CW lowers
azimuth and raises zenith, and CCW does the opposite.

Run: python3 tests/tracking_check.py   (needs a C compiler available as cc)
"""
import os, re, subprocess, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
MAIN = os.path.join(HERE, "..", "esp32-controller", "main")
S = tempfile.mkdtemp()
read = lambda f: open(os.path.join(MAIN, f), errors="replace").read().replace('\r', '')
spa, h, http = read("spa.c"), read("spa.h"), read("http_server.c")

def define(text, name):
    return '#define %s %s\n' % (name, re.search(r'^#define\s+%s\s+(\S+)' % name, text, re.M).group(1))

defs = ''.join(define(h, k) for k in ('PI', 'CON_X', 'CON_Y', 'CON_Z', 'REC_X', 'REC_Y', 'REC_Z'))
defs += ''.join(define(read("dependencies.h"), k) for k in
                ('x_axis_origin', 'y_axis_origin', 'SUN_TRACKING_MODE', 'NIGHT_STOW_MODE'))
motor_h = read("stepper_motor.h")
defs += ''.join(define(motor_h, k) for k in ('CW_DIR', 'CCW_DIR'))
defs += ''.join(re.search(r'^#define\s+%s\s+.*$' % k, motor_h, re.M).group(0).split('//')[0] + '\n' for k in
                ('STEP_ANGLE', 'STEP_ANGLE_MICROSTEP', 'SMALL_GEAR_TEETH', 'LARGE_GEAR_TEETH', 'GEAR_RATIO'))
motor = read("stepper_motor.c")
start = motor.index('unsigned long int steps_required')
steps_fn = motor[start:motor.index('void Homing_X_Axis')]
protos = '\n'.join(l for l in h.splitlines() if l.startswith(('double ', 'int ', 'uint16_t ')))
body = spa[spa.index('double deg_to_rad'):spa.index('char* get_time_string')]

send = http[http.index('esp_err_t send_data_handler'):]
move = send[send.index('// Move the system according'):send.index('return ESP_OK;')]
home = http[http.index('esp_err_t homing_btn_handler'):]
home = home[home.index('if (homing_req) {'):home.index('return ESP_OK;')]

main = r'''
static double curr_zenith, curr_azimuth, zenith_to_move, azimuth_to_move, con_zenith, con_azimuthal;
static double pos_zen, pos_az;                       /* where the mock mirror really is */
static int current_mode, isStopped, homing_req, moves;
static int x_axis_steps, x_axis_running, y_axis_steps, y_axis_running;
/* mirror angle turned by one motor microstep */
#define QUANTUM (STEP_ANGLE_MICROSTEP / GEAR_RATIO)
#define TOLERANCE (QUANTUM / 2 + 1e-6)
''' + steps_fn + r'''
/* the firmware's pulse counter always lets at least one pulse through once a move starts */
static double turned_by(double d){ if (d < 0) exit(2); unsigned long int n = steps_required(d); return (n ? n : 1) * QUANTUM; }
static void move_stepper_x(double d, int dir){ pos_az  += dir == CCW_DIR ? turned_by(d) : -turned_by(d); moves++; }
static void move_stepper_y(double d, int dir){ pos_zen += dir == CCW_DIR ? -turned_by(d) : turned_by(d); moves++; }
static void Homing(void){ pos_zen = y_axis_origin; pos_az = x_axis_origin; }
#define vTaskDelay(x)
static void update(void){
''' + move + '''}
static void press_home(void){
''' + home + r'''}
static void fail(const char *why, int day, int t){
 printf("FAIL: %s (day %d, %02d:%02d) mirror zen %.2f az %.2f, wanted zen %.2f az %.2f\n",
        why, day, t/60, t%60, pos_zen, pos_az, con_zenith, con_azimuthal); exit(1); }
int main(void){
 int months[] = {3, 6, 9, 12}, checked = 0;
 for (int i = 0; i < 4; i++){
  Homing(); curr_zenith = y_axis_origin; curr_azimuth = x_axis_origin;
  for (int day = 21; day <= 23; day++){              /* consecutive days without homing in between */
   for (int t = 5*60; t < 20*60; t += 10){
    Data x = {0};
    x.date.month = months[i]; x.date.day = day; x.date.year = 24; x.time.hour = t/60; x.time.minute = t%60;
    x.coordinates.latitude = 31.5f; x.coordinates.longitude = 74.3f;
    get_concentrator_position(&x);
    if (x.con_pos.elevation_angle == 0 && x.con_pos.azimuthal_angle == 0) continue;   /* night */
    con_zenith = x.con_pos.zenith_angle; con_azimuthal = x.con_pos.azimuthal_angle;
    current_mode = SUN_TRACKING_MODE; isStopped = 0; update(); checked++;
    if (fabs(pos_zen - con_zenith) > TOLERANCE || fabs(pos_az - con_azimuthal) > TOLERANCE) fail("mirror not at target", day, t);
    if (pos_zen > y_axis_origin + TOLERANCE || pos_az < x_axis_origin - TOLERANCE) fail("past home position", day, t);
   }
  }
 }
 /* no movement at night or while stopped */
 con_zenith = 30; con_azimuthal = 120; moves = 0;
 current_mode = NIGHT_STOW_MODE; isStopped = 0; update();
 current_mode = SUN_TRACKING_MODE; isStopped = 1; update();
 if (moves) fail("moved when it should not", 0, 0);
 /* the Home button returns the mirror to the origin; the next update must still land on target */
 isStopped = 0; update(); homing_req = 1; press_home(); update();
 if (fabs(pos_zen - con_zenith) > TOLERANCE || fabs(pos_az - con_azimuthal) > TOLERANCE) fail("wrong position after Home button", 0, 0);
 printf("R PASS: mirror within %.4f deg of target after %d tracking updates, at night, when stopped and after homing\n", QUANTUM / 2, checked);
 return 0; }
'''
open(S + '/t.c', 'w').write('#include <stdio.h>\n#include <stdlib.h>\n#include <stdbool.h>\n#include <stdint.h>\n#include <math.h>\n' + defs
    + '#include "%s"\n' % os.path.abspath(os.path.join(MAIN, "typedef_structs.h")) + protos + '\n' + body + main)
subprocess.run(['cc', '-O1', '-w', S + '/t.c', '-o', S + '/t', '-lm'], check=True)
r = subprocess.run([S + '/t'], capture_output=True, text=True)
for line in r.stdout.split('\n'):
    if line.startswith(('R ', 'FAIL')):
        print(line[2:] if line.startswith('R ') else line)
raise SystemExit(r.returncode)
