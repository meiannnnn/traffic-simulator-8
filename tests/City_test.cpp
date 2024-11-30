#include <gtest/gtest.h>
#include "../src/City.h"

TEST(CityTest, Constuctor) {
    City city("Night City");
    EXPECT_EQ(city.getName(), "Night City");
};

TEST(CityTest, AddNode) {
    City city("Night City");
    Node node(1, 0.0f, 0.0f);
    city.addNode(node);

    const auto& nodes = city.getNodes();
    ASSERT_EQ(nodes.size(), 1);
    EXPECT_EQ(nodes[0]->getId(), 1);
    EXPECT_FLOAT_EQ(nodes[0]->getX(), 0.0f);
    EXPECT_FLOAT_EQ(nodes[0]->getY(), 0.0f);
};

TEST(CityTest, AddBuilding) {
    City city("Night City");
    Building building(1, "Residential", 100, 50, 75);
    city.addBuilding(building);

    const auto& buildings = city.getBuildings();
    ASSERT_EQ(buildings.size(), 1);
    EXPECT_EQ(buildings[0]->getId(), 1);
    EXPECT_EQ(buildings[0]->getType(), "Residential");
    EXPECT_EQ(buildings[0]->getCapacity(), 100);
    EXPECT_EQ(buildings[0]->getX(), 50);
    EXPECT_EQ(buildings[0]->getY(), 75);
};

TEST(CityTest, AddRoad) {
    City city("Night City");
    Node startNode(1, 0.0f, 0.0f);
    Node endNode(2, 100.0f, 100.0f);
    Road road(1, &startNode, &endNode, 2, 50);
    city.addRoad(road);

    const auto& roads = city.getRoads();
    ASSERT_EQ(roads.size(), 1);
    EXPECT_EQ(roads[0].getId(), 1);
    EXPECT_EQ(roads[0].getStartNode(), &startNode);
    EXPECT_EQ(roads[0].getEndNode(), &endNode);
    EXPECT_EQ(roads[0].getLanes(), 2);
    EXPECT_EQ(roads[0].getSpeedLimit(), 50);
};