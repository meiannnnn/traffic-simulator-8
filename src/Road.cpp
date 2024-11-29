#include "Road.h"
#include "Node.h"
#include <cmath> 

Road::Road(int id, Node* startNode, Node* endNode, int lanes, int speedLimit)
    : id(id), startNode(startNode), endNode(endNode), lanes(lanes), speedLimit(speedLimit) {}

int Road::getId() const {
    return id;
}

Node* Road::getStartNode() const {
    return startNode;
}

Node* Road::getEndNode() const {
    return endNode;
}

int Road::getLanes() const {
    return lanes;
}

int Road::getSpeedLimit() const {
    return speedLimit;
}

float Road::getLength() const {
    // Calculate the Euclidean distance between the start and end nodes.
    float dx = endNode->getX() - startNode->getX();
    float dy = endNode->getY() - startNode->getY();
    return std::sqrt(dx * dx + dy * dy);
}
