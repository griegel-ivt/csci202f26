#include "Menus.h"

#include <iostream>
#include <algorithm>

std::string command;

bool displayMainMenu(FlightRegistry& flightRegistry, AirportRegistry& airportRegistry) {
    // Display main menu
    std::cout << "=== Airline Flight Analysis ===" << std::endl;
    std::cout << "1. Quick Query" << std::endl;
    std::cout << "2. Complex Query" << std::endl;
    std::cout << "3. Airport Code Lookup" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "===============================" << std::endl;

    if (std::getline(std::cin, command) && !command.empty()) {
        command = command.substr(0, 1);
    }
    while (command != "0" && command != "1" && command != "2" && command != "3" && command != "9") {
        std::cout << "Invalid command. Please try again." << std::endl;
        std::getline(std::cin, command);
        if (!command.empty()) {
            command = command.substr(0, 1);
        }
    }
    if (command == "1") {
        displayQuickQueryMenu(flightRegistry);
    } else if (command == "2") {
        displayComplexQueryMenu(flightRegistry);
    } else if (command == "3") {
        displayAirportCodeMenu(flightRegistry, airportRegistry);
    } else if (command == "0") {
        std::cout << "Exiting..." << std::endl;
        return false;
    } else if (command == "9") {
        devOptionsMenu(flightRegistry);
    }
    return true;
}

bool displayAnalysisMenu(std::vector<const FlightEntry*>& queryRegistry) {
    // Analysis menu for quick and complex queries
    std::cout << "============== Analysis Menu ==============" << std::endl;
    std::cout << "1. Flight Count" << std::endl;
    std::cout << "2. Median Delay" << std::endl;
    std::cout << "3. Delayed Flight Percentage" << std::endl;
    std::cout << "4. Cancelled or Diverted Flight Percentage" << std::endl;
    std::cout << "0. Back to Previous Menu" << std::endl;
    std::cout << "===========================================" << std::endl;

    if (std::getline(std::cin, command) && !command.empty()) {
        command = command.substr(0, 1);
    }
    while (command != "0" && command != "1" && command != "2" && command != "3" && command != "4") {
        std::cout << "Invalid command. Please try again." << std::endl;
        std::getline(std::cin, command);
        if (!command.empty()) {
            command = command.substr(0, 1);
        }
    }
    if (command == "1") {
        std::cout << "Flight Count: " << queryRegistry.size() << std::endl;
    } else if (command == "2") {
        // Calculate median delay
        double medianDelay = 0;
        std::vector<int> delays;
        for (const auto& flight : queryRegistry) {
            delays.push_back(flight->arrivalDelay);
        }
        if (!delays.empty()) {
            std::sort(delays.begin(), delays.end());
            size_t mid = delays.size() / 2;
            medianDelay = (delays.size() % 2 == 0) ? (delays[mid - 1] + delays[mid]) / 2.0 : delays[mid];
        }
        std::cout << "Median Delay: " << medianDelay << " minutes" << std::endl;
    } else if (command == "3") {
        // Calculate delayed (arrival delay >= 15 minutes) flight percentage
        int delayedCount = 0;
        for (const auto& flight : queryRegistry) {
            if (flight->arrivalDelay >= 15) {
                delayedCount++;
            }
        }
        double delayedPercentage = (queryRegistry.empty()) ? 0 : (static_cast<double>(delayedCount) / queryRegistry.size() * 100);
        std::cout << "Delayed Flight Percentage: " << delayedPercentage << "%" << std::endl;
    } else if (command == "4") {
        // Calculate cancelled or diverted flight percentage
        int cancelledOrDivertedCount = 0;
        for (const auto& flight : queryRegistry) {
            if (flight->cancellationCode != '\0' || flight->diverted) {
                cancelledOrDivertedCount++;
            }
        }
        double cancelledOrDivertedPercentage = (queryRegistry.empty()) ? 0 : (static_cast<double>(cancelledOrDivertedCount) / queryRegistry.size() * 100);
        std::cout << "Cancelled or Diverted Flight Percentage: " << cancelledOrDivertedPercentage << "%" << std::endl;
    } else if (command == "0") {
        return false;
    }
    return true;
}

