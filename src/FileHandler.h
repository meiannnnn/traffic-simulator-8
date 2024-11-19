#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
#include "tinyxml2.h"
#include "Building.h"
#include "Person.h"
// #include "City.h" //Commented for now because there's no City.h yet

class FileHandler {
    public:
        /**
         * @brief Constructor for the FileHandler class. Reads the city data from an XML file
         * and parse the data into an empty City object. A template for the XML file is already included in "src" folder.
         * 
         * @param filePath Path to the XML file.
         * @param city A reference to the City object to store the data.
         * @return True if parsing is successful, otherwise idk.
         */
        bool ReadXML(const std::string& filePath, City& city); //Maybe this is not usable for now bcs City is not yet defined
    
    private:
        /**
         * @brief Function to parse the nodes data from XML file.
         * 
         * @param nodes A pointer to the <Nodes> as defined in the XML file.
         * @param city A reference to the City object.
         * @return nothing as this function is void. If it returns sth then it's wrongly implemented.
         */
        void parseNodes(tinyxml2::XMLElement* nodes, City& city);

        /**
         * @brief Similar to parseNodes, but for the <Roads>.
         * 
         * @param roads A pointer to the <Roads> in the XML file.
         * @param city A reference to the City object.
         * @return nothing.
         */
        void parseRoads(tinyxml2::XMLElement* roads, City& city);

        /**
         * 
         * @brief Function to parse <Buildings> from the XML file.
         * 
         * @param buildings A pointer to the <Buildings> in the XML file.
         * @param city A reference to the City object.
         * @return nothing.
         */
        void parseBuildings(tinyxml2::XMLElement* buildings, City& city);

        /**
         * @brief Function to parse <Person> from the XML file.
         * 
         * @param person A pointer to the <Persons> in the XML file.
         * @param city A reference to the City object.
         * @return nothing.
         */
        void parsePerson(tinyxml2::XMLElement* person, City& city);
};  

#endif