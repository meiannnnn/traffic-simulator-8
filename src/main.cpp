#include <SFML/Graphics.hpp>
#include <cmath>  // Include cmath for std::sqrt and std::atan2
#include <iostream>
#include <vector>
#include <random>
#include <queue>
#include <unordered_map>
#include <limits>
#include <algorithm>

#include "City.h"
#include "Node.h"
#include "ResidentialBuilding.h"
#include "CommercialBuilding.h"
#include "IndustrialBuilding.h"
#include "Road.h"
#include "Car.h"

// Define constant colors for building types
const sf::Color RESIDENTIAL_COLOR(sf::Color::Yellow);
const sf::Color COMMERCIAL_COLOR(sf::Color::Blue);
const sf::Color INDUSTRIAL_COLOR(sf::Color::Green);
const sf::Color ROAD_COLOR(sf::Color::Black);

// Define constant size for buildings
const float BUILDING_SIZE = 40.0f;
const float ROAD_WIDTH = 20.0f;

sf::RectangleShape createLine(const sf::Vector2f& start, const sf::Vector2f& end, float thickness, const sf::Color& color) {
    sf::Vector2f direction = end - start;
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    sf::RectangleShape line(sf::Vector2f(length, thickness));
    line.setPosition(start);
    line.setFillColor(color);
    line.setRotation(std::atan2(direction.y, direction.x) * 180 / 3.14159265);
    return line;
}

// Global variable to store the list of pairs of road number and counter
std::unordered_map<int, int> roadUsageCounter;

// Function to find the shortest route using Dijkstra's algorithm
std::vector<Node> dijkstra(const std::vector<Node>& nodes, const std::vector<Road>& roads, const Node& startNode, const Node& endNode) {
    std::unordered_map<int, float> distances;
    std::unordered_map<int, Node> previous;
    std::unordered_map<int, const Road*> previousRoad;
    auto compare = [&](const Node& a, const Node& b) {
        return distances[a.getId()] > distances[b.getId()];
    };
    std::priority_queue<Node, std::vector<Node>, decltype(compare)> queue(compare);

    for (const auto& node : nodes) {
        distances[node.getId()] = std::numeric_limits<float>::infinity();
        previous[node.getId()] = Node();
    }
    distances[startNode.getId()] = 0;
    queue.push(startNode);

    while (!queue.empty()) {
        Node current = queue.top();
        queue.pop();

        if (current.getId() == endNode.getId()) {
            break;
        }

        for (const auto& road : roads) {
            Node neighbor = (road.getStartNode().getId() == current.getId()) ? road.getEndNode() : (road.getEndNode().getId() == current.getId() ? road.getStartNode() : Node());
            if (neighbor.getId() == 0) continue;

            float newDist = distances[current.getId()] + road.getLength();
            if (newDist < distances[neighbor.getId()]) {
                distances[neighbor.getId()] = newDist;
                previous[neighbor.getId()] = current;
                previousRoad[neighbor.getId()] = &road;
                queue.push(neighbor);
            }
        }
    }

    std::vector<Node> path;
    Node step = endNode;
    if (previous.find(step.getId()) != previous.end() || step.getId() == startNode.getId()) {
        while (previous.find(step.getId()) != previous.end()) {
            path.push_back(step);

            // Increment the road usage counter
            if (previousRoad.find(step.getId()) != previousRoad.end()) {
                int roadId = previousRoad[step.getId()]->getId();
                roadUsageCounter[roadId]++;
            }

            step = previous[step.getId()];
        }
        std::reverse(path.begin(), path.end());
    }
    return path;
}

