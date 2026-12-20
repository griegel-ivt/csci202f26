#pragma once

#include "FlightRegistry.h"
#include "AirportRegistry.h"
#include <string>

bool displayMainMenu(FlightRegistry& flightRegistry, AirportRegistry& airportRegistry);
bool displayAnalysisMenu(std::vector<const FlightEntry*>& queryRegistry);
std::string readOperator();
std::string readInteger();
bool displayFilterMenu(FlightRegistry& flightRegistry, std::vector<const FlightEntry*>& complexRegistry);
void displayQuickQueryMenu(FlightRegistry& flightRegistry);
void displayComplexQueryMenu(FlightRegistry& flightRegistry);
void displayAirportCodeMenu(FlightRegistry& flightRegistry, AirportRegistry& airportRegistry);
void devOptionsMenu(FlightRegistry& flightRegistry);