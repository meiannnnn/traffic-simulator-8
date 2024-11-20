#include "CommercialBuilding.h"

CommercialBuilding::CommercialBuilding(int id, int capacity, int x, int y, const std::string& storeType)
    : Building(id, "Commercial", capacity, x, y), storeType(storeType) {}

const std::string& CommercialBuilding::getStoreType() const {
    return storeType;
}

void CommercialBuilding::addCustomer(const std::string& customer) {
    customers.push_back(customer);
}

const std::vector<std::string>& CommercialBuilding::getCustomers() const {
    return customers;
}