void showBarChart() {
    sf::RenderWindow chartWindow(sf::VideoMode(800, 600), "Bar Chart");

    float barWidth = 50.0f;
    float spaceBetweenBars = 20.0f;
    float chartHeight = 400.0f;
    float chartBase = 500.0f;

    // Extract road usage data
    std::vector<std::pair<int, int>> data(roadUsageCounter.begin(), roadUsageCounter.end());
    std::sort(data.begin(), data.end(), [](const auto& a, const auto& b) { return a.first < b.first; });

    // Determine the maximum counter value for scaling
    int maxCounter = 0;
    for (const auto& [roadId, count] : roadUsageCounter) {
        if (count > maxCounter) {
            maxCounter = count;
        }
    }

    // Adjust the bars
    std::vector<sf::RectangleShape> bars(data.size());
    for (size_t i = 0; i < data.size(); ++i) {
        float barHeight = (maxCounter > 0) ? (static_cast<float>(data[i].second) / maxCounter) * chartHeight : 0;
        bars[i].setSize(sf::Vector2f(barWidth, -barHeight)); // Negative height to draw upwards
        bars[i].setFillColor(sf::Color::Green);
        bars[i].setPosition(50 + i * (barWidth + spaceBetweenBars), chartBase);
    }

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error: Could not load font file." << std::endl;
        return;
    }

    // Create x-axis and y-axis labels
    sf::Text xAxisLabel("Roads", font, 18);
    xAxisLabel.setFillColor(sf::Color::Black);
    xAxisLabel.setPosition(400, chartBase + 40);

    sf::Text yAxisLabel("Traffic", font, 18);
    yAxisLabel.setFillColor(sf::Color::Black);
    yAxisLabel.setRotation(-90);
    yAxisLabel.setPosition(10, 300);

    // Create x-axis and y-axis graduations
    std::vector<sf::RectangleShape> xTicks;
    std::vector<sf::Text> xTickLabels;
    for (size_t i = 0; i < data.size(); ++i) {
        sf::RectangleShape tick(sf::Vector2f(2, 10));
        tick.setFillColor(sf::Color::Black);
        tick.setPosition(50 + i * (barWidth + spaceBetweenBars) + barWidth / 2, chartBase + 10);
        xTicks.push_back(tick);

        sf::Text label(std::to_string(data[i].first), font, 14);
        label.setFillColor(sf::Color::Black);
        label.setPosition(50 + i * (barWidth + spaceBetweenBars) + barWidth / 2 - 5, chartBase + 20);
        xTickLabels.push_back(label);
    }

    std::vector<sf::RectangleShape> yTicks;
    std::vector<sf::Text> yTickLabels;
    int numYTicks = 5;
    for (int i = 0; i <= numYTicks; ++i) {
        float tickValue = (maxCounter / static_cast<float>(numYTicks)) * i;
        float tickYPos = chartBase - ((tickValue / maxCounter) * chartHeight);

        sf::RectangleShape tick(sf::Vector2f(10, 2));
        tick.setFillColor(sf::Color::Black);
        tick.setPosition(40, tickYPos);
        yTicks.push_back(tick);

        sf::Text label(std::to_string(static_cast<int>(tickValue)), font, 14);
        label.setFillColor(sf::Color::Black);
        label.setPosition(10, tickYPos - 10);
        yTickLabels.push_back(label);
    }

    while (chartWindow.isOpen()) {
        sf::Event event;
        while (chartWindow.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                chartWindow.close();
            }
        }

        chartWindow.clear(sf::Color::White); // Set background color to white
        for (const auto& bar : bars) {
            chartWindow.draw(bar);
        }
        chartWindow.draw(xAxisLabel);
        chartWindow.draw(yAxisLabel);

        for (const auto& tick : xTicks) {
            chartWindow.draw(tick);
        }
        for (const auto& label : xTickLabels) {
            chartWindow.draw(label);
        }
        for (const auto& tick : yTicks) {
            chartWindow.draw(tick);
        }
        for (const auto& label : yTickLabels) {
            chartWindow.draw(label);
        }
        chartWindow.display();
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Car Flow Simulation");

     // Create City
     City city("SampleCity");

