#pragma once

#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include "StringUtils.h"

struct AirportEntry {
    std::string airportCode; // 3-letter code of the airport
    std::string airportDescription; // Description of the airport
};

class AirportRegistry {
public:
    void addAirport(const AirportEntry& airport) {
        airports.push_back(airport);
    }
    bool removeAirport(const std::string& airportCode) {
        auto newEnd = std::remove_if(airports.begin(), airports.end(),
            [airportCode](const AirportEntry& airport) {
                return airport.airportCode == airportCode;
            });
        if (newEnd == airports.end()) {
            return false; // Airport not found
        }
        airports.erase(newEnd, airports.end());
        return true; // Airport removed successfully
    }

    const std::vector<AirportEntry>& getAirports() const {
        return airports;
    }
    void printAirport(const AirportEntry& airport) const {
        std::cout << "-> Airport Code: " << airport.airportCode
                  << "   Description: " << airport.airportDescription
                  << std::endl;
    }
    const AirportEntry* getAirport(const std::string& airportCode) const {
        auto it = std::find_if(airports.begin(), airports.end(),
            [&airportCode](const AirportEntry& airport) {
                return airport.airportCode == airportCode;
            });
        if (it != airports.end()) {
            return &(*it);
        }
        return nullptr; // Airport not found
    }

private:
    std::vector<AirportEntry> airports;
};