#include <gtest/gtest.h>
#include "../src/Building.h"

TEST(BuildingTest, ConstructorAndGetter) {
    Building building(1, "Residential", 100, 0, 0);

    EXPECT_EQ(building.getId(), 1);
    EXPECT_EQ(building.getType(), "Residential");
    EXPECT_EQ(building.getCapacity(), 100);
    EXPECT_EQ(building.getX(), 0);
    EXPECT_EQ(building.getY(), 0);
};

TEST(BuildingTest, BuildingWithNegativeCapacity) {
    Building building(1, "Residential", -1, 0, 0);

    EXPECT_EQ(building.getId(), 1);
    EXPECT_EQ(building.getType(), "Residential");
    EXPECT_EQ(building.getCapacity(), -1);
    EXPECT_EQ(building.getX(), 0);
    EXPECT_EQ(building.getY(), 0);
};

TEST(BuildingTest, BuildingWithZeroCapacity) {
    Building building(1, "Residential", 0, 0, 0);

    EXPECT_EQ(building.getId(), 1);
    EXPECT_EQ(building.getType(), "Residential");
    EXPECT_EQ(building.getCapacity(), 0);
    EXPECT_EQ(building.getX(), 0);
    EXPECT_EQ(building.getY(), 0);
};