#pragma region Nodes
     // Create Nodes
     Node node0(0, 110, 10);
     Node node1(1, 230, 10);
     Node node2(2, 350, 10);
     Node node3(3, 470, 10);
     Node node4(4, 590, 10);
     Node node5(5, 110, 130);
     Node node6(6, 230, 130);
     Node node7(7, 350, 130);
     Node node8(8, 470, 130);
     Node node9(9, 590, 130);//r
     Node node10(10, 110, 250);//w1
     Node node11(11, 230, 250);
     Node node12(12, 350, 250);
     Node node13(13, 470, 250);
     Node node14(14, 590, 250);
     Node node15(15, 110, 370);
     Node node16(16, 230, 370);//c
     Node node17(17, 350, 370);
     Node node18(18, 470, 370);
     Node node19(19, 590, 370);
     Node node20(20, 110, 490);
     Node node21(21, 230, 490);//w2
     Node node22(22, 350, 490);//w3
     Node node23(23, 470, 490);
     Node node24(24, 590, 490);

     // Add Nodes to City
     city.addNode(node0);
     city.addNode(node1);
     city.addNode(node2);
     city.addNode(node3);
     city.addNode(node4);
     city.addNode(node5);
     city.addNode(node6);
     city.addNode(node7);
     city.addNode(node8);
     city.addNode(node9);
     city.addNode(node10);
     city.addNode(node11);
     city.addNode(node12);
     city.addNode(node13);
     city.addNode(node14);
     city.addNode(node15);
     city.addNode(node16);
     city.addNode(node17);
     city.addNode(node18);
     city.addNode(node19);
     city.addNode(node20);
     city.addNode(node21);
     city.addNode(node22);
     city.addNode(node23);
     city.addNode(node24);

#pragma endregion

#pragma region Roads
     // Create Roads
     Road road1(1, node0, node1, 2, 50);
     Road road2(2, node1, node2, 2, 50);
     Road road3(3, node2, node3, 2, 50);
     Road road4(4, node3, node4, 2, 30);

     Road road5(5, node0, node5, 2, 50);
     Road road6(6, node1, node6, 2, 50);
     Road road7(7, node2, node7, 2, 50);
     Road road8(8, node3, node8, 2, 30);
     Road road9(9, node4, node9, 2, 30);

     Road road10(10, node5, node6, 2, 50);
     Road road11(11, node6, node7, 2, 50);
     Road road12(12, node7, node8, 2, 50);
     Road road13(13, node8, node9, 2, 30);

     Road road14(14, node5, node10, 2, 50);
     Road road15(15, node6, node11, 2, 50);
     Road road16(16, node7, node12, 2, 50);
     Road road17(17, node8, node13, 2, 50);
     Road road18(18, node9, node14, 2, 50);

     Road road19(19, node10, node11, 2, 50);
     Road road20(20, node11, node12, 2, 30);
     Road road21(21, node12, node13, 2, 50);
     Road road22(22, node13, node14, 2, 50);

     Road road23(23, node10, node15, 2, 50);
     Road road24(24, node11, node16, 2, 30);
     Road road25(25, node12, node17, 2, 30);
     Road road26(26, node13, node18, 2, 50);
     Road road27(27, node14, node19, 2, 50);

     Road road28(28, node15, node16, 2, 50);
     Road road29(29, node16, node17, 2, 30);
     Road road30(30, node17, node18, 2, 50);
     Road road31(31, node18, node19, 2, 50);

     Road road32(32, node15, node20, 2, 50);
     Road road33(33, node16, node21, 2, 50);
     Road road34(34, node17, node22, 2, 50);
     Road road35(35, node18, node23, 2, 50);
     Road road36(36, node19, node24, 2, 50);

     Road road37(37, node20, node21, 2, 50);
     Road road38(38, node21, node22, 2, 50);
     Road road39(39, node22, node23, 2, 50);
     Road road40(40, node23, node24, 2, 50);

     // Add Roads to City
     city.addRoad(road1);
     city.addRoad(road2);
     city.addRoad(road3);
     city.addRoad(road4);
     city.addRoad(road5);
     city.addRoad(road6);
     city.addRoad(road7);
     city.addRoad(road8);
     city.addRoad(road9);
     city.addRoad(road10);
     city.addRoad(road11);
     city.addRoad(road12);
     city.addRoad(road13);
     city.addRoad(road14);
     city.addRoad(road15);
     city.addRoad(road16);
     city.addRoad(road17);
     city.addRoad(road18);
     city.addRoad(road19);
     city.addRoad(road20);
     city.addRoad(road21);
     city.addRoad(road22);
     city.addRoad(road23);
     city.addRoad(road24);
     city.addRoad(road25);
     city.addRoad(road26);
     city.addRoad(road27);
     city.addRoad(road28);
     city.addRoad(road29);
     city.addRoad(road30);
     city.addRoad(road31);
     city.addRoad(road32);
     city.addRoad(road33);
     city.addRoad(road34);
     city.addRoad(road35);
     city.addRoad(road36);
     city.addRoad(road37);
     city.addRoad(road38);
     city.addRoad(road39);
     city.addRoad(road40);

