#include "Person.h"

Person::Person(int id, Building* home, Building* work, std::string name, int age) : id(id), home(home), work(work), name(name), age(age) {}

int Person::getId() const {
    return id;
}

Building* Person::getHome() const {
    return home;
}

Building* Person::getWork() const {
    return work;
}

std::string Person::getName() const {
    return name;
}

int Person::getAge() const {
    return age;
}

void Person::addTrip(const Trip& trip) {
    scheduledTrips.push_back(trip);
}

const std::vector<Trip>& Person::getScheduledTrips() const {
    return scheduledTrips;
}

