#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

double deg_to_rad(double x);
double rad_to_deg(double x);
double get_time(uint8_t hour, uint8_t minute, uint8_t second);
uint16_t get_number_of_days(unsigned int month, unsigned int day);
double calc_declination_angle(uint16_t number_of_days);
double calc_fractional_year(double time, unsigned int day_of_year);
double calc_EoT(double fractional_year);
double calc_HourAngle(double time, double EoT, double longitude);
double calc_sunrise(double longitude, double DeclinationAngle, double latitude, double EoT);
double calc_sunset(double longitude, double DeclinationAngle, double latitude, double EoT);
double calc_solarnoon(double longitude, double EoT);
double calc_Zenith_angle(double declination_angle, double lat, double hour_angle);
double calc_Solar_elev_angle(double Zenith_angle);
double calc_Solar_azimuthal_angle(double declination_angle, double lat, double ElevAngle, double HourAngle);
double* Solar_pos_calc(uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t second, double latitude, double longitude);
