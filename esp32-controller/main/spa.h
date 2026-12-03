#ifndef SPA_H
#define SPA_H

#include "dependencies.h"
#include "typedef_structs.h"
#include "http_server.h"

#define PI 3.14159265358979323846

// All measurements are given in meters
// Concentrator Position 
#define CON_X   0.1651
#define CON_Y   0
#define CON_Z   0.381

// Receiver Position 
#define REC_X   0.0
#define REC_Y   0.0
#define REC_Z   0.5588

double deg_to_rad(double x);
double rad_to_deg(double x);
double get_time(uint8_t hour, uint8_t minute, uint8_t second);
int get_time_in_min(int hour, int minute, int second);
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
double* Solar_pos_calc(uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, double latitude, double longitude);
void get_concentrator_position(Data *data);
const char* get_curr_mode(void);
char* get_time_string(double time);

#endif