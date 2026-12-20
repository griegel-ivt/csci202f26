#pragma once

#include "AirportRegistry.h"

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

inline bool loadAirportsFromCSV(const std::string& filename, AirportRegistry& registry) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return false;
    }
    std::string line;
    // Skip the header line
    std::getline(file, line);
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        // Parse the CSV line and create a AirportEntry object
        // Add the airport entry to the registry
        std::stringstream ss(line);
        AirportEntry airport;
        std::string rawCode;
        std::string rawDescription;

        auto stripQuotes = [&](std::string s) -> std::string {
            if (!s.empty() && s.front() == '"') {
                s.erase(0, 1);
            }
            if (!s.empty() && s.back() == '"') {
                s.pop_back();
            }
            return s;
        };

        std::getline(ss, rawCode, ',');
        airport.airportCode = stripQuotes(rawCode);

        std::getline(ss, rawDescription); // Read the rest of the line
        airport.airportDescription = stripQuotes(rawDescription);

        registry.addAirport(airport);
    }
    file.close();
    return true;
}
