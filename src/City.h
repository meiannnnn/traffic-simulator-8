#ifndef CITY_H
#define CITY_H

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include "Node.h"
#include "Building.h"
#include "Road.h"

class City {
public:
    City(const std::string& name);
    void addNode(const Node& node);
    void addBuilding(const Building& building);
    void addRoad(const Road& road);
    const std::string& getName() const;
    //const std::vector<Node>& getNodes() const;
    const std::vector<std::shared_ptr<Node>>& getNodes() const;
    const std::vector<Building>& getBuildings() const;
    const std::vector<Road>& getRoads() const;

    // Added a function to get a node by its id
    Node* findNode(int id) const;

private:
    std::string name;
    //std::vector<Node> nodes;
    std::vector<std::shared_ptr<Node>> nodes;
    std::vector<Building> buildings;
    std::vector<Road> roads;
    // Added a map to store the nodes by their id
    std::unordered_map<int, std::shared_ptr<Node>> nodeMap;
};

#endif
