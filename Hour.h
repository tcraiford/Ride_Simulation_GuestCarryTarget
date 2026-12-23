/*
Taylor Raiford
This is the header file for the Hour class for the Guest Carry Target Simulation project.
It sets the properties for the Hour class to determine if the hour had sustained demand or not.
*/

#pragma once

#include <string>

class Zone {
    public:
    std::string name; // Name of the zone
    bool lineRanOut = false; // true if the queue hit 0 at any point in this hour
    int guestsCarried = 0; // amount of guests carried in this hour
};