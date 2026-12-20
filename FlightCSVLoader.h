#pragma once

#include "FlightRegistry.h"

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

inline bool loadFlightsFromCSV(const std::string& filename, FlightRegistry& registry) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return false;
    }
    std::string line;
    int localFlightIdCounter = 1; // Counter for assigning unique localFlightId
    // Skip the header line
    std::getline(file, line);
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        // Parse the CSV line and create a FlightEntry object
        // Add the flight entry to the registry
        std::stringstream ss(line);
        FlightEntry flight;
        std::string cell;

        flight.localFlightId = localFlightIdCounter++; // Assign a unique localFlightId

        auto nextInt = [&]() -> int {
            std::getline(ss, cell, ',');
            return cell.empty() ? 0 : std::stoi(cell);
        };

        auto nextStr = [&]() -> std::string {
            std::getline(ss, cell, ',');
            return cell.empty() ? "N/A" : cell;
        };

        auto nextChar = [&](char fallback = '\0') -> char {
            std::getline(ss, cell, ',');
            return cell.empty() ? fallback : cell[0];
        };

        flight.year = nextInt();
        flight.quarter = nextInt();
        flight.month = nextInt();
        flight.dayOfMonth = nextInt();
        flight.dayOfWeek = nextInt();
        flight.uniqueCarrier = nextStr();
        flight.originAirport = nextStr();
        flight.destinationAirport = nextStr();
        flight.departureDelay = nextInt();
        flight.departureDelay15 = nextInt();
        flight.departureTimeBlock = nextStr();
        flight.arrivalDelay = nextInt();
        flight.arrivalDelay15 = nextInt();
        flight.arrivalTimeBlock = nextStr();
        flight.cancellationCode = nextChar();
        flight.diverted = nextInt();
        flight.distance = nextInt();
        flight.carrierDelay = nextInt();
        flight.weatherDelay = nextInt();
        flight.nasDelay = nextInt();
        flight.securityDelay = nextInt();
        flight.lateAircraftDelay = nextInt();

        registry.addFlight(flight);
    }
    file.close();
    return true;
}
