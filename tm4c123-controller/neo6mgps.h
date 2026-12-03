#include "tm4c123gh6pm.h"

// PC4 -- Receiver of TIVA U4Rx -- connected to transmitter of Neo6M GPS Module
// PC5 -- Transmitter of TIVA U4Tx -- connected to receiver of Neo6M GPS Module

//Sample NMEA sentences to check the code
//strcpy(input, "$GPGGA,201950.00,3723.24750,N,12158.34160,W,1,04,3.88,223.4,M,-38.7,M,,71");
//strcpy(input, "$GPRMC,190033.01,V,,,,,,,250723,,,N*75");		
//strcpy(input, "$GPRMC,181950.00,A,3723.24750,N,12158.34160,W,0.780,,230723,,,A*74");
//strcpy(input, "$GPGLL,3723.2475,N,12158.3416,W,161229.487,A,A*41");
		
#define GPRMCterm "$GPRMC"
#define GPGGAterm "$GPGGA"

// Functions to calculate Latitude and Longitude from NMEA 
double get_latitude(void);
double get_longitude(void);
void calc_latitude(char* ptr);
void calc_longitude(char* ptr);
void calc_time(char* ptr);
void remove_char(char* str, char c);
void UTC_to_local_time(void);
void decode_GPRMCterm(void);
void decode_GPGGAterm(void);

// Necessary functions required for type conversion 
void reverse(char* str, int len);
int intToStr(int x, char str[], int d);
void float_to_str(float n, char* res, int afterpoint);
float str_to_float(const char *str);
