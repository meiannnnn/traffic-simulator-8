#ifndef CITY_H
#define CITY_H

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include "Node.h"
#include "Building.h"
#include "Road.h"
#include "Person.h"

class City {
public:
    City(const std::string& name);
    void addNode(const Node& node);
    void addBuilding(const Building& building);
    void addRoad(const Road& road);
    const std::string& getName() const;
    //const std::vector<Node>& getNodes() const;
    const std::vector<std::shared_ptr<Node>>& getNodes() const;
    //const std::vector<Building>& getBuildings() const;
    const std::vector<std::shared_ptr<Building>>& getBuildings() const;
    const std::vector<Road>& getRoads() const;

    // Added a function to get a node by its id
    Node* findNode(int id) const;
    //Lookup function for building
    std::shared_ptr<Building> getBuilding(int id) const;
    //Function to add person
    void addPerson(std::shared_ptr<Person> person);


private:
    std::string name;
    //std::vector<Node> nodes;
    std::vector<std::shared_ptr<Node>> nodes;
    //std::vector<Building> buildings;
    std::vector<std::shared_ptr<Building>> buildings; // Changed to shared_ptr for new function getBuilding
    std::vector<Road> roads;
    std::vector<std::shared_ptr<Person>> persons;
    
    // Added a map to store the nodes by their id
    std::unordered_map<int, std::shared_ptr<Node>> nodeMap;
    std::unordered_map<int, std::shared_ptr<Building>> buildingMap;
    std::unordered_map<int, std::shared_ptr<Person>> personMap;
};

#endif
