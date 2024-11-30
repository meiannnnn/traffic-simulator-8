#include <gtest/gtest.h>
#include "../src/Node.h"

TEST(NodeTest, Constructor) {
    Node node(1, 2.0f, 3.0f);
    EXPECT_EQ(node.getId(), 1);
    EXPECT_FLOAT_EQ(node.getX(), 2.0f);
    EXPECT_FLOAT_EQ(node.getY(), 3.0f);
};