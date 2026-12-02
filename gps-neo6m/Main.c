#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#include "uart.h"
#include "conversion.h"

#define GPRMCterm "$GPRMC"
#define GPGGAterm "$GPGGA"
#define GPGLLterm "$GPGLL"

char input[128], print[128];
float latitude, longitude;
unsigned int UTC_hour, hour, minute, second;
bool isFix;

void calc_latitude(char* ptr);
void calc_longitude(char* ptr);
void calc_time(char* ptr);
void remove_char(char* str, char c);
void UTC_to_local_time(void);
void decode_GPRMCterm(void);
void decode_GPGGAterm(void);

// PC4 -- Receiver of TIVA U4Rx -- connected to transmitter of Neo6M GPS Module
// PC5 -- Transmitter of TIVA U4Tx -- connected to receiver of Neo6M GPS Module

int main(void){
	char lat[20], lon[20];
	char char_to_remove = '\n';
	
	isFix = false; 
	UART_Init(); OutCRLF();
	UART_0_OutString("Program to Parse NMEA Strings and Extract Latitude & Longitude Data\r\n");
	
	//dummy read
	UART_4_InString(input,128);
	
	while (true){
		UART_4_InString(input,128);	remove_char(input, char_to_remove);
		sprintf(print, "Input NNMEA Sentence is: %s", input);
		
		// Sample NMEA sentences to check the code
		//strcpy(input, "$GPGGA,201950.00,3723.24750,N,12158.34160,W,1,04,3.88,223.4,M,-38.7,M,,71");
		//strcpy(input, "$GPRMC,190033.01,V,,,,,,,250723,,,N*75");		
		//strcpy(input, "$GPRMC,181950.00,A,3723.24750,N,12158.34160,W,0.780,,230723,,,A*74");
		//strcpy(input, "$GPGLL,3723.2475,N,12158.3416,W,161229.487,A,A*41");
    
		if (strncmp(input, GPRMCterm, 6) == 0) {
			UART_0_OutString(print); OutCRLF();
			decode_GPRMCterm();

			if (isFix){
			sprintf(print,"UTC-Time: %d:%d:%d\r\nLocal-Time: %d:%d:%d\r\n", UTC_hour,minute,second,hour,minute,second);
			UART_0_OutString(print); 			

			float_to_str(latitude,lat,4);  float_to_str(longitude,lon,4);
			sprintf(print,"Latitude: %s, Longitude: %s\r\n", lat, lon);
			UART_0_OutString(print); OutCRLF();
			}
			else {
			sprintf(print,"GPS is not fix\r\n");
			UART_0_OutString(print); OutCRLF();			
			}
    }

    else if (strncmp(input, GPGGAterm, 6) == 0){
			UART_0_OutString(print); OutCRLF();
			decode_GPGGAterm();

			if (isFix){
			sprintf(print,"UTC-Time: %d:%d:%d\r\nLocal-Time: %d:%d:%d\r\n", UTC_hour,minute,second,hour,minute,second);
			UART_0_OutString(print);            
			
			float_to_str(latitude,lat,4);	float_to_str(longitude,lon,4);
			sprintf(print,"Latitude: %s, Longitude: %s\r\n", lat, lon);
			UART_0_OutString(print); OutCRLF();
			}
			else {
			sprintf(print,"GPS is not fix\r\n");
			UART_0_OutString(print); OutCRLF();		
			}
    }
	}
}

void calc_latitude(char* ptr){
	int latitude_dd;
  float latitude_mm;
 
	latitude_dd = str_to_float(ptr) / 100; // dd part			
	ptr += 2; // Skip dd part and '.'
	latitude_mm = str_to_float(ptr) / 60; // mm.mmmm part			
	latitude = latitude_dd + latitude_mm;		
}

void calc_longitude(char* ptr){
	int longitude_dd;
  float longitude_mm;
 
	longitude_dd = str_to_float(ptr) / 100; // ddd part
	ptr += 3; // Skip ddd part and '.'
	longitude_mm = str_to_float(ptr) / 60; // mm.mmmm part
	longitude = longitude_dd + longitude_mm;	
}

void calc_time(char* ptr){
	UTC_hour =  str_to_float(ptr) / 10000; // hh part
	UTC_to_local_time();		
	ptr += 2; // Skip hh part
	minute = (int) str_to_float(ptr) / 100; // mm part
	ptr += 2; // Skip mm part
	second = (int) str_to_float(ptr); // ss.sss part
}

void remove_char(char* str, char c) {
    int i, j;

    for (i = 0, j = 0; i < strlen(str); i++) {
        if (str[i] != c) {
            str[j++] = str[i];
        }
    }
    str[j] = '\0'; // Null-terminate the string after removing the character.
}

void UTC_to_local_time(void){
    if ((UTC_hour + 5) > 24) hour = (UTC_hour + 5) - 24;
    else hour = (UTC_hour + 5);
}

void decode_GPRMCterm(void) {
    char* ptr;
    int count;

    // Extracting time, latitude, and longitude from the GPRMC term
    ptr = strtok(input, ",");
    count = 1;
    while (ptr != NULL) {
			
			// Time is the 2nd token
			if (count == 2) calc_time(ptr);
			
			// Check data validity
			else if (count == 3 && strncmp(ptr,"A",1) == 0){
				isFix = true;
			}
			else if (count == 3 && strncmp(ptr,"V",1) == 0){
				isFix = false;
				break;
			}
			
			// Latitude is the 4th token 
			else if (count == 4) calc_latitude(ptr);

			// Longitude is the 6th token
			else if (count == 6) calc_longitude(ptr);
			
			ptr = strtok(NULL, ",");
			count++;
    }
}

void decode_GPGGAterm(void) {
    char* ptr;
    int count;
	
		// Extracting time, latitude, and longitude from the GPGGA term
    ptr = strtok(input, ",");
    count = 1;
    while (ptr != NULL) {
			
			// Time is the 2nd token
			if (count == 2) calc_time(ptr);
			
			// Latitude is the 4th token 
			else if (count == 3) calc_latitude(ptr);
			
			// Longitude is the 6th token
			else if (count == 5) calc_longitude(ptr);
			
      else if (count == 7 && ((strncmp(ptr,"1",1)==0) || (strncmp(ptr,"2",1)==0))){
				isFix = true;
      }
      else if (count == 7 && ((strncmp(ptr,"0",1)==0))){
				isFix = false;
        break;
      }

      ptr = strtok(NULL, ",");
      count++;
    }
}
