/*
Taylor Raiford
This is the header file for the Zone class for the Guest Carry Target Simulation project.
It sets the properties for a zone which will then be instanced in main to form a vector of every zone in the ride.
*/

#pragma once

#include <string>

class Zone {
    public:
    std::string name; // Name of the zone
    int boatCapacity; // How many boats can be in the zone at once
    int zoneTime; // How long it takes a boat to pass through the zone in seconds
};