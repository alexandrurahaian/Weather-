#include "location.hpp"
#include <iostream>
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <string>
#include <algorithm>

using namespace std;
using json = nlohmann::json;


void readLatLon(double &latitude, double &longitude) {
    cout << "Latitude: ";
    cin >> latitude;
    cout << "Longitude: ";
    cin >> longitude;
}

size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* userp) {
    size_t totalSize = size * nmemb;
    if (userp) {
        userp->append((char*)contents, totalSize);
    }
    return totalSize;
}

string ExtractCity(const string& rawJson) {
    string cityName = "";
    try {
        json data = json::parse(rawJson);
        if (data.contains("address")) {
            auto address = data["address"];
            if (address.contains("city")) cityName = address["city"];
            else if (address.contains("town")) cityName = address["town"];
            else if (address.contains("village")) cityName = address["village"];
            else if (address.contains("county")) cityName = address["county"];
        }
        if (cityName.empty() && data.contains("display_name")) {
            cityName = data["display_name"];
        }
    }
    catch (json::parse_error& e) {
        cerr << "JSON PARSE ERROR " << e.what() << endl;
    }
    return cityName;
}

void ExtractCoords(string cityName, double &latitude, double &longitude)
{
    CURL* curl = curl_easy_init();
    if (!curl) {
        cerr << "Failed to initialize curl" << endl;
        return;
    }
    replace(cityName.begin(), cityName.end(), ' ', '+');
    string url = "https://nominatim.openstreetmap.org/search?q=" + cityName + "&format=json";

    string readBuffer;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Weather++ (alexandrurahaian@gmail.com)");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
    
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << endl; 
        curl_easy_cleanup(curl);
        return;
    }
    curl_easy_cleanup(curl);
    
    try 
    {
        json data = json::parse(readBuffer);
        if (data.is_array() && !data.empty())
        {
            auto first = data[0];
            if (first.contains("lat") && first.contains("lon"))
            {
                string lat_data = first["lat"];
                string lon_data = first["lon"];
                latitude = stod(lat_data);
                longitude = stod(lon_data);
            }
        }
    }
    catch (json::parse_error& e) {
        cerr << "JSON PARSE ERROR " << e.what() << endl;
        cerr << "Raw response was: " << readBuffer << endl;
        cerr << "No location results found for: " << cityName << endl;
    }
}

void HandleLatParse(string& cityName, double& lat, double& lon) {
    CURL* curl = curl_easy_init();
    if (!curl) {
        cerr << "Failed to initialize curl" << endl;
        return;
    }
    readLatLon(lat, lon);
     
    string latStr = to_string(lat);
    string lonStr = to_string(lon);
    string url = "https://nominatim.openstreetmap.org/reverse?format=json&lat=" + latStr + "&lon=" + lonStr;

    string readBuffer;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Weather++ (alexandrurahaian@gmail.com)");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);

    CURLcode res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << endl; 
        curl_easy_cleanup(curl);
        return;
    }
    cityName = ExtractCity(readBuffer);
    curl_easy_cleanup(curl);
}