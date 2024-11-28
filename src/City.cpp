#include "City.h"

City::City(const std::string& name) : name(name) {}

void City::addNode(const Node& node) {
    // nodes.push_back(node);
    auto nodePtr = std::make_shared<Node>(node);
    nodes.push_back(nodePtr);
    nodeMap[node.getId()] = nodePtr;
    // Modified this function to further complicate it but makes it easier for FileHandler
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

const std::vector<std::shared_ptr<Node>>& City::getNodes() const {
    return nodes;
}

const std::vector<Building>& City::getBuildings() const {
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
