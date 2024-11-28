#include "Node.h"

Node::Node(int id, float x, float y) : id(id), x(x), y(y) {}
Node::Node() : id(-1), x(0.0f), y(0.0f) {}

int Node::getId() const {
    return id;
}

float Node::getX() const {
    return x;
}

float Node::getY() const {
    return y;
}
