/*
Taylor Raiford
This is the header file for the Boat class for the Guest Carry Target Simulation project.
Since Boat only holds variables, there will not be a Boat.cpp file
*/

#pragma once

#include <string>



class Boat {
public:

    std::string name; // Name of the boat
    int boatZone = 0;   // Index of the zone the boat is currently in. Corresponds to the index of the zone in the zones vector in main.cpp
                        // To find the name of the zone, use zones[boat.boatZone].name to get the index of the boatZone from that boat which'll give you the name of the zone from the zones vector in main.cpp
    int zoneTime = 0; // Seconds left in the zone
    int guestsOnBoard = 0; // Number of guests on board
    bool boatIsLoaded = false; // Whether the boat is loaded or not
    bool loadedAtLoad02 = false; // Whether the boat was loaded at Load02 or not
    bool unloadedAtUnload02 = false; // Whether the boat was unloaded at Unload02 or not
};
