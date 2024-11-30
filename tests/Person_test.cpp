#include <gtest/gtest.h>
#include "../src/Person.h"
#include "../src/Building.h"
#include "../src/ResidentialBuilding.h"
#include "../src/IndustrialBuilding.h"

TEST(PersonTest, ConstructorAndGetter) {
    ResidentialBuilding home(1, 2, 0, 0);
    IndustrialBuilding work(1, 2, 0, 0);
    Person person(1, &home, &work, "John Doe", 30);
    ASSERT_EQ(person.getId(), 1);
    ASSERT_EQ(person.getHome(), &home);
    ASSERT_EQ(person.getWork(), &work);
    ASSERT_EQ(person.getName(), "John Doe");
    ASSERT_EQ(person.getAge(), 30);
};
