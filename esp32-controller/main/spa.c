#include "spa.h"

double deg_to_rad(double x) {
    return (x * (PI / 180));
}

double rad_to_deg(double x) {
    return (x * (180 / PI));
}

double get_time(uint8_t hour, uint8_t minute, uint8_t second){
    double total_seconds = 0.0, total_hours;
    total_seconds += hour * 3600;    
    total_seconds += minute * 60;    
    total_seconds += second;         
    total_hours = total_seconds / 3600.0; 
    return total_hours;
}

int get_time_in_min(int hour, int minute, int second) {
    return ((hour * 10000) + (minute * 100) + second);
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

    sunrise = (4 * (longitude + HourAngle)) + EoT;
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
    uint8_t hour, uint8_t minute,
    double latitude, double longitude)
{
    double time, fractional_year, EoT, DeclinationAngle, HourAngle, ZenithAngle, ElevAngle, AzimuthAngle, Sunrise, SolarNoon, Sunset;
    double* Sun_pos_data = (double*)malloc(6 * sizeof(double)); 

    int days;

    time = get_time(hour, minute, 0);
    
    days = get_number_of_days(month,day);
    
    fractional_year = calc_fractional_year(time,days);
    
    EoT = calc_EoT(fractional_year);
    
    HourAngle = calc_HourAngle(time,EoT,longitude);
    
    DeclinationAngle = calc_declination_angle(days);
    
    Sunrise = calc_sunrise(longitude, DeclinationAngle, latitude, EoT);
    Sun_pos_data[0] = Sunrise;
    
    SolarNoon = calc_solarnoon(longitude,EoT);
    Sun_pos_data[1] = SolarNoon;
    
    Sunset = calc_sunset(longitude, DeclinationAngle, latitude, EoT);
    Sun_pos_data[2] = Sunset;
    
    ZenithAngle = calc_Zenith_angle(DeclinationAngle, latitude, HourAngle);

    // Calculate Solar Elevation Angle
    ElevAngle = calc_Solar_elev_angle(ZenithAngle);    
    
    // Calculate Solar Azimuth Angle
    AzimuthAngle = calc_Solar_azimuthal_angle(DeclinationAngle, latitude, ElevAngle, HourAngle);

    if (time > Sunrise && time < Sunset){
        Sun_pos_data[3] = ZenithAngle;
        Sun_pos_data[4] = ElevAngle;
        Sun_pos_data[5] = AzimuthAngle;
    }
    else {
        Sun_pos_data[3] = 0;
        Sun_pos_data[4] = 0;
        Sun_pos_data[5] = 0;
    }

    return Sun_pos_data;
}

void get_concentrator_position(Data *data){
    // printf("Calculating Concentrator Position\n");
    
    double* sun_position = Solar_pos_calc(data->date.month, 
                                          data->date.day, 
                                          data->time.hour, 
                                          data->time.minute,
                                          data->coordinates.latitude, 
                                          data->coordinates.longitude);

    data->time.sunrise = sun_position[0];
    // printf("Sunrise: %.2f\n",data->time.sunrise);
    data->time.solar_noon = sun_position[1];
    data->time.sunset = sun_position[2];
    data->sun_position.zenith_angle = sun_position[3];
    data->sun_position.elevation_angle = sun_position[4];
    data->sun_position.azimuthal_angle = sun_position[5];

    // Free allocated memory
    free(sun_position);
    
    data->sunrise.hour = (int)(data->time.sunrise); 
    data->sunrise.minute = (int)(((data->time.sunrise) - (data->sunrise.hour)) * 60);
    data->sunrise.second = 0;
    printf("Sunrise for %d/%d/%d is %d:%d\n",data->date.day, data->date.month, data->date.year, data->sunrise.hour, data->sunrise.minute);

    data->sunset.hour = (int)(data->time.sunset); 
    data->sunset.minute = (int)(((data->time.sunset) - (data->sunset.hour)) * 60);
    data->sunset.second = 0;
    printf("Sunset for %d/%d/%d is %d:%d\n",data->date.day, data->date.month, data->date.year, data->sunset.hour, data->sunset.minute);

    if (data->sun_position.azimuthal_angle != 0 || data->sun_position.elevation_angle != 0){
        double Sx = -((cos(deg_to_rad(data->sun_position.elevation_angle)))*(sin(deg_to_rad(data->sun_position.azimuthal_angle))));
        double Sy = -((cos(deg_to_rad(data->sun_position.elevation_angle)))*(cos(deg_to_rad(data->sun_position.azimuthal_angle))));
        double Sz = ((sin(deg_to_rad(data->sun_position.elevation_angle))));
        
        // printf("Unit Sun Vector is %.4fi + %.4fj + %.4fk\n",Sx, Sy, Sz);
        
        double Rx = (REC_X - CON_X);
        double Ry = (REC_Y - CON_Y);
        double Rz = (REC_Z - CON_Z);
        
        double R_NORMAL = sqrt(pow(Rx,2) + pow(Ry,2) + pow(Rz,2));
        
        // Get Unit Vector
        Rx = Rx / R_NORMAL;
        Ry = Ry / R_NORMAL;
        Rz = Rz / R_NORMAL;
        
        // printf("Unit Receiver to Concentrator Vector is %.4fi + %.4fj + %.4fk\n",Rx, Ry, Rz);
        
        double Nx = Sx + Rx;
        double Ny = Sy + Ry;
        double Nz = Sz + Rz;
        
        double N_NORMAL = sqrt(pow(Nx,2) + pow(Ny,2) + pow(Nz,2));

        // Get Unit Vector
        Nx = Nx / N_NORMAL;
        Ny = Ny / N_NORMAL;
        Nz = Nz / N_NORMAL;
        
        // printf("Unit Normal Vector is %.4fi + %.4fj + %.4fk\n",Nx, Ny, Nz);
        
        double eH = asin(Nz) * (180/PI);
        double zH = 90 - eH;
        // Compass azimuth of the normal, same convention as the sun vector above (x west, y south)
        double AH = atan2(-Nx, -Ny) * (180/PI);
        if (AH < 0) {
            AH += 360;
        }
        
        data->con_pos.zenith_angle = zH;
        data->con_pos.elevation_angle = eH;
        data->con_pos.azimuthal_angle = AH;

        printf("Concentrator Zenith Angle: %.2f degrees\n", data->con_pos.zenith_angle);
        printf("Concentrator Elevation Angle: %.2f degrees\n", data->con_pos.elevation_angle);
        printf("Concentrator Azimuthal Angle: %.2f degrees\n", data->con_pos.azimuthal_angle);    
    } else {
        data->con_pos.zenith_angle = 0;
        data->con_pos.elevation_angle = 0;
        data->con_pos.azimuthal_angle = 0;
    }
}

char* get_time_string(double time) {
    int hours = (int)time; // Extracting the integer part as hours
    int minutes = (int)((time - hours) * 60); // Calculating minutes from the fractional part

    char* time_string = (char*)malloc(6 * sizeof(char));

    // Formatting the time string as "hh:mm"
    sprintf(time_string, "%02d:%02d", hours, minutes);

    return time_string;
}

const char* get_curr_mode(void){
    switch(current_mode){
        case SUN_TRACKING_MODE:
            return "Sun Tracking Mode";
        
        case NIGHT_STOW_MODE:
            return "Night Stow Mode";

        case EMERGENCY_STOP_MODE:
            return "Emergency Stop Mode";

        default:
            return "Unknown Mode";            
    }
}