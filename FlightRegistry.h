#pragma once

#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include "StringUtils.h"

struct FlightEntry {
    int localFlightId; // Unique identifier for the flight entry
    int year; // Year of the flight
    int quarter; // Quarter of the year (1-4)
    int month; // Month of the year (1-12)
    int dayOfMonth; // Day of the month (1-31)
    int dayOfWeek; // Day of the week (1 = Monday, 7 = Sunday)
    std::string uniqueCarrier; // Unique carrier code (e.g., "AA" for American Airlines)
    std::string originAirport; // 3-letter code of the origin airport
    std::string destinationAirport; // 3-letter code of the destination airport
    int departureDelay; // Departure delay in minutes (negative if early)
    int departureDelay15; // Departure delay in 15-minute intervals (0 if early)
    std::string departureTimeBlock; // Time block of the departure ("0001-0559" for "12:00AM to 5:59AM", and "0600-0659" for "6:00AM to 6:59AM" continuing until "2300-2359" for "11:00PM to 11:59PM")
    int arrivalDelay; // Arrival delay in minutes (negative if early)
    int arrivalDelay15; // Arrival delay in 15-minute intervals (0 if early)
    std::string arrivalTimeBlock; // Time block of the arrival ("0001-0559" for "12:00AM to 5:59AM", and "0600-0659" for "6:00AM to 6:59AM" continuing until "2300-2359" for "11:00PM to 11:59PM")
    char cancellationCode; // Reason for cancellation (A = carrier, B = weather, C = NAS, D = security)
    int diverted; // 1 if the flight was diverted, 0 otherwise
    int distance; // Distance of the flight in miles
    int carrierDelay; // Carrier delay in minutes
    int weatherDelay; // Weather delay in minutes
    int nasDelay; // NAS delay in minutes
    int securityDelay; // Security delay in minutes
    int lateAircraftDelay; // Late aircraft delay in minutes
};


class FlightRegistry {
public:
    void addFlight(const FlightEntry& flight) {
        flights.push_back(flight);
    }
    bool removeFlight(const int localFlightId) {
        auto newEnd = std::remove_if(flights.begin(), flights.end(),
            [localFlightId](const FlightEntry& flight) {
                return flight.localFlightId == localFlightId;
            });
        if (newEnd == flights.end()) {
            return false; // Flight not found
        }
        flights.erase(newEnd, flights.end());
        return true; // Flight removed successfully
    }

    const std::vector<FlightEntry>& getFlights() const {
        return flights;
    }
    void printFlight(const FlightEntry& flight) const {
        std::cout << "Flight ID: " << flight.localFlightId
                  << ", Year: " << flight.year
                  << ", Quarter: " << flight.quarter
                  << ", Month: " << flight.month
                  << ", Day of Month: " << flight.dayOfMonth
                  << ", Day of Week: " << flight.dayOfWeek << ", " << std::endl
                  << "Carrier: " << flight.uniqueCarrier
                  << ", Origin Airport: " << flight.originAirport
                  << ", Destination Airport: " << flight.destinationAirport << ", " << std::endl
                  << "Departure Delay: " << flight.departureDelay
                  << ", Departure Delay 15-Group: " << flight.departureDelay15
                  << ", Departure Time Block: " << flight.departureTimeBlock
                  << ", Arrival Delay: " << flight.arrivalDelay
                  << ", Arrival Delay 15-Group: " << flight.arrivalDelay15
                  << ", Arrival Time Block: " << flight.arrivalTimeBlock << ", " << std::endl
                  << "Cancellation Code: " << flight.cancellationCode
                  << ", Diverted: " << flight.diverted
                  << ", Distance: " << flight.distance << ", " << std::endl
                  << "Carrier Delay: " << flight.carrierDelay
                  << ", Weather Delay: " << flight.weatherDelay
                  << ", NAS Delay: " << flight.nasDelay
                  << ", Security Delay: " << flight.securityDelay
                  << ", Late Aircraft Delay: " << flight.lateAircraftDelay
                  << std::endl << std::endl;
    }

    std::vector<const FlightEntry*> getByCarrier(const std::string& carrier) const {
        std::vector<const FlightEntry*> matches;
        for (const auto& flight : flights) {
            if (toLower(flight.uniqueCarrier) == toLower(carrier)) {
                matches.push_back(&flight);
            }
        }
        return matches;
    }

    std::vector<const FlightEntry*> getByOrigin(const std::string& origin) const {
        std::vector<const FlightEntry*> matches;
        for (const auto& flight : flights) {
            if (toLower(flight.originAirport) == toLower(origin)) {
                matches.push_back(&flight);
            }
        }
        return matches;
    }

    std::vector<const FlightEntry*> getByDestination(const std::string& destination) const {
        std::vector<const FlightEntry*> matches;
        for (const auto& flight : flights) {
            if (toLower(flight.destinationAirport) == toLower(destination)) {
                matches.push_back(&flight);
            }
        }
        return matches;
    }

    std::vector<const FlightEntry*> getByRoute(const std::string& origin, const std::string& destination) const {
        std::vector<const FlightEntry*> matches;
        for (const auto& flight : flights) {
            if (toLower(flight.originAirport) == toLower(origin) && toLower(flight.destinationAirport) == toLower(destination)) {
                matches.push_back(&flight);
            }
        }
        return matches;
    }
private:
    std::vector<FlightEntry> flights;
};