#pragma endregion

#pragma region Buildings
     // Create Buildings
     ResidentialBuilding resBuilding(1, 400, 530, 90); 
     CommercialBuilding comBuilding(2, 1000, 230, 330, "ShoppingCenter");
     IndustrialBuilding indBuilding1(3, 150, 110, 270);
     IndustrialBuilding indBuilding2(4, 150, 170, 450);
     IndustrialBuilding indBuilding3(5, 150, 290, 450);

     // Add Buildings to City
     city.addBuilding(resBuilding);
     city.addBuilding(comBuilding);
     city.addBuilding(indBuilding1);
     city.addBuilding(indBuilding2);
     city.addBuilding(indBuilding3);
#pragma endregion

     // Set up graphical representation of buildings
     sf::RectangleShape resBuildingShape(sf::Vector2f(BUILDING_SIZE, BUILDING_SIZE));
     resBuildingShape.setPosition(resBuilding.getX(), resBuilding.getY());
     resBuildingShape.setFillColor(RESIDENTIAL_COLOR);

     sf::RectangleShape comBuildingShape(sf::Vector2f(BUILDING_SIZE, BUILDING_SIZE));
     comBuildingShape.setPosition(comBuilding.getX(), comBuilding.getY());
     comBuildingShape.setFillColor(COMMERCIAL_COLOR);

     sf::RectangleShape indBuildingShape1(sf::Vector2f(BUILDING_SIZE, BUILDING_SIZE));
     indBuildingShape1.setPosition(indBuilding1.getX(), indBuilding1.getY());
     indBuildingShape1.setFillColor(INDUSTRIAL_COLOR);

     sf::RectangleShape indBuildingShape2(sf::Vector2f(BUILDING_SIZE, BUILDING_SIZE));
     indBuildingShape2.setPosition(indBuilding2.getX(), indBuilding2.getY());
     indBuildingShape2.setFillColor(INDUSTRIAL_COLOR);

     sf::RectangleShape indBuildingShape3(sf::Vector2f(BUILDING_SIZE, BUILDING_SIZE));
     indBuildingShape3.setPosition(indBuilding3.getX(), indBuilding3.getY());
     indBuildingShape3.setFillColor(INDUSTRIAL_COLOR);

    std::vector<sf::RectangleShape> roadShapes;
    std::vector<sf::Text> roadNumbers;

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        return -1;
    }

     // Create road shapes using start and end nodes from the Road objects
    for (const auto& road : city.getRoads()) {
        sf::RectangleShape roadShape = createLine(
            sf::Vector2f(road.getStartNode().getX(), road.getStartNode().getY()),
            sf::Vector2f(road.getEndNode().getX(), road.getEndNode().getY()),
            ROAD_WIDTH,
            ROAD_COLOR
        );
        roadShapes.emplace_back(roadShape);

        sf::Text roadNumber(std::to_string(road.getId()), font, 10);
        roadNumber.setFillColor(sf::Color::Red);
        roadNumber.setPosition(
            (road.getStartNode().getX()+road.getEndNode().getX())/2,
            (road.getStartNode().getY()+road.getEndNode().getY())/2);
        roadNumbers.emplace_back(roadNumber);
    }

    // Generate cars
    std::vector<Car> cars;
    std::vector<sf::CircleShape> carShapes;
    std::default_random_engine generator;
    std::uniform_real_distribution<float> speedDistribution(30.0f, 60.0f);
    std::uniform_real_distribution<float> timeDistribution(0.0f, 10.0f);

    for (int i = 0; i < 5; ++i) {
        float speed = 0.5;
        float departingTime = 5+i;
        Node startNode = node9; // Example start node residentialBuilding
        Node endNode = node16; // Example end node commercialBuilding

        std::vector<Node> shortestRoute = dijkstra(city.getNodes(), city.getRoads(), startNode, endNode);
        cars.emplace_back(speed, departingTime, shortestRoute);

        sf::CircleShape carShape(5);
        carShape.setFillColor(sf::Color::Red);
        carShapes.push_back(carShape);
    }

    for (int i = 0; i < 5; ++i) {
        float speed = 0.5;
        float departingTime = 5+i;
        Node startNode = node9; // Example start node residentialBuilding
        Node endNode = node21; // Example end node industrialBuilding

        std::vector<Node> shortestRoute = dijkstra(city.getNodes(), city.getRoads(), startNode, endNode);
        cars.emplace_back(speed, departingTime, shortestRoute);

        sf::CircleShape carShape(5);
        carShape.setFillColor(sf::Color::Red);
        carShapes.push_back(carShape);
    }

    for (int i = 0; i < 5; ++i) {
        float speed = 0.5;
        float departingTime = 5+i;
        Node startNode = node9; // Example start node residentialBuilding
        Node endNode = node22; // Example end node industrialBuilding

        std::vector<Node> shortestRoute = dijkstra(city.getNodes(), city.getRoads(), startNode, endNode);
        cars.emplace_back(speed, departingTime, shortestRoute);

        sf::CircleShape carShape(5);
        carShape.setFillColor(sf::Color::Red);
        carShapes.push_back(carShape);
    }

    for (int i = 0; i < 5; ++i) {
        float speed = 0.5;
        float departingTime = 5+i;
        Node startNode = node9; // Example start node residentialBuilding
        Node endNode = node10; // Example end node industrialBuilding

        std::vector<Node> shortestRoute = dijkstra(city.getNodes(), city.getRoads(), startNode, endNode);
        cars.emplace_back(speed, departingTime, shortestRoute);

        sf::CircleShape carShape(5);
        carShape.setFillColor(sf::Color::Red);
        carShapes.push_back(carShape);
    }

    sf::Clock clock;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        float currentTime = clock.getElapsedTime().asSeconds();
        for (size_t i = 0; i < cars.size(); ++i) {
            cars[i].update(currentTime);
            sf::Vector2f carPosition = cars[i].getPosition();
            carShapes[i].setPosition(carPosition.x - carShapes[i].getRadius() - ROAD_WIDTH/2, carPosition.y + carShapes[i].getRadius());
        }

        // Clear the window
        window.clear(sf::Color::White);

        for (const auto& roadShape : roadShapes) {
            window.draw(roadShape);
        }

        for (const auto& roadNumber : roadNumbers) {
            window.draw(roadNumber);
        }

        window.draw(resBuildingShape);
        window.draw(comBuildingShape);
        window.draw(indBuildingShape1);
        window.draw(indBuildingShape2);
        window.draw(indBuildingShape3);

        for (const auto& carShape : carShapes) {
            window.draw(carShape);
        }

         sf::RectangleShape button(sf::Vector2f(200, 50));
        button.setFillColor(sf::Color(128, 128, 128)); // Set button color to grey
        button.setPosition(600, 550);
        sf::Text buttonText("Show bar chart", font, 20);
        buttonText.setFillColor(sf::Color::White);
        buttonText.setPosition(620, 565);
        window.draw(button);
        window.draw(buttonText);
        if (event.type == sf::Event::MouseButtonPressed) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
                if (button.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePosition))) {
                    showBarChart();
                }
            }
        }
            
        window.display();
    }

    return 0;
}