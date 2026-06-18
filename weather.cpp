#include "weather.hpp"
#include "location.hpp"
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <string>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>

using namespace std;
using namespace nlohmann;

void DisplayForecast(std::string rawForecast, WEATHER_RES res, WEATHER_FETCH_MODE mode)
{
    json data = json::parse(rawForecast);
    if (data.is_array() || data.empty())
    {
        cout << "No forecast data!" << endl;
        return;
    }
    string key = (res == WEATHER_RES::DAILY ? "daily" : "hourly");
    if (!data.contains(key))
    {
        cout << "No forecast key" << endl;
        return;
    }

    auto block = data[key];
    if (!block.contains("time") || !block["time"].is_array())
    {
        cout << "Something went wrong while attempting to get time from block." << endl;
        return;
    }

    size_t dataSize = block["time"].size();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    for (int i = 0; i < dataSize; ++i)
    {
        string time = block["time"][i];
        
        cout << "Time: " << time << endl;
        cout << "-------------------------" << endl;

        if (res == WEATHER_RES::DAILY)
        {
            switch (mode)
            {
             case WEATHER_FETCH_MODE::FULL:
                cout << "  --- SUN & SKY (ADVANCED) ---" << endl;
                cout << "  Daylight Duration:        " << block["daylight_duration"][i] << " seconds | " << std::setprecision(2) << (block["daylight_duration"][i].get<double>() / 3600.0) << " hours" << endl;
                cout << "  Sunshine Duration:        " << block["sunshine_duration"][i] << " seconds | " << std::setprecision(2) << (block["sunshine_duration"][i].get<double>() / 3600.0) << " hours" << endl;
                cout << "  Cloud Cover (Max):        " << block["cloud_cover_max"][i] << "%" << endl;
                cout << "  Cloud Cover (Min):        " << block["cloud_cover_min"][i] << "%" << endl;
                
                cout << "  --- PRECIPITATION (ADVANCED) ---" << endl;
                cout << "  Rain Sum:                 " << block["rain_sum"][i] << " mm" << endl;
                cout << "  Showers Sum:              " << block["showers_sum"][i] << " mm" << endl;
                cout << "  Snowfall Sum:             " << block["snowfall_sum"][i] << " cm" << endl;
                cout << "  Precipitation Hours:      " << block["precipitation_hours"][i] << " h" << endl;
                cout << "  Min Precip Probability:   " << block["precipitation_probability_min"][i] << "%" << endl;
                cout << "  Mean Precip Probability:  " << block["precipitation_probability_mean"][i] << "%" << endl;
                cout << "  Max Relative Humidity:    " << block["relative_humidity_2m_max"][i] << "%" << endl;
                cout << "  Min Relative Humidity:    " << block["relative_humidity_2m_min"][i] << "%" << endl;
                
                cout << "  --- ATMOSPHERE & VISIBILITY ---" << endl;
                cout << "  Mean Surface Pressure:    " << block["surface_pressure_mean"][i] << " hPa" << endl;
                cout << "  Max Surface Pressure:     " << block["surface_pressure_max"][i] << " hPa" << endl;
                cout << "  Min Surface Pressure:     " << block["surface_pressure_min"][i] << " hPa" << endl;
                cout << "  Min Visibility:           " << block["visibility_min"][i] << " m | " << std::setprecision(2) << (block["visibility_min"][i].get<double>() / 1000.0) << " km" << endl;
                cout << "  Max Visibility:           " << block["visibility_max"][i] << " m | " << std::setprecision(2) << (block["visibility_max"][i].get<double>() / 1000.0) << " km" << endl;
                
                cout << "  --- WIND (ADVANCED) ---" << endl;
                cout << "  Min Wind Speed:           " << block["wind_speed_10m_min"][i] << " km/h | " << std::setprecision(2) << (block["wind_speed_10m_min"][i].get<double>() / 3.6) << " m/s" << endl;
                cout << "  Min Wind Gusts:           " << block["wind_gusts_10m_min"][i] << " km/h | " << std::setprecision(2) << (block["wind_gusts_10m_min"][i].get<double>() / 3.6) << " m/s" << endl;
                cout << "  Dominant Wind Direction:  " << block["wind_direction_10m_dominant"][i] << "°" << endl;
                
                cout << "  --- ADDITIONAL TEMPERATURES ---" << endl;
                cout << "  Mean Temperature:         " << block["temperature_2m_mean"][i] << "°C" << endl;
                cout << "  Mean Apparent Temp:       " << block["apparent_temperature_mean"][i] << "°C" << endl;
                [[fallthrough]];
            
             case WEATHER_FETCH_MODE::DETAILED:
                 cout << "  --- EXTRA METRICS ---" << endl;
                 cout << "  Max Apparent (Feels Like): " << block["apparent_temperature_max"][i] << "°C" << endl;
                 cout << "  Min Apparent (Feels Like): " << block["apparent_temperature_min"][i] << "°C" << endl;
                 cout << "  Sunrise:                  " << block["sunrise"][i] << endl;
                 cout << "  Sunset:                   " << block["sunset"][i] << endl;
                 cout << "  Max UV Index:             " << block["uv_index_max"][i] << endl;
                 cout << "  Cloud Cover (Mean):       " << block["cloud_cover_mean"][i] << "%" << endl;
                 cout << "  Precipitation Sum:        " << block["precipitation_sum"][i] << " mm" << endl;
                 cout << "  Mean Relative Humidity:   " << block["relative_humidity_2m_mean"][i] << "%" << endl;
                 cout << "  Max Wind Speed:           " << block["wind_speed_10m_max"][i] << " km/h | " << std::setprecision(2) << (block["wind_speed_10m_max"][i].get<double>() / 3.6) << " m/s" << endl;
                 cout << "  Max Wind Gusts:           " << block["wind_gusts_10m_max"][i] << " km/h | " << std::setprecision(2) << (block["wind_gusts_10m_max"][i].get<double>() / 3.6) << " m/s" << endl;
                 cout << "  Mean Visibility:          " << block["visibility_mean"][i] << " m | " << std::setprecision(2) << (block["visibility_mean"][i].get<double>() / 1000.0) << " km" << endl;
                 [[fallthrough]];
            
             case WEATHER_FETCH_MODE::MINIMAL:
                 cout << "  High:      " << block["temperature_2m_max"][i] << "°C" << endl;
                 cout << "  Low:       " << block["temperature_2m_min"][i] << "°C" << endl;
                 cout << "  Rain Prob: " << block["precipitation_probability_max"][i] << "%" << endl;
                 cout << "  Condition: " << block["weather_code"][i] << endl;
                 break;
            }
            if ((i + 1) % 2 == 0 && (i + 1) < dataSize) {
                cout << "\n[!] Showing 2 days. Press ENTER to see the next days..." << flush;
                cin.get();
            }
        }
        else
        {
            switch (mode)
            {
                case WEATHER_FETCH_MODE::FULL:
                    cout << "  --- ATMOSPHERE (ADVANCED) ---" << endl;
                    cout << "  Dew Point:                " << block["dew_point_2m"][i] << "°C" << endl;
                    cout << "  Pressure (MSL):           " << block["pressure_msl"][i] << " hPa" << endl;
                    cout << "  Surface Pressure:         " << block["surface_pressure"][i] << " hPa" << endl;

                    cout << "  --- SKY BREAKDOWN ---" << endl;
                    cout << "  Low Cloud Cover:          " << block["cloud_cover_low"][i] << "%" << endl;
                    cout << "  Mid Cloud Cover:          " << block["cloud_cover_mid"][i] << "%" << endl;
                    cout << "  High Cloud Cover:         " << block["cloud_cover_high"][i] << "%" << endl;

                    cout << "  --- PRECIPITATION DETAILED ---" << endl;
                    cout << "  Rain Amount:              " << block["rain"][i] << " mm" << endl;
                    cout << "  Showers Amount:           " << block["showers"][i] << " mm" << endl;
                    cout << "  Snowfall Amount:          " << block["snowfall"][i] << " cm" << endl;
                    cout << "  Snow Depth:               " << block["snow_depth"][i] << " m" << endl;

                    cout << "  --- WIND DIRECTION ---" << endl;
                    cout << "  Wind Direction:           " << block["wind_direction_10m"][i] << "°" << endl;
                    [[fallthrough]];

                case WEATHER_FETCH_MODE::DETAILED:
                    cout << "  --- COMFORT & VISIBILITY ---" << endl;
                    cout << "  Apparent Temp (Feels):    " << block["apparent_temperature"][i] << "°C" << endl;
                    cout << "  Relative Humidity:        " << block["relative_humidity_2m"][i] << "%" << endl;
                    cout << "  Visibility:               " << block["visibility"][i] << " m | "
                         << std::fixed << std::setprecision(2) << (block["visibility"][i].get<double>() / 1000.0) << " km" << endl;

                    cout << "  --- ENVIRONMENT ---" << endl;
                    cout << "  Cloud Cover (Total):      " << block["cloud_cover"][i] << "%" << endl;
                    cout << "  Precipitation Amount:     " << block["precipitation"][i] << " mm" << endl;

                    cout << "  --- WIND METRICS ---" << endl;
                    cout << "  Wind Speed:               " << block["wind_speed_10m"][i] << " km/h | "
                         << std::fixed << std::setprecision(2) << (block["wind_speed_10m"][i].get<double>() / 3.6) << " m/s" << endl;
                    cout << "  Wind Gusts:               " << block["wind_gusts_10m"][i] << " km/h | "
                         << std::fixed << std::setprecision(2) << (block["wind_gusts_10m"][i].get<double>() / 3.6) << " m/s" << endl;
                    [[fallthrough]];

                case WEATHER_FETCH_MODE::MINIMAL:
                    cout << "  Temperature: " << block["temperature_2m"][i] << "°C" << endl;
                    cout << "  Rain Prob:   " << block["precipitation_probability"][i] << "%" << endl;
                    cout << "  Condition:   " << block["weather_code"][i] << endl;
                    break;
            }
            if ((i + 1) % 12 == 0 && (i + 1) < dataSize) {
                    cout << "\n[!] Showing 12 hours. Press ENTER to display the rest." << flush;
                    cin.get();
            }
        }
    }
}

