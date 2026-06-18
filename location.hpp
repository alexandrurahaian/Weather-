#ifndef LOCATION_HPP
#define LOCATION_HPP

#include <string>


size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* userp);
std::string ExtractCity(const std::string& rawJson);
void ExtractCoords(const std::string cityName, double& latitude, double& longitude);
void HandleLatParse(std::string& cityName, double& lat, double& lon);
#endif