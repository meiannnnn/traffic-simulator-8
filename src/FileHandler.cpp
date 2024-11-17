#include "FileHandler.h"
#include "tinyxml2.h"
#include <iostream>

// This file uses tinyxml2, so if it does not work for you, it means that you don't have it installed.
using namespace tinyxml2; // This is to avoid writing tinyxml2::XMLElement every time.

bool FileHandler::ReadXML(const std::string& filePath, City& city) {
    XMLDocument doc; // Create an empty corpse for the data file.

    // Load the data file
    if (doc.LoadFile(filePath.c_str()) != XML_SUCCESS) {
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
        const char* id = node->Attribute("id"); 
        const char* position = node->Attribute("position"); // Currently this is a string in form of "x,y", so we need to develop some method within the City class to covert this into 2 coordinates (maybe int or float) before use.

        if (id && position) {
            city.addNode(id, position); // Not working for now cuz City is not yet implemented.
        } else {
            std::cerr << "Something (or everything) is missing." << std::endl;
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
        const char* id = road->Attribute("id");
        const Node* start = road->Attribute("startNode"); // This should points to a node, but it's not working until Node.h and Node.cpp are implemented.
        const Node* end = road->Attribute("endNode");
        // "lanes" is not implemented, assuming all roads have 2 lanes with different directions.

        if (id && start && end) {
            city.addRoad(id, start, end); // Not working for now cuz City is not yet implemented.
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
        const char* id = building->Attribute("id");
        const char* type = building->Attribute("type");
        int capacity;
        const char* position = building->Attribute("position");

        if (id && type && building->QueryIntAttribute("capacity", &capacity) == XML_SUCCESS && position) {
            city.addBuilding(id, type, capacity, position);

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
    const char* id = person->Attribute("id");
    const char* name = person->Attribute("name");
    int age;
    const Node* home = person->Attribute("home");
    const Node* work = person->Attribute("work");

    if (id && name && person->QueryIntAttribute("age", &age) == XML_SUCCESS && home && work) {
        city.addPerson(id, name, age, home, work);

        // Parse schedule trips
        XMLElement* trips = person->FirstChildElement("ScheduleTrips");
        if (trips) {
            XMLElement* trip = trips->FirstChildElement("Trip");
            while (trip) {
                const char* start_time = trip->Attribute("start");
                const char* end_time = trip->Attribute("end");
                const Node* start_node = trip->Attribute("startNode");
                const Node* end_node = trip->Attribute("endNode");

                if (start_time && end_time && start_node && end_node) {
                    city.addTrip(id, start_time, end_time, start_node, end_node);
                } else {
                    std::cerr << "Something (or everything) is missing." << std::endl;
                }

                trip = trip->NextSiblingElement("Trip");
            }
        }
    } else {
        std::cerr << "Something (or everything) is missing." << std::endl;
    }
}