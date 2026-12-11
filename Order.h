#ifndef MIDTERMPRO_ORDER_H
#define MIDTERMPRO_ORDER_H

#include <cstdint>
#include <string>

class Order {
public:
    std::string service_name;
    std::string agency_name;
    std::string customer_name;
    int priority;
    std::int64_t time;
    int identifier;
};

#endif //MIDTERMPRO_ORDER_H