std::string readOperator() {
    std::string input;
    std::cout << "Enter operator (<=, ==, >=): " << std::endl;
    if (std::getline(std::cin, input) && !input.empty()) {
        input = input.substr(0, 2);
    }
    while (input != "<=" && input != "==" && input != ">=") {
        std::cout << "Invalid command. Please try again." << std::endl;
        std::getline(std::cin, input);
        if (!input.empty()) {
            input = input.substr(0, 2);
        }
    }
    return input;
}
std::string readInteger() {
    std::string input;
    std::cout << "Enter an integer: " << std::endl;
    std::getline(std::cin, input);
    while (input.empty() || (!isdigit(input[0]) && input[0] != '-')) {
        std::cout << "Invalid input. Please enter an integer." << std::endl;
        std::getline(std::cin, input);
    }
    return input;
}
auto matchInt = [](int actual, const std::string& op, int target) -> bool {
    if (op == "<=") return actual <= target;
    if (op == "==") return actual == target;
    if (op == ">=") return actual >= target;
    return false;
};
bool displayFilterMenu(FlightRegistry& flightRegistry, std::vector<const FlightEntry*>& complexRegistry) {
    // Display filter menu
    std::string op;
    std::string val;

    std::cout << "======== Filter Menu ========" << std::endl;
    std::cout << "1. Filter by Carrier" << std::endl;
    std::cout << "2. Filter by Origin" << std::endl;
    std::cout << "3. Filter by Destination" << std::endl;
    std::cout << "4. Filter by Departure Delay" << std::endl;
    std::cout << "5. Filter by Arrival Delay" << std::endl;
    std::cout << "6. Filter by Distance" << std::endl;
    std::cout << "7. Filter by Day of Week" << std::endl;
    std::cout << "0. Back to Complex Query Menu" << std::endl;
    std::cout << "=============================" << std::endl;

    if (std::getline(std::cin, command) && !command.empty()) {
        command = command.substr(0, 1);
    }
    while (command != "0" && command != "1" && command != "2" && command != "3" && command != "4" && command != "5" && command != "6" && command != "7") {
        std::cout << "Invalid command. Please try again." << std::endl;
        std::getline(std::cin, command);
        if (!command.empty()) {
            command = command.substr(0, 1);
        }
    }
    if (command == "1") {
        // Filter by Carrier
        std::cout << "Enter carrier code: " << std::endl;
        std::getline(std::cin, val);
        const std::string target = val;
        complexRegistry.erase(std::remove_if(complexRegistry.begin(), complexRegistry.end(),
            [&](const FlightEntry* entry) {
                return toLower(entry->uniqueCarrier) != toLower(target);
            }), complexRegistry.end());
    } else if (command == "2") {
        // Filter by Origin
        std::cout << "Enter origin airport code: " << std::endl;
        std::getline(std::cin, val);
        const std::string target = val;
        complexRegistry.erase(std::remove_if(complexRegistry.begin(), complexRegistry.end(),
            [&](const FlightEntry* entry) {
                return toLower(entry->originAirport) != toLower(target);
            }), complexRegistry.end());
    } else if (command == "3") {
        // Filter by Destination
        std::cout << "Enter destination airport code: " << std::endl;
        std::getline(std::cin, val);
        const std::string target = val;
        complexRegistry.erase(std::remove_if(complexRegistry.begin(), complexRegistry.end(),
            [&](const FlightEntry* entry) {
                return toLower(entry->destinationAirport) != toLower(target);
            }), complexRegistry.end());
    } else if (command == "4") {
        // Filter by Departure Delay
        op = readOperator();
        val = readInteger();

        int target = std::stoi(val);
        complexRegistry.erase(std::remove_if(complexRegistry.begin(), complexRegistry.end(),
            [&](const FlightEntry* entry) {
                return !matchInt(entry->departureDelay, op, target);
            }), complexRegistry.end());
        
    } else if (command == "5") {
        // Filter by Arrival Delay
        op = readOperator();
        val = readInteger();

        int target = std::stoi(val);
        complexRegistry.erase(std::remove_if(complexRegistry.begin(), complexRegistry.end(),
            [&](const FlightEntry* entry) {
                return !matchInt(entry->arrivalDelay, op, target);
            }), complexRegistry.end());
    } else if (command == "6") {
        // Filter by Distance
        op = readOperator();
        val = readInteger();

        int target = std::stoi(val);
        complexRegistry.erase(std::remove_if(complexRegistry.begin(), complexRegistry.end(),
            [&](const FlightEntry* entry) {
                return !matchInt(entry->distance, op, target);
            }), complexRegistry.end());
    } else if (command == "7") {
        // Filter by Day of Week
        op = readOperator();
        std::cout << "Days of the week are numbered 1 (Monday) to 7 (Sunday)" << std::endl;
        val = readInteger();

        int target = std::stoi(val);
        complexRegistry.erase(std::remove_if(complexRegistry.begin(), complexRegistry.end(),
            [&](const FlightEntry* entry) {
                return !matchInt(entry->dayOfWeek, op, target);
            }), complexRegistry.end());
    } else if (command == "0") {
        return false;
    }
    return true;
}

