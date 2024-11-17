#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
// #include "City.h" //Commented for now because there's no City.h yet

class FileHandler {
    public:
        /**
         * @brief Constructor for the FileHandler class. Reads the city data from an XML file
         * and parse the data into an empty City object.
         * 
         * @param filePath Path to the XML file.
         * @param city A reference to the City object to store the data.
         * @return True if parsing is successful, otherwise idk.
         */
        bool ReadXML(const std::string& filePath, City& city);
};

#endif