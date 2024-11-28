#include "City.h"
#include <iostream>

City::City(const std::string& name) : name(name) {}

void City::addNode(const Node& node) {
    // nodes.push_back(node);
    auto nodePtr = std::make_shared<Node>(node);
    nodes.push_back(nodePtr);
    nodeMap[node.getId()] = nodePtr;
    // Modified this function to further complicate it but makes it easier for FileHandler
}

void City::addBuilding(const Building& building) {
    auto buildingPtr = std::make_shared<Building>(building);
    buildings.push_back(buildingPtr);
    buildingMap[building.getId()] = buildingPtr;
}

void City::addRoad(const Road& road) {
    roads.push_back(road);
}

const std::string& City::getName() const {
    return name;
}

const std::vector<std::shared_ptr<Node>>& City::getNodes() const {
    return nodes;
}

const std::vector<std::shared_ptr<Building>>& City::getBuildings() const {
    return buildings;
}

const std::vector<Road>& City::getRoads() const {
    return roads;
}

Node* City::findNode(int id) const {
    auto it = nodeMap.find(id);
    if (it != nodeMap.end()) {
        return it->second.get();
    }
    return nullptr;
}

std::shared_ptr<Building> City::getBuilding(int id) const {
    auto it = buildingMap.find(id);
    if (it != buildingMap.end()) {
        return it->second;
    }
    return nullptr;
}

void City::addPerson(std::shared_ptr<Person> person) {
    if (!person) {
        std::cerr << "null Person is not allowed in the City." << std::endl;
        return;
    }

    int id = person->getId();
    
    // Check for duplicate ID
    if (personMap.find(id) != personMap.end()) {
        std::cerr << "Person with ID " << id << " already exists in the City. Doppelgangers are not allowed." << std::endl;
        return;
    }

    persons.push_back(person);
    personMap[id] = person;
}
