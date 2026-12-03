"""Compiles the sun position functions from esp32-controller/main on the host and compares them
with NOAA solar formulas at 12 sample times for 31.5 N, 74.3 E (UTC+5).

Run: python3 tests/sun_position_check.py   (needs a C compiler available as cc)
"""
import math, os, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
MAIN = os.path.join(HERE, "..", "esp32-controller", "main")
S = tempfile.mkdtemp()
src = open(os.path.join(MAIN, "spa.c"), errors="replace").read()
body = src[src.index('double deg_to_rad'):src.index('double* Solar_pos_calc')]
h = open(os.path.join(MAIN, "spa.h"), errors="replace").read()
defs = '\n'.join(l for l in h.splitlines() if l.startswith('#define') and any(k in l for k in ('PI', 'CON_', 'REC_')))
main = '''
int main(void){ double lat=31.5, lon=74.3; int m,d,H;
 while(scanf("%d %d %d",&m,&d,&H)==3){ double t=get_time(H,0,0); int n=get_number_of_days(m,d);
  double e=calc_EoT(calc_fractional_year(t,n)), ha=calc_HourAngle(t,e,lon), dec=calc_declination_angle(n);
  double z=calc_Zenith_angle(dec,lat,ha), el=calc_Solar_elev_angle(z), az=calc_Solar_azimuthal_angle(dec,lat,el,ha);
  printf("%f %f %f %f %f\\n", el, az, calc_sunrise(lon,dec,lat,e), calc_solarnoon(lon,e), calc_sunset(lon,dec,lat,e)); } return 0; }
'''
open(S + '/t.c', 'w').write('#include <stdio.h>\n#include <stdint.h>\n#include <math.h>\n' + defs + '\n' + body + main)
subprocess.run(['cc', '-O1', '-w', S + '/t.c', '-o', S + '/t', '-lm'], check=True)
cases = [(m, 21, H) for m in (3, 6, 9, 12) for H in (9, 12, 15)]
out = subprocess.run([S + '/t'], input=''.join('%d %d %d\n' % c for c in cases), capture_output=True, text=True).stdout.split('\n')
r, D = math.radians, math.degrees
worst = [0] * 5
for (m, d, H), line in zip(cases, out):
    el, az, rise, noon, sset = map(float, line.split())
    N = [0,31,59,90,120,151,181,212,243,273,304,334][m-1] + d
    g = 2*math.pi/365*(N-1+(H-12)/24)
    eq = 229.18*(0.000075+0.001868*math.cos(g)-0.032077*math.sin(g)-0.014615*math.cos(2*g)-0.040849*math.sin(2*g))
    dec = 0.006918-0.399912*math.cos(g)+0.070257*math.sin(g)-0.006758*math.cos(2*g)+0.000907*math.sin(2*g)-0.002697*math.cos(3*g)+0.00148*math.sin(3*g)
    lat, lon = 31.5, 74.3
    ha = r((H*60+eq+4*lon-300)/4-180)
    E = math.asin(math.sin(r(lat))*math.sin(dec)+math.cos(r(lat))*math.cos(dec)*math.cos(ha))
    A = D(math.atan2(math.sin(ha), math.cos(ha)*math.sin(r(lat))-math.tan(dec)*math.cos(r(lat))))+180
    H0 = D(math.acos(math.cos(r(90.833))/(math.cos(r(lat))*math.cos(dec))-math.tan(r(lat))*math.tan(dec)))
    ref = [D(E), A % 360, (720-4*(lon+H0)-eq+300)/60, (720-4*lon-eq+300)/60, (720-4*(lon-H0)-eq+300)/60]
    for i, (a, b) in enumerate(zip((el, az, rise, noon, sset), ref)):
        worst[i] = max(worst[i], abs(a-b) * (60 if i > 1 else 1))
print('worst error: elevation %.2f deg, azimuth %.2f deg, sunrise %.1f min, noon %.1f min, sunset %.1f min' % tuple(worst))
assert worst[0] < 1.0 and worst[1] < 1.0, "sun angles differ from reference by 1 degree or more"
assert worst[3] < 3.0 and worst[4] < 3.0, "solar noon or sunset differs by 3 minutes or more"
print("PASS: elevation, azimuth, solar noon, sunset. Sunrise has a known error (see README).")
