#ifndef BUILDING_H
#define BUILDING_H

#include <string>

class Building {
public:
    Building(int id, const std::string& type, int capacity,int x, int y);
    int getId() const;
    const std::string& getType() const;
    int getCapacity() const;
    int getX() const;
    int getY() const;

private:
    int id;
    std::string type;
    int capacity;
    int x;
    int y;
};

#endif
