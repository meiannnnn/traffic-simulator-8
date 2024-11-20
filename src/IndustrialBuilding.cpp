#include "IndustrialBuilding.h"

IndustrialBuilding::IndustrialBuilding(int id, int capacity, int x, int y)
    : Building(id, "Industrial", capacity, x, y) {}

void IndustrialBuilding::addWorker(const std::string& worker) {
    workers.push_back(worker);
}

const std::vector<std::string>& IndustrialBuilding::getWorkers() const {
    return workers;
}
