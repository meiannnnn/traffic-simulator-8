#ifndef RESIDENTIAL_BUILDING_H
#define RESIDENTIAL_BUILDING_H

#include "Building.h"
#include <vector>
#include <string>

class ResidentialBuilding : public Building {
public:
    ResidentialBuilding(int id, int capacity, int x, int y);
    void addResident(const std::string& resident);
    const std::vector<std::string>& getResidents() const;

private:
    std::vector<std::string> residents;
};

#endif