void displayQuickQueryMenu(FlightRegistry& flightRegistry) {
    // Display quick query menu
    std::vector<const FlightEntry*> queryRegistry;

    std::cout << "=== Quick Query Menu ===" << std::endl;
    std::cout << "1. Query by Carrier" << std::endl;
    std::cout << "2. Query by Origin Airport" << std::endl;
    std::cout << "3. Query by Destination Airport" << std::endl;
    std::cout << "4. Query by Route" << std::endl;
    std::cout << "0. Back to Main Menu" << std::endl;
    std::cout << "========================" << std::endl;

    if (std::getline(std::cin, command) && !command.empty()) {
        command = command.substr(0, 1);
    }
    while (command != "0" && command != "1" && command != "2" && command != "3" && command != "4") {
        std::cout << "Invalid command. Please try again." << std::endl;
        std::getline(std::cin, command);
        if (!command.empty()) {
            command = command.substr(0, 1);
        }
    }
    if (command == "1") {
        std::cout << "Input Carrier: ";
        std::string carrier;
        std::getline(std::cin, carrier);
        queryRegistry = flightRegistry.getByCarrier(carrier);
        if (queryRegistry.empty()) {
            std::cout << "No flights found for carrier: " << carrier << std::endl;
            return;
        }
    } else if (command == "2") {
        std::cout << "Input Origin Airport: ";
        std::string origin;
        std::getline(std::cin, origin);
        queryRegistry = flightRegistry.getByOrigin(origin);
        if (queryRegistry.empty()) {
            std::cout << "No flights found for origin: " << origin << std::endl;
            return;
        }

    } else if (command == "3") {
        std::cout << "Input Destination Airport: ";
        std::string destination;
        std::getline(std::cin, destination);
        queryRegistry = flightRegistry.getByDestination(destination);
        if (queryRegistry.empty()) {
            std::cout << "No flights found for destination: " << destination << std::endl;
            return;
        }
    } else if (command == "4") {
        std::cout << "Input Origin Airport: ";
        std::string origin;
        std::getline(std::cin, origin);
        std::cout << "Input Destination Airport: ";
        std::string destination;
        std::getline(std::cin, destination);
        queryRegistry = flightRegistry.getByRoute(origin, destination);
        if (queryRegistry.empty()) {
            std::cout << "No flights found for route: " << origin << " -> " << destination << std::endl;
            return;
        }
        
    } else if (command == "0") {
        return;
    }
    std::cout << "Queried data ready for analysis." << std::endl;
    while(displayAnalysisMenu(queryRegistry)) {
        // Loop until the user chooses to exit the analysis menu
    };
}

