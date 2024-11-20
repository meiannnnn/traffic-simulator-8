#ifndef COMMERCIAL_BUILDING_H
#define COMMERCIAL_BUILDING_H

#include "Building.h"
#include <vector>
#include <string>

class CommercialBuilding : public Building {
public:
    CommercialBuilding(int id, int capacity, int x, int y, const std::string& storeType);
    const std::string& getStoreType() const;
    void addCustomer(const std::string& customer);
    const std::vector<std::string>& getCustomers() const;

private:
    std::string storeType;
    std::vector<std::string> customers;
};

#endif
