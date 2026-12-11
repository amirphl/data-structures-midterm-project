#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include "Agency.h"
#include "Service.h"

int main() {
    Service service;
    Agency agency(&service);
    std::ostringstream output;
    std::streambuf *previous = std::cout.rdbuf(output.rdbuf());

    service.addService("repair");
    service.addSubService("engine", "repair", 0);
    agency.addAgency("central");
    agency.addOffer("repair", "central");
    agency.order("engine", "central", "late-low", 3, 100, 0);
    agency.order("repair", "central", "late-high", 1, 200, 0);
    agency.order("repair", "central", "early-high", 1, 100, 0);
    agency.listOrder("central");
    agency.listOrder("central");

    std::cout.rdbuf(previous);
    const std::string text = output.str();
    const std::size_t early = text.find("early-high");
    const std::size_t lateHigh = text.find("late-high");
    const std::size_t low = text.find("late-low");
    assert(early != std::string::npos);
    assert(lateHigh != std::string::npos);
    assert(low != std::string::npos);
    assert(early < lateHigh && lateHigh < low);
    assert(text.find("Agency central orders", early + 1) != std::string::npos);

    std::cout << "Service, agency, and priority-order smoke test passed." << std::endl;
    return 0;
}
