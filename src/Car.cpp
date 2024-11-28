#include "Car.h"
#include "Node.h"
#include "Road.h"
#include <cmath>
#include <queue>
#include <unordered_map>
#include <limits>
#include <SFML/Graphics.hpp>
#include <vector>

Car::Car(float speed, float departingTime, const std::vector<Node>& route)
    : speed(speed), departingTime(departingTime), route(route), currentNodeIndex(0), distanceTraveled(0.0f) {
    if (!route.empty()) {
        position = sf::Vector2f(route.front().getX(), route.front().getY());
    }
}

void Car::update(float currentTime) {
    if (currentTime < departingTime || route.empty() || currentNodeIndex >= route.size() - 1) {
        return;
    }

    float timeOnRoad = currentTime - departingTime;
    float distanceToTravel = speed * timeOnRoad;

    while (distanceToTravel > calculateDistance(route[currentNodeIndex], route[currentNodeIndex + 1]) - distanceTraveled &&
           currentNodeIndex < route.size() - 1) {
        distanceToTravel -= (calculateDistance(route[currentNodeIndex], route[currentNodeIndex + 1]) - distanceTraveled);
        currentNodeIndex++;
        distanceTraveled = 0.0f;
    }

    if (currentNodeIndex < route.size() - 1) {
        distanceTraveled += distanceToTravel;
        position = interpolatePosition(
            sf::Vector2f(route[currentNodeIndex].getX(), route[currentNodeIndex].getY()),
            sf::Vector2f(route[currentNodeIndex + 1].getX(), route[currentNodeIndex + 1].getY()),
            distanceTraveled / calculateDistance(route[currentNodeIndex], route[currentNodeIndex + 1])
        );
    }
}

sf::Vector2f Car::getPosition() const {
    return position;
}

float Car::calculateDistance(const Node& startNode, const Node& endNode) const {
    float dx = endNode.getX() - startNode.getX();
    float dy = endNode.getY() - startNode.getY();
    return std::sqrt(dx * dx + dy * dy);
}

sf::Vector2f Car::interpolatePosition(const sf::Vector2f& start, const sf::Vector2f& end, float t) const {
    return start + t * (end - start);
}

