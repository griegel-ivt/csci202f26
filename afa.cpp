// Compile with: g++ afa.cpp Menus.cpp -o afa
// Run with: ./afa

#include <iostream>
#include <string>
#include <vector>
#include "FlightCSVLoader.h"
#include "AirportCSVLoader.h"
#include "Menus.h"

int main() {
    FlightRegistry flightRegistry;
    AirportRegistry airportRegistry;
    loadFlightsFromCSV("T_ONTIME_REPORTING.csv", flightRegistry);
    loadAirportsFromCSV("L_AIRPORT.csv", airportRegistry);

    while (displayMainMenu(flightRegistry, airportRegistry)) {
        // Main menu will handle navigation
    }

    return 0;
}