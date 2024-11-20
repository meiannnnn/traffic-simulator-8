#include "ResidentialBuilding.h"

ResidentialBuilding::ResidentialBuilding(int id, int capacity, int x, int y)
    : Building(id, "Residential", capacity, x, y) {}

void ResidentialBuilding::addResident(const std::string& resident) {
    residents.push_back(resident);
}

const std::vector<std::string>& ResidentialBuilding::getResidents() const {
    return residents;
}
