#ifndef TYPEDEF_STRUCTS_H
#define TYPEDEF_STRUCTS_H

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    int hour;
    int minute;
    int second;
    double sunrise;
    double sunset;
    double solar_noon;
} Time;

typedef struct {
    float latitude;
    float longitude;
} Coordinates;

typedef struct {
    int hour;
    int minute;
    int second;
} Sunset;

typedef struct {
    int hour;
    int minute;
    int second;
} Sunrise;

typedef struct {
    double elevation_angle;
    double zenith_angle;
    double azimuthal_angle;
} SunPosition;

typedef struct {
    double elevation_angle;
    double zenith_angle;
    double azimuthal_angle;
} ConcentratorPosition;

typedef struct {
    Date date;
    Time time;
    Coordinates coordinates;
    SunPosition sun_position;
    ConcentratorPosition con_pos;
    Sunrise sunrise;
    Sunset sunset;
} Data;

#endif