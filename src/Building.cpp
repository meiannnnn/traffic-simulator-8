#include "Building.h"

Building::Building(int id, const std::string& type, int capacity, int x, int y)
    : id(id), type(type), capacity(capacity), x(x), y(y) {}

int Building::getId() const {
    return id;
}

const std::string& Building::getType() const {
    return type;
}

int Building::getCapacity() const {
    return capacity;
}

int Building::getX() const {
    return x;
}

int Building::getY() const {
    return y;
}
