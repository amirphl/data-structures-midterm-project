#ifndef MIDTERMPRO_AGENCY_H
#define MIDTERMPRO_AGENCY_H

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#include "Order.h"
#include "Service.h"

class ANode {
private:
    static bool laterOrder(const Order *left, const Order *right) {
        if (left->priority != right->priority)
            return left->priority > right->priority;
        return left->time > right->time;
    }

public:
    std::string agency_name;
    ANode *next = nullptr;
    std::vector<Node *> nodes;
    std::vector<Order *> max_heap;

    ~ANode() {
        for (Order *order : max_heap)
            delete order;
    }

    void addOrder(Order *order) {
        max_heap.push_back(order);
        std::push_heap(max_heap.begin(), max_heap.end(), laterOrder);
    }

    Order *nextOrder() const {
        return max_heap.empty() ? nullptr : max_heap.front();
    }

    void satisfy_max_heap() {
        if (max_heap.empty())
            return;
        std::pop_heap(max_heap.begin(), max_heap.end(), laterOrder);
        delete max_heap.back();
        max_heap.pop_back();
    }
};

class Agency {
private:
    ANode *root;
    Service *se;

    ANode *whereIsAgency(const std::string &agency_name) const {
        ANode *p = root;
        while ((p = p->next))
            if (p->agency_name == agency_name)
                return p;
        return nullptr;
    }

    bool contain(const std::string &service_name, ANode *agency, int &loc) const {
        for (std::size_t i = 0; i < agency->nodes.size(); i++)
            if (agency->nodes[i]->service_name == service_name) {
                loc = static_cast<int>(i);
                return true;
            }
        return false;
    }

public:
    explicit Agency(Service *s) : root(new ANode()), se(s) {
        if (!se)
            std::cout << "Error : Null service class to Agency constructor ." << std::endl;
    }

    ~Agency() {
        while (root) {
            ANode *next = root->next;
            delete root;
            root = next;
        }
    }

    Agency(const Agency &) = delete;
    Agency &operator=(const Agency &) = delete;

    void addAgency(const std::string &agency_name) {
        ANode *p = root;
        while (p->next) {
            p = p->next;
            if (p->agency_name == agency_name) {
                std::cout << "Error : Agency " << agency_name << " exists." << std::endl;
                return;
            }
        }

        ANode *temp = new ANode();
        temp->agency_name = agency_name;
        p->next = temp;
        std::cout << "Agency " << agency_name << " added successfully." << std::endl;
    }

    void listAgencies() const {
        if (!root->next) {
            std::cout << "No agency is in list." << std::endl;
            return;
        }
        std::cout << "list of agencies :\n";
        ANode *q = root;
        while ((q = q->next))
            std::cout << q->agency_name << " , ";
        std::cout << std::endl;
    }

    void listServices() const {
        if (!root->next) {
            std::cout << "No agency is in list." << std::endl;
            return;
        }
        ANode *p = root;
        while ((p = p->next)) {
            std::cout << " - - - - - - -" << std::endl;
            std::cout << p->agency_name << " services : " << std::endl;
            for (Node *node : p->nodes) {
                std::cout << node->service_name << " ---> ";
                se->DFSServices(node->child);
                std::cout << "\n";
            }
        }
    }

    void addOffer(const std::string &service_name, const std::string &agency_name) {
        ANode *p = whereIsAgency(agency_name);
        if (!p) {
            std::cout << "Error : There is no agency named " << agency_name << " ." << std::endl;
            return;
        }

        int location = 0;
        if (contain(service_name, p, location)) {
            std::cout << "Error : This service is available in this agency." << std::endl;
            return;
        }

        Node *node = se->getRefrenceToMainService(service_name);
        if (!node) {
            std::cout << "Error : There is no service named " << service_name << " ." << std::endl;
            return;
        }

        p->nodes.push_back(node);
        std::cout << "Service " << service_name << " added to agency " << agency_name << " successfully." << std::endl;
    }

    void deleteService(const std::string &service_name, const std::string &agency_name) {
        ANode *p = whereIsAgency(agency_name);
        if (!p) {
            std::cout << "Error : There is no agency named " << agency_name << " ." << std::endl;
            return;
        }

        int loc = -1;
        if (!contain(service_name, p, loc)) {
            std::cout << "Error : This agency does not contain service " << service_name << " ." << std::endl;
            return;
        }

        p->nodes.erase(p->nodes.begin() + loc);
        se->deleteMainService(service_name);
        std::cout << "Service " << service_name << " deleted from agency " << agency_name << " successfully." << std::endl;
    }

    void order(const std::string &service_name, const std::string &agency_name,
               const std::string &customer_name, int priority, std::int64_t time, int identifier) {
        ANode *p = whereIsAgency(agency_name);
        if (!p) {
            std::cout << "Error : There is no agency named " << agency_name << " ." << std::endl;
            return;
        }

        bool found = false;
        for (Node *node : p->nodes) {
            found = se->contain(service_name, node, identifier);
            if (found)
                break;
        }
        if (!found) {
            std::cout << "Error : There is no service named " << service_name << " with input index." << std::endl;
            return;
        }

        Order *new_order = new Order();
        new_order->service_name = service_name;
        new_order->agency_name = agency_name;
        new_order->customer_name = customer_name;
        new_order->priority = priority;
        new_order->time = time;
        new_order->identifier = identifier;
        p->addOrder(new_order);
        std::cout << "Your order added to list of orders of agency successfully." << std::endl;
    }

    void listOrder(const std::string &agency_name) {
        ANode *p = whereIsAgency(agency_name);
        if (!p) {
            std::cout << "Error : There is no agency named " << agency_name << " for doing its orders ." << std::endl;
            return;
        }

        std::cout << "Agency " << agency_name << " orders : " << std::endl;
        int counter = 0;
        while (Order *order = p->nextOrder()) {
            std::cout << ++counter << "- " << std::endl
                      << "service name : " << order->service_name << order->identifier
                      << " , customer name : " << order->customer_name << std::endl
                      << "priority : " << order->priority << " , time : " << order->time << std::endl;
            p->satisfy_max_heap();
        }
    }
};

#endif //MIDTERMPRO_AGENCY_H
