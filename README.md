# Traffic Simulator

This project is a traffic simulation application that models the flow of traffic within a city. The simulation includes various types of buildings, roads, and vehicles, and uses SFML for graphical representation.

# Group
- Hyesoo Kwon
- An Mai

# Repository Organization
The project implementation follows a structured organization:
- **src/**: Contains the source code files.
- **include/**: Contains the header files.
- **libs/**: Contains external libraries such as SFML and tinyxml2.
- **tests/**: Contains unit tests for the project.
- **build/**: Directory for build files.
- **README.md**: Project documentation.
- **CMakeLists.txt**: CMake configuration file.


# Project Implementation 
The project is implemented using C++ and SFML for graphical representation. The main components of the project include:

- **City**: Represents the city and contains nodes, roads, and buildings.
- **Node**: Represents a point in the city.
- **Road**: Connects two nodes and has attributes such as speed limit.
- **Building**: Represents a building in the city and can be residential, commercial, or industrial.
- **Car**: Represents a vehicle moving through the city.
- **FileHandler**: Handles reading and parsing the `city_data.xml` file.

# Installation

1. **Clone the repository**:
    ```sh
    git clone https://version.aalto.fi/gitlab/cpp2024/traffic-simulator-8
    cd traffic-simulator-8
    ```

2. **Install dependencies**:
    Ensure you have SFML and tinyxml2 installed. You can install them using your package manager or include them in the [libs](libs) directory.

3. **Build the project**:
    ```sh
    mkdir build
    cd build
    cmake ..
    make
    ```

4. **Run the application**:
    ```sh
    ./traffic-simulator-8
    ```