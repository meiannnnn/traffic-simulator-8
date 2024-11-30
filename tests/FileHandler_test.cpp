#include <gtest/gtest.h>
#include "../src/FileHandler.h"
#include "../src/City.h"
#include "tinyxml2.h"
#include <fstream>
#include <sstream>

TEST(FileHandlerTest, ParseXMLFile) {
    const char* xmlContent = R"(
    <?xml version="1.0" encoding="UTF-8"?>
    <City name="TestCity">
        <Nodes>
            <Node id="1" x="100" y="200" />
            <Node id="2" x="150" y="250" />
            <Node id="3" x="200" y="300" />
        </Nodes>
        <Roads>
            <Road id="1" startNode="1" endNode="2" lanes="2" speedLimit="50" />
            <Road id="2" startNode="2" endNode="3" lanes="2" speedLimit="60" />
        </Roads>
        <Buildings>
            <Building id="1" type="Residential" capacity="100" x="110" y="210" />
            <Building id="2" type="Commercial" capacity="200" x="160" y="260" />
            <Building id="3" type="Industrial" capacity="300" x="210" y="310" />
        </Buildings>
    </City>
    )"; //Define a test XML, as the example_xml_file.xml has some error that cannot be used.

    std::string tempFilePath = "temp.xml";
    std::ofstream tempFile(tempFilePath);
    ASSERT_TRUE(tempFile.is_open());
    tempFile << xmlContent;
    tempFile.close();

    //Create FileHandler and City
    FileHandler fileHandler;
    City city("TestCity");

    //Load data from the temp file and assert that it was successful
    bool result = fileHandler.ReadXML(tempFilePath, city);
    std::remove(tempFilePath.c_str());
    ASSERT_TRUE(result);

    //Check the city name
    EXPECT_EQ(city.getName(), "TestCity");

    //Verify nodes
    const auto& nodes = city.getNodes();
    ASSERT_EQ(nodes.size(), 3);
    EXPECT_EQ(nodes[0]->getId(), 1);
    EXPECT_EQ(nodes[0]->getX(), 100);
    EXPECT_EQ(nodes[0]->getY(), 200);

    EXPECT_EQ(nodes[1]->getId(), 2);
    EXPECT_EQ(nodes[1]->getX(), 150);
    EXPECT_EQ(nodes[1]->getY(), 250);

    EXPECT_EQ(nodes[2]->getId(), 3);
    EXPECT_EQ(nodes[2]->getX(), 200);
    EXPECT_EQ(nodes[2]->getY(), 300);

    //Verify buildings
    const auto& buildings = city.getBuildings();
    ASSERT_EQ(buildings.size(), 3);

    EXPECT_EQ(buildings[0]->getId(), 1);
    EXPECT_EQ(buildings[0]->getType(), "Residential");
    EXPECT_EQ(buildings[0]->getCapacity(), 100);
    EXPECT_EQ(buildings[0]->getX(), 110);
    EXPECT_EQ(buildings[0]->getY(), 210);

    EXPECT_EQ(buildings[1]->getId(), 2);
    EXPECT_EQ(buildings[1]->getType(), "Commercial");
    EXPECT_EQ(buildings[1]->getCapacity(), 200);
    EXPECT_EQ(buildings[1]->getX(), 160);
    EXPECT_EQ(buildings[1]->getY(), 260);

    EXPECT_EQ(buildings[2]->getId(), 3);
    EXPECT_EQ(buildings[2]->getType(), "Industrial");
    EXPECT_EQ(buildings[2]->getCapacity(), 300);
    EXPECT_EQ(buildings[2]->getX(), 210);
    EXPECT_EQ(buildings[2]->getY(), 310);
};