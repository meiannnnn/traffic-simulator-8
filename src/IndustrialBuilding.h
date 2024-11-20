#ifndef INDUSTRIAL_BUILDING_H
#define INDUSTRIAL_BUILDING_H

#include "Building.h"
#include <vector>
#include <string>

class IndustrialBuilding : public Building {
public:
    IndustrialBuilding(int id, int capacity, int x, int y);
    void addWorker(const std::string& worker);
    const std::vector<std::string>& getWorkers() const;

private:
    std::vector<std::string> workers;
};

#endif
