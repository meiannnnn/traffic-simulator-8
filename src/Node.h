#ifndef NODE_H
#define NODE_H

class Node {
public:
    Node(int id, float x, float y);
    Node(); // Default constructor
    int getId() const;
    float getX() const;
    float getY() const;

private:
    int id;
    float x;
    float y;
};

#endif
