#ifndef NODE_H
#define NODE_H

class Node {
public:
    Node(int id, int x, int y);
    int getId() const;
    int getX() const;
    int getY() const;

private:
    int id;
    int x;
    int y;
};

#endif
