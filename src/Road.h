#ifndef ROAD_H
#define ROAD_H

#include <string>
#include "Node.h"

class Road {
public:
    Road(int id, Node* startNode, Node* endNode, int lanes, int speedLimit);
    int getId() const;
    Node* getStartNode() const;
    Node* getEndNode() const;
    int getLanes() const;
    int getSpeedLimit() const;
    float getLength() const;

private:
    int id;
    Node* startNode;
    Node* endNode;
    int lanes;
    int speedLimit;
};

#endif
