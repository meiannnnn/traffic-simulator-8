#include <SFML/Graphics.hpp>
#include <cmath>  // Include cmath for std::sqrt and std::atan2
#include "City.h"
#include "Node.h"
#include "ResidentialBuilding.h"
#include "CommercialBuilding.h"
#include "IndustrialBuilding.h"
#include "Road.h"

// Define constant colors for building types
const sf::Color RESIDENTIAL_COLOR(sf::Color::Red);
const sf::Color COMMERCIAL_COLOR(sf::Color::Blue);
const sf::Color INDUSTRIAL_COLOR(sf::Color::Green);
const sf::Color ROAD_COLOR(sf::Color::Black);

// Define constant size for buildings
const float BUILDING_SIZE = 50.0f;
const float ROAD_WIDTH = 30.0f;

// Function to create a line shape
sf::RectangleShape createLine(sf::Vector2f start, sf::Vector2f end, float thickness, sf::Color color) {
    sf::Vector2f direction = end - start;
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    sf::RectangleShape line(sf::Vector2f(length, thickness));
    line.setPosition(start);
    line.setFillColor(color);
    line.setRotation(std::atan2(direction.y, direction.x) * 180 / 3.14159f);
    return line;
}

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Sample City Map");

    // Create City
    City city("SampleCity");

    // Create Nodes
    Node node1(1, 200, 0);
    Node node2(2, 200, 600);
    Node node3(3, 0, 300);
    Node node4(4, 800, 300);

    // Add Nodes to City
    city.addNode(node1);
    city.addNode(node2);
    city.addNode(node3);
    city.addNode(node4);

    // Create Roads
    Road road1(1, node1, node2, 2, 50);
    Road road2(2, node3, node4, 2, 30);

    // Add Roads to City
    city.addRoad(road1);
    city.addRoad(road2);

    // Create Buildings
    ResidentialBuilding resBuilding(1, 80, 250, 350);
    CommercialBuilding comBuilding(2,  30, 350, 350, "Grocery");
    IndustrialBuilding indBuilding(3, 150, 600, 350);

    // Add Buildings to City
    city.addBuilding(resBuilding);
    city.addBuilding(comBuilding);
    city.addBuilding(indBuilding);

    // Set up graphical representation of buildings
    sf::RectangleShape resBuildingShape(sf::Vector2f(BUILDING_SIZE, BUILDING_SIZE));
    resBuildingShape.setPosition(resBuilding.getX(), resBuilding.getY());
    resBuildingShape.setFillColor(RESIDENTIAL_COLOR);

    sf::RectangleShape comBuildingShape(sf::Vector2f(BUILDING_SIZE, BUILDING_SIZE));
    comBuildingShape.setPosition(comBuilding.getX(), comBuilding.getY());
    comBuildingShape.setFillColor(COMMERCIAL_COLOR);

    sf::RectangleShape indBuildingShape(sf::Vector2f(BUILDING_SIZE, BUILDING_SIZE));
    indBuildingShape.setPosition(indBuilding.getX(), indBuilding.getY());
    indBuildingShape.setFillColor(INDUSTRIAL_COLOR);

    // Create road shapes using start and end nodes from the Road objects
    sf::RectangleShape roadShape1 = createLine(
        sf::Vector2f(road1.getStartNode().getX(), road1.getStartNode().getY()), 
        sf::Vector2f(road1.getEndNode().getX(), road1.getEndNode().getY()), 
        ROAD_WIDTH,
        ROAD_COLOR);
    sf::RectangleShape roadShape2 = createLine(
        sf::Vector2f(road2.getStartNode().getX(), road2.getStartNode().getY()), 
        sf::Vector2f(road2.getEndNode().getX(), road2.getEndNode().getY()), 
        ROAD_WIDTH,
        ROAD_COLOR);

    // Main loop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Clear the window
        window.clear(sf::Color::White);

        // Draw the objects
        window.draw(roadShape1);
        window.draw(roadShape2);
        window.draw(resBuildingShape);
        window.draw(comBuildingShape);
        window.draw(indBuildingShape);

        // Display what has been drawn
        window.display();
    }

    return 0;
}
