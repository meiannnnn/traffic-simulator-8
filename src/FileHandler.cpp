#include "FileHandler.h"
#include "tinyxml2.h"
#include <iostream>
#include <sstream>

// This file uses tinyxml2, so if it does not work for you, it means that you don't have it installed.
// UPDATE: tinyxml2 is already included in the project

using namespace tinyxml2; // This is to avoid writing tinyxml2::XMLElement every time.

bool FileHandler::ReadXML(const std::string& filePath, City& city) {
    XMLDocument doc; // Create an empty corpse for the data file.

    // Load the data file
    if (doc.LoadFile(filePath.c_str()) != tinyxml2::XML_SUCCESS) {
        std::cerr << "Error loading file." << std::endl;
        return false;
    }

    XMLElement* cityElement = doc.FirstChildElement("City");
    if (!cityElement) {
        std::cerr << "<City> not found." << std::endl;
        return false;
    }

    // Parse everything
    parseNodes(cityElement->FirstChildElement("Nodes"), city);
    parseRoads(cityElement->FirstChildElement("Roads"), city);
    parseBuildings(cityElement->FirstChildElement("Buildings"), city);

    return true; // Should be true if nothing goes wrong.
}

void FileHandler::parseNodes(XMLElement* nodes, City& city) {
    if (!nodes) {
        std::cerr << "<Nodes> not found." << std::endl;
        return;
    }

    XMLElement* node = nodes->FirstChildElement("Node");
    while (node) {
        int id = node->IntAttribute("id"); 
        const char* position = node->Attribute("position"); 

        if (position) {
            std::istringstream posStream(position);
            float x, y;
            char comma;
            posStream >> x >> comma >> y;
            Node newNode = Node(id, x, y);
            city.addNode(newNode); // Should be working now
        } else {
            std::cerr << "Failed to add node." << std::endl;
        }

        node = node->NextSiblingElement("Node"); // Switch to the next one immediately after we're done with the current.
    }
}

void FileHandler::parseRoads(XMLElement* roads, City& city) {
    if (!roads) {
        std::cerr << "<Roads> not found." << std::endl;
        return;
    }

    XMLElement* road = roads->FirstChildElement("Road");
    while (road) {
        int id = road->IntAttribute("id");
        int startNodeId = road->IntAttribute("startNode");
        int endNodeId = road->IntAttribute("endNode");

        if (startNodeId && endNodeId) {
            Node* startNode = city.findNode(startNodeId);
            Node* endNode = city.findNode(endNodeId);
            Road newRoad = Road(id, startNode, endNode, 2, 0); // Adjusted to match the constructor
            city.addRoad(newRoad);
        } else {
            std::cerr << "Something (or everything) is missing." << std::endl;
        }

        road = road->NextSiblingElement("Road");
    }
}

void FileHandler::parseBuildings(XMLElement* buildings, City& city) {
    if (!buildings) {
        std::cerr << "<Buildings> not found." << std::endl;
        return;
    }

    XMLElement* building = buildings->FirstChildElement("Building");
    while (building) {
        int id = building->IntAttribute("id");
        const char* type = building->Attribute("type");
        int capacity;
        const char* position = building->Attribute("position");

        if (id && type && building->QueryIntAttribute("capacity", &capacity) == XML_SUCCESS && position) {
            std::istringstream posStream(position);
            float x, y;
            char comma;
            posStream >> x >> comma >> y;

            Building newBuilding = Building(id, type, capacity, x, y);
            city.addBuilding(newBuilding);

            // Parse human id for the next function
            if (strcmp(type, "Residential") == 0 || strcmp(type, "Commercial") == 0 || strcmp(type, "Industrial") == 0) {
                XMLElement* people = building->FirstChildElement(
                    strcmp(type, "Residential") == 0 ? "Residents" : "Employees"); // Use building type to classify if the people there are residents or corporal slaves.
                
                if (people) {
                    XMLElement * person = people->FirstChildElement("Person");
                    while (person) {
                        parsePerson(person, city);
                        person = person->NextSiblingElement("Person");
                    }
                }
            }
        } else {
            std::cerr << "Something (or everything) is missing." << std::endl;
        }

        building = building->NextSiblingElement("Building");
    }
}

void FileHandler::parsePerson(XMLElement* person, City& city) {
    int id = person->IntAttribute("id");
    const char* name = person->Attribute("name");
    int age;
    int home_id = person->IntAttribute("home");
    int work_id = person->IntAttribute("work");

    if (id && name && person->QueryIntAttribute("age", &age) == XML_SUCCESS && home_id && work_id) {
        std::shared_ptr<Building> home = city.getBuilding(home_id);
        std::shared_ptr<Building> work = city.getBuilding(work_id);
        if (!home || !work) {
            std::cerr << "Cannot find home or work for this person." << std::endl;
            return;
        }	

        auto new_person = std::make_shared<Person>(id, home, work, name, age);

        // Parse schedule trips
        XMLElement* trips = person->FirstChildElement("ScheduleTrips");
        if (trips) {
            XMLElement* trip = trips->FirstChildElement("Trip");
            while (trip) {
                const char* start_time = trip->Attribute("start");
                const char* end_time = trip->Attribute("end");
                int start_node_id = trip->IntAttribute("startNode");
                int end_node_id = trip->IntAttribute("endNode");

                Node* start_node = city.findNode(start_node_id);
                Node* end_node = city.findNode(end_node_id);

                if (start_time && end_time && start_node && end_node) {
                    Trip trip{start_node, end_node, start_time, end_time};
                    new_person->addTrip(trip);

                } else {
                    std::cerr << "Something (or everything) is missing." << std::endl;
                }

                trip = trip->NextSiblingElement("Trip");
            }
        }

        city.addPerson(new_person);
        
    } else {
        std::cerr << "Something (or everything) is missing." << std::endl;
    }
}