void displayComplexQueryMenu(FlightRegistry& flightRegistry) {
    // Display complex query menu
    std::vector<const FlightEntry*> complexRegistry;
    for (const auto& flight : flightRegistry.getFlights()) {
        complexRegistry.push_back(&flight);
    }
    while (true) {
        // Display complex query options here
        std::cout << "=== Complex Query Menu ===" << std::endl;
        std::cout << "1. Apply Filter" << std::endl;
        std::cout << "2. Analyze Filtered Data" << std::endl;
        std::cout << "0. Back to Main Menu" << std::endl;
        std::cout << "==========================" << std::endl;

        if (std::getline(std::cin, command) && !command.empty()) {
            command = command.substr(0, 1);
        }
        while (command != "0" && command != "1" && command != "2") {
            std::cout << "Invalid command. Please try again." << std::endl;
            std::getline(std::cin, command);
            if (!command.empty()) {
                command = command.substr(0, 1);
            }
        }
        if (command == "1") {
            while(displayFilterMenu(flightRegistry, complexRegistry)) {
                // Loop until the user chooses to exit the filter menu
            }
        } else if (command == "2") {
            while(displayAnalysisMenu(complexRegistry)) {
                // Loop until the user chooses to exit the analysis menu
            }
        } else if (command == "0") {
            break;
        }
    }
}

void displayAirportCodeMenu(FlightRegistry& flightRegistry, AirportRegistry& airportRegistry) {
    // Display airport code lookup menu
    std::cout << "=== Airport Code Lookup Menu ===" << std::endl;
    std::cout << "1. Lookup by Airport Code" << std::endl;
    std::cout << "2. Lookup by Airport Name" << std::endl;
    std::cout << "0. Back to Main Menu" << std::endl;
    std::cout << "================================" << std::endl;

    if (std::getline(std::cin, command) && !command.empty()) {
        command = command.substr(0, 1);
    }
    while (command != "0" && command != "1" && command != "2") {
        std::cout << "Invalid command. Please try again." << std::endl;
        std::getline(std::cin, command);
        if (!command.empty()) {
            command = command.substr(0, 1);
        }
    }
    if (command == "1") {
        std::cout << "Input Airport Code: ";
        std::string airportCode;
        std::getline(std::cin, airportCode);
        const auto& airport = airportRegistry.getAirport(airportCode);
        if (airport) {
            airportRegistry.printAirport(*airport);
            std::cout << std::endl;
        } else {
            std::cout << "Airport not found." << std::endl;
        }
    } else if (command == "2") {
        std::cout << "Input Airport Name: ";
        std::string airportName;
        std::getline(std::cin, airportName);
        bool found = false;
        for (const auto& airport : airportRegistry.getAirports()) {
            if (toLower(airport.airportDescription).find(toLower(airportName)) != std::string::npos) {
                airportRegistry.printAirport(airport);
                found = true;
            }
        }
        if (found) {
            std::cout << std::endl;
        }
        if (!found) {
            std::cout << "No airports found with that name." << std::endl;
        }
    } else if (command == "0") {
        return;
    }

}

void devOptionsMenu(FlightRegistry& flightRegistry) {
    std::cout << "=== Developer Options Menu ===" << std::endl;
    std::cout << "J. Print first N flights" << std::endl;
    std::cout << "0. Back to Main Menu" << std::endl;
    std::cout << "==============================" << std::endl;

    if (std::getline(std::cin, command) && !command.empty()) {
        command = command.substr(0, 1);
    }
    while (command != "0" && command != "J") {
        std::cout << "Invalid command. Please try again." << std::endl;
        std::getline(std::cin, command);
        if (!command.empty()) {
            command = command.substr(0, 1);
        }
    }
    if (command == "J") {
        std::cout << "Input N: ";
        int N;
        std::cin >> N;
        std::cin.ignore();

        for (int i = 0; i < N && i < flightRegistry.getFlights().size(); ++i) {
            const auto& flight = flightRegistry.getFlights().at(i);
            flightRegistry.printFlight(flight);
        }
    } else if (command == "0") {
        return;
    }
}