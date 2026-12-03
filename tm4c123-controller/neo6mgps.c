#include "neo6mgps.h"

char input[128], print[128];
float latitude, longitude;
unsigned int UTC_hour, hour, minute, second;
bool isFix, GPS_fix = false;

// Reverses a string 'str' of length 'len'
void reverse(char* str, int len)
{
	int i = 0, j = len - 1, temp;
	while (i < j) {
		temp = str[i];
		str[i] = str[j];
		str[j] = temp;
		i++;
		j--;
	}
}

// Converts a given integer x to string str[].
// d is the number of digits required in the output.
// If d is more than the number of digits in x,
// then 0s are added at the beginning.
int intToStr(int x, char str[], int d)
{
	int i = 0;
	while (x) {
		str[i++] = (x % 10) + '0';
		x = x / 10;
	}

	// If number of digits required is more, then
	// add 0s at the beginning
	while (i < d)
		str[i++] = '0';

	reverse(str, i);
	str[i] = '\0';
	return i;
}

// Converts a floating-point/double number to a string.
void float_to_str(float n, char* res, int afterpoint)
{
	// Extract integer part
	int ipart = (int)n;

	// Extract floating part
	float fpart = n - (float)ipart;

	// convert integer part to string
	int i = intToStr(ipart, res, 0);

	// check for display option after point
	if (afterpoint != 0) {
		res[i] = '.'; // add dot

		// Get the value of fraction part upto given no.
		// of points after dot. The third parameter
		// is needed to handle cases like 233.007
		fpart = fpart * pow(10, afterpoint);

		intToStr((int)fpart, res + i + 1, afterpoint);
	}
}

float str_to_float(const char *str) {
    float result = 0.0f;
    float fraction = 0.1f;
    bool after_decimal = false;
    bool negative = false;

    if (*str == '-') {
        negative = true;
        str++;
    }

    while (*str != '\0') {
        if (*str >= '0' && *str <= '9') {
            if (after_decimal) {
                result += (*str - '0') * fraction;
                fraction *= 0.1f;
            } else {
                result = result * 10 + (*str - '0');
            }
        } else if (*str == '.') {
            after_decimal = true;
        } else {
            // Invalid character in the string
            return 0.0f;
        }
        str++;
    }

    if (negative) {
        result = -result;
    }

    return result;
}

double get_latitude(void){
	char char_to_remove = '\n';
	
	// Confirm GPS is fix first
	GPS_fix = false; 
	isFix = false; 
	
	//dummy read
	UART_4_InString(input,128);
	
	while (GPS_fix == false){
		UART_4_InString(input,128);	remove_char(input, char_to_remove);
		sprintf(print, "NNMEA Sentence is: %s", input);
		   
		if (strncmp(input, GPRMCterm, 6) == 0) {
			UART_0_OutString(print); UART_0_NextLine();
			UART_2_OutString(print); UART_2_NextLine();
			decode_GPRMCterm();

			if (isFix){
			sprintf(print,"UTC-Time: %d:%d:%d\r\nLocal-Time: %d:%d:%d\r\n", UTC_hour,minute,second,hour,minute,second);
			UART_0_OutString(print); UART_0_NextLine();           
			UART_2_OutString(print); UART_2_NextLine();	
			GPS_fix = true; 
			}
			else {
			sprintf(print,"GPS is not fix yet");
			UART_0_OutString(print); UART_0_NextLine();			
			UART_2_OutString(print); UART_2_NextLine();				
			}
    }

    else if (strncmp(input, GPGGAterm, 6) == 0){
			UART_0_OutString(print); UART_0_NextLine();
			UART_2_OutString(print); UART_2_NextLine();
			decode_GPGGAterm();

			if (isFix){
			sprintf(print,"UTC-Time: %d:%d:%d\r\nLocal-Time: %d:%d:%d\r\n", UTC_hour,minute,second,hour,minute,second);
			UART_0_OutString(print); UART_0_NextLine();
			UART_2_OutString(print); UART_2_NextLine();	
			GPS_fix = true; 
			}
			else {
			sprintf(print,"GPS is not fix yet");
			UART_0_OutString(print); UART_0_NextLine();
			UART_2_OutString(print); UART_2_NextLine();
			}
    }
	}
	
	return latitude;
}


double get_longitude(void){
	char char_to_remove = '\n';
	
	// Confirm GPS is fix first
	GPS_fix = false; 
	isFix = false;
	
	//dummy read
	UART_4_InString(input,128);
	
	while (GPS_fix == false){
		UART_4_InString(input,128);	remove_char(input, char_to_remove);
		sprintf(print, "NNMEA Sentence is: %s", input);

		if (strncmp(input, GPRMCterm, 6) == 0) {
			UART_0_OutString(print); UART_0_NextLine();
			UART_2_OutString(print); UART_2_NextLine();
			decode_GPRMCterm();

		if (isFix){
			sprintf(print,"UTC-Time: %d:%d:%d\r\nLocal-Time: %d:%d:%d\r\n", UTC_hour,minute,second,hour,minute,second);
			UART_0_OutString(print); UART_0_NextLine();           
			UART_2_OutString(print); UART_2_NextLine();
			GPS_fix = true; 
			}
			else {
			sprintf(print,"GPS is not fix yet");
			UART_0_OutString(print); UART_0_NextLine();			
			UART_2_OutString(print); UART_2_NextLine();	
			}
    }

    else if (strncmp(input, GPGGAterm, 6) == 0){
			UART_0_OutString(print); UART_0_NextLine();
			UART_2_OutString(print); UART_2_NextLine();
			decode_GPGGAterm();

			if (isFix){
			sprintf(print,"UTC-Time: %d:%d:%d\r\nLocal-Time: %d:%d:%d\r\n", UTC_hour,minute,second,hour,minute,second);
			UART_0_OutString(print); UART_0_NextLine();           
			UART_2_OutString(print); UART_2_NextLine();
			GPS_fix = true; 
			}
			else {
			sprintf(print,"GPS is not fix yet");
			UART_0_OutString(print); UART_0_NextLine();
			UART_2_OutString(print); UART_2_NextLine();
			}
    }
	}
	
	return longitude;	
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
