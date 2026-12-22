/*
Taylor Raiford
This is the main driver for the Guest Carry Target Simulation project.
It will create the boats and move them through the zones for the simulation.
*/

#include <iostream>
#include <string>
#include <vector>
#include <format>
#include "Zone.h"
#include "Boat.h"

using namespace std;

int countBoatsInZone(const std::vector<Boat>& boats, int zone) {

	 int usedCapacity = 0; // this will count how many boats are currently in the zone we're checking
    for (int j = 0; j < boats.size(); j++) { // loop through all the boats that exist and if any of the boats are in the zone we're trying to put the boat into, add 1 to the usedCapacity counter
        if (boats[j].boatZone == zone){
            usedCapacity += 1;
        }
    }
    return usedCapacity;
}

int main(){
    // Create the zones for the simulation
    const std::vector<Zone> zones = {
        {"load02", 1, 0},
        {"load01", 1, 0},
        {"cove02", 1, 0},
        {"cove01", 1, 0},
        {"caverns", 5, 100},
        {"topOfDrop", 1, 0},
        {"bottomOfDrop", 1, 15},
        {"lowerFlume", 28, 260},
        {"unloadHold02", 1, 0},
        {"unloadHold01", 1, 0},
        {"unload02", 1, 0},
        {"unload01", 1, 0},
        {"bottomOfUpRamp", 1, 0},
        {"upRamp", 1, 10},
        {"jog", 3, 30}

    };

    /*
    // Print the zones in order with arrows between them
    for (int i = 0; i < zones.size(); i++) {
        i = i % zones.size(); // wraps around back to the beginning of the vector when it reaches the end
        cout << zones[i].name << "->" << zones[(i + 1) % zones.size()].name << endl;
    }
        */ 

/* ===============================
    BOAT CREATION
=============================== */

    int numBoats = 0; // number of boats in the simulation

    while (numBoats < 2 || numBoats > 47) { // loop until the user enters a valid number of boats
        cout << "How many boats should be in the simulation? (2 - 47): ";
        cin >> numBoats;

        if (!cin) { // if the user enters a non-integer value
            cout << "Please enter a valid integer." << endl;
            cin.clear(); // clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ignore the rest of the line
            numBoats = 0; // sends us back to the beginning of the loop
        }
    }

    // Create the vector of boats for the simulation
    std::vector<Boat> boats;

    // create the boats and add them to the vector
    for (int i = 0; i < numBoats; i++) {
        Boat newBoat; // creates a new boat
        newBoat.name = std::format("boat{:02}", i);    // converts the integer i to a string and adds it to the name of the boat
                                                        // the format function is used to add leading zeros to the boat name so that it is always two digits long
        boats.push_back(newBoat);
    }

    /* ======================
    BOAT ZONE PLACEMENT
    ====================== */

    for (int i = 0; i < boats.size(); i++) {
        if (i == 0) { // if the boat is the first boat, place it in load01
            boats[i].boatZone = 1; // load01 is the second zone in the zones vector, so its index is 1
        }
        else if (i == 1) { // if the boat is the second boat, place it in load02
            boats[i].boatZone = 0; // load02 is the first zone in the zones vector, so its index is 0
        }
        else { //if the boat is not in the load zones, it will go into the zones going backwards through the zones vector
            int counter = 0; // if a zone is full, we will add 1 to the counter so that we can check the next (previous) zone in the zones vector
            while (true){ // loops indefinitely, until we find a zone that has space for the boat to go into
                
                int zoneToCheck = zones.size() - 1 - counter; // this gives us the index of the zone to check for space

                int usedCapacity = countBoatsInZone(boats, zoneToCheck); // this counts how many boats are currently in the zone we're checking
                
                // check if the zone we're checking is full
                if (zones[zoneToCheck].boatCapacity == usedCapacity){
                    counter += 1; // if the zone being checked's capacity is maxed then we add 1 to the counter so when we subtract counter from zones.size(), we go back 1 zone further to check if it has any openings
                }

                else{
                    boats[i].boatZone = zoneToCheck; // sets the current boat's boatZone to the zone we just checked
                    break; // exits the while loop for this boat and moves on to the next one
                }
            }
        }
    }

    // Print the boats and their zones
    for (int i = 0; i < boats.size(); i++) {
        cout << "STARTING POINT\n+++++++++++++++++\n" << boats[i].name << " is in zone: " << zones[boats[i].boatZone].name << endl << "+++++++++++++++++\n" << endl;
    }


    /*===============================
    loop through the simulation ticks
    ============================== */

    for (int i = 0; i < 600; i++) { // loop through 600 seconds of the simulation
        for (int j = 0; j < boats.size(); j++) { // loop through all of the boats for each tick
            if (boats[j].zoneTime != 0) { // if the boat is in a zone that has a time associated with it, we will decrement the zoneTime by 1 each tick
                boats[j].zoneTime -= 1;
            } else { // if the boat is in a zone and has no time left in that zone, we will move the boat to the next zone in the zones vector
                int nextZone = (boats[j].boatZone + 1) % zones.size(); // this gives us the index of the next zone in the zones vector, wrapping around to the beginning if we reach the end
                int usedCapacity = countBoatsInZone(boats, nextZone); // this counts how many boats are currently in the next zone we're trying to move the boat into
                if (zones[nextZone].boatCapacity > usedCapacity) { // if the next zone has space for the boat to move into, we will move the boat into that zone
                    boats[j].boatZone = nextZone; // sets the current boat's boatZone to the next zone
                    boats[j].zoneTime = zones[nextZone].zoneTime; // sets the current boat's zoneTime to the time of the next zone
                    cout << boats[j].name << " moved from " << zones[(nextZone - 1 + zones.size()) % zones.size()].name << " to " << zones[nextZone].name << endl; // prints the boat's movement from the previous zone to the next zone
                }
            }
        }    
    }
};