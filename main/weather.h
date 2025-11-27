#ifndef WEATHER_H
#define WEATHER_H

#include "esp_err.h"
#include "time.h"

#define WEATHER_SIZE 7

typedef struct
{
    time_t times[WEATHER_SIZE];
    int codes[WEATHER_SIZE];
    int min_temps[WEATHER_SIZE];
    int max_temps[WEATHER_SIZE];
} weather_data;

esp_err_t fetch_weather_data(weather_data *data);

#endif // WEATHER_H