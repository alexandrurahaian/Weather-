#ifndef WEATHER_HPP
#define WEATHER_HPP

#include <string>
enum class WEATHER_FETCH_MODE 
{
	MINIMAL = 1,
	DETAILED,
	FULL
};

enum class WEATHER_RES
{
	HOURLY = 1,
	DAILY
};

void DisplayForecast(std::string rawForecast, WEATHER_RES res, WEATHER_FETCH_MODE mode);
std::string RequestForecast(WEATHER_RES res, int forecastDuration, double latitude, double longitude);


#endif