string RequestForecast(WEATHER_RES res, int forecastDuraton, double latitude, double longitude)
{
	string response;
	CURL* curl = curl_easy_init();
    if (!curl) {
        cerr << "Failed to initialize curl" << endl;
        return "";
    }

    const string MAIN_URL = "https://api.open-meteo.com/v1/forecast?";
    string requestURL = MAIN_URL;
    switch (res)
    {
    	case WEATHER_RES::DAILY:
    		requestURL.append("latitude=" + to_string(latitude) + "&longitude=" + to_string(longitude) + "&forecast_days=" + to_string(forecastDuraton) + "&daily=temperature_2m_max,temperature_2m_min,apparent_temperature_max,apparent_temperature_min,sunrise,sunset,daylight_duration,sunshine_duration,uv_index_max,rain_sum,showers_sum,snowfall_sum,precipitation_sum,precipitation_hours,precipitation_probability_max,wind_speed_10m_max,wind_gusts_10m_max,wind_direction_10m_dominant,temperature_2m_mean,apparent_temperature_mean,cloud_cover_mean,cloud_cover_max,cloud_cover_min,precipitation_probability_min,relative_humidity_2m_mean,relative_humidity_2m_max,relative_humidity_2m_min,precipitation_probability_mean,surface_pressure_mean,surface_pressure_max,surface_pressure_min,visibility_mean,visibility_min,visibility_max,wind_speed_10m_min,wind_gusts_10m_min,weather_code");
    		break;
    	case WEATHER_RES::HOURLY:
    		requestURL.append("latitude=" + to_string(latitude) + "&longitude=" + to_string(longitude) + "&forecast_days=" + to_string(forecastDuraton) + "&hourly=temperature_2m,relative_humidity_2m,dew_point_2m,apparent_temperature,precipitation_probability,precipitation,showers,snowfall,rain,snow_depth,pressure_msl,surface_pressure,cloud_cover,cloud_cover_low,cloud_cover_high,cloud_cover_mid,visibility,wind_speed_10m,wind_direction_10m,wind_gusts_10m,weather_code");
    		break;
    }

    curl_easy_setopt(curl, CURLOPT_URL, requestURL.c_str());
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Weather++ (alexandrurahaian@gmail.com)");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    CURLcode rez = curl_easy_perform(curl);
    if (rez != CURLE_OK) {
        cerr << "curl_easy_perform() failed: " << curl_easy_strerror(rez) << endl;
    }
    curl_easy_cleanup(curl);
    return response;
}