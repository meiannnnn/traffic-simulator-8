#ifndef CITY_H
#define CITY_H

#include <string>
#include <vector>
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
    const std::vector<Node>& getNodes() const;
    const std::vector<Building>& getBuildings() const;
    const std::vector<Road>& getRoads() const;

private:
    std::string name;
    std::vector<Node> nodes;
    std::vector<Building> buildings;
    std::vector<Road> roads;
};

#endif
