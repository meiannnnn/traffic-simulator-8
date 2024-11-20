#include "City.h"

City::City(const std::string& name) : name(name) {}

void City::addNode(const Node& node) {
    nodes.push_back(node);
}

void City::addBuilding(const Building& building) {
    buildings.push_back(building);
}

void City::addRoad(const Road& road) {
    roads.push_back(road);
}

const std::string& City::getName() const {
    return name;
}

const std::vector<Node>& City::getNodes() const {
    return nodes;
}

const std::vector<Building>& City::getBuildings() const {
    return buildings;
}

const std::vector<Road>& City::getRoads() const {
    return roads;
}
