#include <iostream>
#include <string>
#include "location.hpp"
#include "weather.hpp"

using namespace std;

void Initialise() {
    cout << "Weather++ Version 0.0.1\n";
    cout << "1 for latitude & longitude\n2 for city name\n: ";
}

int main() {
    
    WEATHER_RES chosenRes = WEATHER_RES::HOURLY;
    WEATHER_FETCH_MODE fetchMode = WEATHER_FETCH_MODE::MINIMAL;
    string cityName = ""; 
    int option, forecast_days = 3;

    double lat, lon;

    Initialise();
    cin >> option;
    if (option == 1) {
        HandleLatParse(cityName, lat, lon);
    } else {
        cout << "City name: ";
        cin.ignore();
        getline(cin, cityName);
        cout << "Getting coordinates of location...\n";
        ExtractCoords(cityName, lat, lon);
    }

    cout << "Choose a forecast type:\n";
    cout << "1. HOURLY\n";
    cout << "2. DAILY\n";
    cout << ": ";
    cin >> option;
    
    if (option == 1) chosenRes = WEATHER_RES::HOURLY;
    else if (option == 2) chosenRes = WEATHER_RES::DAILY;

    cout << "How detailed would you like your forecast to be?\n";
    cout << "1. Full forecast\n";
    cout << "2. Detailed forecast\n";
    cout << "3. Minimal forecast\n";
    cout << ": ";
    cin >> option;

    if (option == 1) fetchMode = WEATHER_FETCH_MODE::FULL;
    else if (option == 2) fetchMode = WEATHER_FETCH_MODE::DETAILED;
    else if (option == 3) fetchMode = WEATHER_FETCH_MODE::MINIMAL;

    cout << "Number of days: ";
    cin >> forecast_days;

    cout << "Forecast settings:\n";
    cout << "City: " << cityName << "| LAT: " << lat << "; LON: " << lon << "\n";
    cout << "Forecast type: " << (chosenRes == WEATHER_RES::DAILY ? "daily" : "hourly") << " | Forecast detail: " << (option == 1 ? "full" : (option == 2 ? "detailed" : "minimal")) << "\n";
    cout << "Would you like to proceed? (y/n): ";
    cout << endl;
    char v;
    cin >> v;
    if (v != 'y')
    {
        cout << "Cancelled." << endl;
        return 0;
    }

    cout << "Fetching weather..." << endl;
    string request = RequestForecast(chosenRes, forecast_days, lat, lon);
    DisplayForecast(request, chosenRes, fetchMode);
    return 0;
}