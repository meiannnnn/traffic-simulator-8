#include <gtest/gtest.h>
#include "../src/Road.h"
#include "../src/Node.h"

TEST(RoadTest, ConstructorAndGetter) {
    Node startNode(1, 0.0f, 0.0f);
    Node endNode(2, 1.0f, 1.0f);
    Road road(1, &startNode, &endNode, 2, 50);

    EXPECT_EQ(road.getId(), 1);
    EXPECT_EQ(road.getStartNode(), &startNode);
    EXPECT_EQ(road.getEndNode(), &endNode);
    EXPECT_EQ(road.getLanes(), 2);
    EXPECT_EQ(road.getSpeedLimit(), 50);
};

TEST(RoadTest, CalculateLength) {
    Node startNode(1, 0.0f, 0.0f);
    Node endNode(2, 3.0f, 4.0f);
    Road road(1, &startNode, &endNode, 2, 50);

    EXPECT_FLOAT_EQ(road.getLength(), 5.0f);
};

TEST(RoadTest, RoadWithZeroLength) {
    Node startNode(1, 0.0f, 0.0f);
    Node endNode(2, 0.0f, 0.0f);
    Road road(1, &startNode, &endNode, 2, 50);

    EXPECT_FLOAT_EQ(road.getLength(), 0.0f);
};