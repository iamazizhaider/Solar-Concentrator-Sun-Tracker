"""Compiles get_concentrator_position from esp32-controller/main on the host and checks the law of
reflection: sunlight hitting a mirror set to the computed angles must leave towards the receiver.

Run: python3 tests/mirror_angle_check.py   (needs a C compiler available as cc)
"""
import math, os, subprocess, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
MAIN = os.path.join(HERE, "..", "esp32-controller", "main")
S = tempfile.mkdtemp()
read = lambda f: open(os.path.join(MAIN, f), errors="replace").read()
src, h = read("spa.c"), read("spa.h")
body = src[src.index('double deg_to_rad'):src.index('char* get_time_string')]
defs = {l.split()[1]: l.split()[2] for l in h.splitlines() if l.startswith('#define') and len(l.split()) >= 3}
keys = ('PI', 'CON_X', 'CON_Y', 'CON_Z', 'REC_X', 'REC_Y', 'REC_Z')
protos = '\n'.join(l for l in h.splitlines() if l.startswith(('double ', 'int ', 'uint16_t ')))
main = '''
int main(void){ int m,d,H,M; double lat,lon;
 while(scanf("%d %d %d %d %lf %lf",&m,&d,&H,&M,&lat,&lon)==6){ Data x={0};
  x.date.month=m; x.date.day=d; x.date.year=2024; x.time.hour=H; x.time.minute=M;
  x.coordinates.latitude=lat; x.coordinates.longitude=lon; get_concentrator_position(&x);
  printf("R %.9f %.9f %.9f %.9f %.9f\\n", x.sun_position.elevation_angle, x.sun_position.azimuthal_angle,
         x.con_pos.elevation_angle, x.con_pos.azimuthal_angle, x.con_pos.zenith_angle); } return 0; }
'''
open(S + '/t.c', 'w').write('#include <stdio.h>\n#include <stdlib.h>\n#include <stdint.h>\n#include <math.h>\n'
    + ''.join('#define %s %s\n' % (k, defs[k]) for k in keys)
    + '#include "%s"\n' % os.path.abspath(os.path.join(MAIN, "typedef_structs.h")) + protos + '\n' + body + main)
subprocess.run(['cc', '-O1', '-w', S + '/t.c', '-o', S + '/t', '-lm'], check=True)
cases = [(m, 21, H, M, 31.5, 74.3) for m in range(1, 13) for H in range(6, 20) for M in (0, 30)]
inp = ''.join('%d %d %d %d %f %f\n' % c for c in cases)
rows = [list(map(float, l.split()[1:])) for l in
        subprocess.run([S + '/t'], input=inp, capture_output=True, text=True, check=True).stdout.split('\n') if l.startswith('R ')]
assert len(rows) == len(cases)

def vec(el, az):  # (east, north, up) from elevation and compass azimuth in degrees
    el, az = math.radians(el), math.radians(az)
    return (math.cos(el) * math.sin(az), math.cos(el) * math.cos(az), math.sin(el))

# spa.h positions use the same axes as the sun vector in spa.c: x points west, y south, z up
d = [float(defs['REC_' + a]) - float(defs['CON_' + a]) for a in 'XYZ']
L = math.sqrt(sum(v * v for v in d))
target = (-d[0] / L, -d[1] / L, d[2] / L)

worst, count, azimuths = 0.0, 0, []
for sun_el, sun_az, el, az, zen in rows:
    if sun_el == 0 and sun_az == 0:  # night: no mirror target
        continue
    s, n = vec(sun_el, sun_az), vec(el, az)
    k = 2 * sum(a * b for a, b in zip(s, n))
    out = [k * b - a for a, b in zip(s, n)]
    err = math.degrees(math.acos(max(-1, min(1, sum(a * b for a, b in zip(out, target))))))
    worst, count = max(worst, err), count + 1
    azimuths.append(az)
    assert abs(el + zen - 90) < 1e-6 and 0 <= az < 360
assert count > 200, count
print('%d daytime samples, mirror azimuth %.1f to %.1f deg, worst miss %.4f deg' % (count, min(azimuths), max(azimuths), worst))
assert worst < 0.01, "reflected sunlight misses the receiver"
print("PASS: reflected sunlight points at the receiver")
