#ifndef CAR_H
#define CAR_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <queue>
#include <unordered_map>
#include <limits>

#include "Node.h"
#include "Road.h"

class Car {
public:
    Car(float speed, float departingTime, const std::vector<Node>& route);

    void update(float currentTime);
    sf::Vector2f getPosition() const;

private:
    float speed;
    float departingTime;
    std::vector<Node> route;
    size_t currentNodeIndex;
    float distanceTraveled;
    sf::Vector2f position;

    float calculateDistance(const Node& startNode, const Node& endNode) const;
    sf::Vector2f interpolatePosition(const sf::Vector2f& start, const sf::Vector2f& end, float t) const;
};

#endif // CAR_H

