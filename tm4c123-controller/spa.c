#include "spa.h"

double deg_to_rad(double x) {
    return (x * (PI / 180));
}

double rad_to_deg(double x) {
    return (x * (180 / PI));
}

/*
double get_time(uint8_t hour, uint8_t minute, uint8_t second){
	double time;
	time = hour;
	time += (minute / 60);
	time += (second / 3600);
	return time;
}

uint16_t get_number_of_days(unsigned int month, unsigned int day){
	uint16_t daysInMonths[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	uint16_t i, days = 0;
	days = day;
	for (i = 0; i < month-1; i++) {
		days += daysInMonths[i];
	}

    return days-1;
}
*/

double get_time(uint8_t hour, uint8_t minute, uint8_t second){
    double total_seconds = 0.0, total_hours;
    total_seconds += hour * 3600;    
    total_seconds += minute * 60;    
    total_seconds += second;         
    total_hours = total_seconds / 3600.0; 
    return total_hours;
}

uint16_t get_number_of_days(unsigned int month, unsigned int day) {
    const uint16_t daysInMonths[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    return daysInMonths[month - 1] + day - 1;
}

double calc_declination_angle(uint16_t number_of_days){
    double temp; 
    double a = 360; double b = 365; temp = a/b;
    temp *= (number_of_days + 10);
    temp = -23.45 * cos(deg_to_rad(temp));
    return temp;
}

double calc_fractional_year(double time, unsigned int day_of_year){
    return ((2*PI) / 365) * (day_of_year - 1 + ((time-12)/24));
}

double calc_EoT(double fractional_year) {
    double EoT;

    EoT = 229.18 * (0.000075 + (0.001868 * cos(fractional_year)) - (0.032077 * sin(fractional_year)) - (0.014615 * cos(2 * fractional_year)) - (0.040849 * sin(2 * fractional_year)));

    return (EoT);
}


double calc_HourAngle(double time, double EoT, double longitude)
{   
    double Offset = EoT + 4*(longitude - 15 * (5));
    time += (Offset/60);
    
    return (15*(time - 12));
}

double calc_sunrise(double longitude, double DeclinationAngle, double latitude, double EoT){
    
    double HourAngle, sunrise;
    int sunrise_hr, sunrise_min;
    
    DeclinationAngle = deg_to_rad(DeclinationAngle);
    latitude = deg_to_rad(latitude);
    
    HourAngle = (cos(deg_to_rad(90.833)) / (cos(latitude) * cos(DeclinationAngle))) - (tan(latitude) * tan(DeclinationAngle));
    HourAngle = rad_to_deg( acos(HourAngle) );

    sunrise = (4 * (longitude + HourAngle)) - EoT;
		sunrise = 720 - sunrise;   
    sunrise += (5*60); // Adjust for timezone
    
    sunrise_hr = (int)(sunrise) / 60;
    sunrise_min = (int)(sunrise) % 60;
    
    return get_time(sunrise_hr,sunrise_min,0);
}

double calc_sunset(double longitude, double DeclinationAngle, double latitude, double EoT){
    
    double HourAngle, sunset;
    int sunset_hr, sunset_min;
    
    DeclinationAngle = deg_to_rad(DeclinationAngle);
    latitude = deg_to_rad(latitude);
    
    HourAngle = (cos(deg_to_rad(90.833)) / (cos(latitude) * cos(DeclinationAngle))) - (tan(latitude) * tan(DeclinationAngle));
    HourAngle = rad_to_deg( acos(HourAngle) ) * (-1);
    
    sunset = (720 - (4 * (longitude + HourAngle)) - EoT);   
    sunset += (5*60); // Adjust for timezone
    
    sunset_hr = (int)(sunset) / 60;
    sunset_min = (int)(sunset) % 60;
    
    return get_time(sunset_hr,sunset_min,0);
}

double calc_solarnoon(double longitude, double EoT){
    double solarnoon;
    int solarnoon_hr, solarnoon_min;
    
    solarnoon = (720 - (4 * (longitude)) - EoT);   
    solarnoon += (5*60); // Adjust for timezone
    
    solarnoon_hr = (int)(solarnoon) / 60;
    solarnoon_min = (int)(solarnoon) % 60;
    
    return get_time(solarnoon_hr,solarnoon_min,0);
}

double calc_Zenith_angle(double declination_angle, double lat, double hour_angle){
    double theeta_z;
    declination_angle = deg_to_rad(declination_angle);
    lat = deg_to_rad(lat);
    hour_angle = deg_to_rad(hour_angle);

    theeta_z = acos ( sin(lat)*sin(declination_angle) + cos(lat)*cos(declination_angle)*cos(hour_angle) );

    return rad_to_deg(theeta_z);
}

double calc_Solar_elev_angle(double Zenith_angle){
    return (90 - Zenith_angle);    
}

double calc_Solar_azimuthal_angle(double declination_angle, double lat, double ElevAngle, double HourAngle){
    double Az;
    declination_angle = deg_to_rad(declination_angle);
    lat = deg_to_rad(lat);
    ElevAngle = deg_to_rad(ElevAngle);
    HourAngle = deg_to_rad(HourAngle);

	Az = (((sin(declination_angle)) * (cos(lat))) - ((cos(declination_angle)) * (sin(lat)) * (cos(HourAngle)))) / (cos(ElevAngle));
	
	Az = acos (Az);
	
	Az = rad_to_deg(Az);
	
	if (HourAngle > 0){
		return (360 - Az);
	}	
	
	return Az;	
}

double* Solar_pos_calc(
  uint8_t month, uint8_t day,
	uint8_t hour, uint8_t minute, uint8_t second,
	double latitude, double longitude)
{
  double time, fractional_year, EoT, DeclinationAngle, HourAngle, ZenithAngle, ElevAngle, AzimuthAngle, Sunrise, SolarNoon, Sunset;
  static double Sun_pos_data[8];
	int days;

	time = get_time(hour, minute, second);
	
	days = get_number_of_days(month,day);
	
	fractional_year = calc_fractional_year(time,days);
	Sun_pos_data[0] = fractional_year;
	
	EoT = calc_EoT(fractional_year);
	Sun_pos_data[1] = EoT;
	
	HourAngle = calc_HourAngle(time,EoT,longitude);
	
  DeclinationAngle = calc_declination_angle(days);
	
	Sunrise = calc_sunrise(longitude, DeclinationAngle, latitude, EoT);
	Sun_pos_data[2] = Sunrise;
	
	SolarNoon = calc_solarnoon(longitude,EoT);
	Sun_pos_data[3] = SolarNoon;
	
	Sunset = calc_sunset(longitude, DeclinationAngle, latitude, EoT);
	Sun_pos_data[4] = Sunset;
	
	ZenithAngle = calc_Zenith_angle(DeclinationAngle, latitude, HourAngle);

  // Calculate Solar Elevation Angle
  ElevAngle = calc_Solar_elev_angle(ZenithAngle);	
	
  // Calculate Solar Azimuth Angle
  AzimuthAngle = calc_Solar_azimuthal_angle(DeclinationAngle, latitude, ElevAngle, HourAngle);

	if (time > Sunrise && time < Sunset){
		Sun_pos_data[5] = ZenithAngle;
		Sun_pos_data[6] = ElevAngle;
		Sun_pos_data[7] = AzimuthAngle;
	}
	else {
		Sun_pos_data[5] = 0;
		Sun_pos_data[6] = 0;
		Sun_pos_data[7] = 0;
	}

  return Sun_pos_data;
}
