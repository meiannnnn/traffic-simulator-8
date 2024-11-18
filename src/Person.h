#ifndef PERSON_H
#define PERSON_H

#include <string>
#include "Building.h" // TODO: Test when Building class is implemented.
#include "Node.h" // TODO: Not planned yet, but this is really important. This is placed here to immplement Trip

struct Trip {
    Node* start;
    Node* end;
    std::string startTime; // We'll return here later after we implement the time method
    std::string endTime;
};

class Person {
    public:
        Person(int id, Building* home, Buidling* work, std::string name, int age);

        int getId() const;
        Building* getHome() const;
        Building* getWork() const;
        std::string getName() const;
        int getAge() const;

        // void addFavoriteShop(Building* shop); //Uncomment this if we want to expand the Building class to have shop.
        // const std::vector<Building*>& getFavoriteShops() const;

        void addTrip (const Trip& trip);
        const std::vector<Trip>& getScheduledTrips() const;

    private:
        int id;
        Building* home;
        Building* work;
        std::string name;
        int age;
        std::vector<Trip> scheduledTrips;
        // std::vector<Building*> favoriteShops; //This is just here for now.

};

#endif