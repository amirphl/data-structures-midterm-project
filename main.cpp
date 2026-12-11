#include <chrono>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Agency.h"
#include "Service.h"

int main() {
    Service service;
    Agency agency(&service);
    std::string command;

    while (std::getline(std::cin, command)) {
        std::istringstream input(command);
        std::vector<std::string> tokens;
        for (std::string token; input >> token;)
            tokens.push_back(token);

        if (tokens.empty())
            continue;
        if (tokens[0] == "exit")
            break;

        try {
            if (tokens[0] == "add" && tokens.at(1) == "service")
                service.addService(tokens.at(2));
            else if (tokens[0] == "add" && tokens.at(1) == "subservice")
                service.addSubService(tokens.at(2), tokens.at(4), std::stoi(tokens.at(7)));
            else if (tokens[0] == "add" && tokens.at(1) == "offer")
                agency.addOffer(tokens.at(2), tokens.at(4));
            else if (tokens[0] == "add" && tokens.at(1) == "agency")
                agency.addAgency(tokens.at(2));
            else if (tokens[0] == "list" && tokens.at(1) == "services" && tokens.size() == 2)
                agency.listServices();
            else if (tokens[0] == "list" && tokens.at(1) == "agencies")
                agency.listAgencies();
            else if (tokens[0] == "list" && tokens.at(1) == "services" && tokens.at(2) == "from")
                service.listServicesFrom(tokens.at(3));
            else if (tokens[0] == "list" && tokens.at(1) == "orders")
                agency.listOrder(tokens.at(2));
            else if (tokens[0] == "delete")
                agency.deleteService(tokens.at(1), tokens.at(3));
            else if (tokens[0] == "order") {
                const std::int64_t time = std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::system_clock::now().time_since_epoch()).count();
                agency.order(tokens.at(1), tokens.at(3), tokens.at(5), std::stoi(tokens.at(7)),
                             time, std::stoi(tokens.at(9)));
            } else if (tokens[0] == "all")
                service.listServices();
            else
                std::cout << "Unknown or incomplete command." << std::endl;
        } catch (const std::out_of_range &) {
            std::cout << "Unknown or incomplete command." << std::endl;
        } catch (const std::invalid_argument &) {
            std::cout << "Numeric arguments must be valid integers." << std::endl;
        }
    }
    return 0;
}
