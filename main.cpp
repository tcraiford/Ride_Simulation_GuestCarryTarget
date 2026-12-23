/*
Taylor Raiford
This is the main driver for the Guest Carry Target Simulation project.
It will create the boats and move them through the zones for the simulation.
*/

#include <iostream>
#include <string>
#include <vector>
#include <format>
#include <random>
#include "Zone.h"
#include "Boat.h"
#include "Hour.h"

using namespace std;

const int COVE02 = 2; // index of cove02 in the zones vector
const int LOAD02 = 0; // index of load02 in the zones vector
const int LOAD01 = 1; // index of load01 in the zones vector
const int UNLOAD02 = 10; // index of unload02 in the zones vector
const int UNLOAD01 = 11; // index of unload01 in the zones vector

// determines if the boat should get loaded at load02 or be allowed to move forwards to load01. Works as part of canLeave()
bool shouldLoadAtLoad02(const Boat& boatAhead) { // determines if the boat should get loaded at load02
    if (boatAhead.boatZone == LOAD01 && boatAhead.loadedAtLoad02 == false) { // if the boat ahead is in the load01 zone and was not loaded by load02
        return true; // the boat should load at load02
    }
    else {
        return false; // the boat should not load at load02
    }    
}

// determines if the boat should get unloaded at unload2 or be allowed to move forwards to unload01. Works as part of canLeave()
bool shouldUnloadAtUnload02(const Boat& boatAhead) { 
    if (boatAhead.boatZone == UNLOAD01 && boatAhead.unloadedAtUnload02 == false) { // if the boat ahead is in the unload01 zone and was not unloaded by unload02
        return true; // the boat should unload at unload02
    }
    else {
        return false; // the boat should not unload at unload02
    }    
}

// determines if a boat can leave the zone it is in for the next zone. Includes logic for boats at load/unload zones
bool canLeave(const Boat& boat, const Boat& partner, const Boat& boatAhead) {
    if (boat.zoneTime > 0) {
        return false;
    }
    if (boat.boatZone != LOAD01 && boat.boatZone != LOAD02 && boat.boatZone != UNLOAD01 && boat.boatZone != UNLOAD02) {
        return true;
    }
    if (boat.boatZone == LOAD02 && boat.boatIsLoaded) {
        return true;
    }
    if (boat.boatZone == LOAD02 && !shouldLoadAtLoad02(boatAhead)) {
        return true;
    }
    if (boat.boatZone == LOAD01 && boat.loadedAtLoad02) {
        return true;
    }
    if (boat.boatZone == LOAD01 && boat.boatIsLoaded && partner.boatZone == LOAD02 && partner.boatIsLoaded && partner.zoneTime == 0){
        return true;
    }
    if (boat.boatZone == UNLOAD02 && !boat.boatIsLoaded) {
        return true;
    }
    if (boat.boatZone == UNLOAD02 && !shouldUnloadAtUnload02(boatAhead)){
        return true;
    }

    if (boat.boatZone == UNLOAD01 && boat.unloadedAtUnload02) {
        return true;
    }
    if (boat.boatZone == UNLOAD01 && !boat.boatIsLoaded && partner.boatZone == UNLOAD02 && !partner.boatIsLoaded && partner.zoneTime == 0) {
        return true;
    }
    return false;
}

// counts how many boats are in a zone
int countBoatsInZone(const std::vector<Boat>& boats, int zone) {

	 int usedCapacity = 0; // this will count how many boats are currently in the zone we're checking
    for (int j = 0; j < boats.size(); j++) { // loop through all the boats that exist and if any of the boats are in the zone we're trying to put the boat into, add 1 to the usedCapacity counter
        if (boats[j].boatZone == zone){
            usedCapacity += 1;
        }
    }
    return usedCapacity;
}

void printStats(const std::vector<Hour>& hours) {
    if (hours.empty()) {
        std::cout << "No hours data available." << std::endl;
        return;
    }

    int guests = 0;
    int boatsSent = 0;
    for (int i = 0; i < hours.size(); ++i) {
        guests += hours[i].guestsCarried;
        boatsSent += hours[i].boatsDispatched;
    }

    cout << "Number of hours: " << hours.size() << endl;
    cout << "Total guests carried: " << guests << endl;
    cout << std::format("Average number of guests carried per hour: {:.2f}", static_cast<double>(guests) / hours.size()) << endl;
    cout << std::format("Average number of guests carried per boat: {:.2f}", static_cast<double>(guests) / boatsSent) << endl;
    cout << "Number of boats dispatched: " << boatsSent << endl;
    cout << std::format("Average dispatch interval: {:.2f} seconds", (hours.size() * 3600) / (boatsSent / 2.0)) << endl;
}

// create the random integer
int randomInt(std::mt19937& rng, int low, int high) {
    std::uniform_int_distribution<int> dist(low, high);
    return dist(rng);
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

    /*==============================
                Toggles
    ==============================*/
    const bool askGuestsPerHour = false; // true = ask the user how many guests enter per hour and how many hours in a park day, false = use a fixed vector of guests for a 12 hour day
    const bool showMoves = false; // true = print every boat move

    // guest counter
    int guestsInQueue = 0;
    double guestsInQueueRollover = 0; // this is used to keep track of the decimal portion of the guestsInQueue calculation so that we don't lose any guests over time due to rounding errors
    double guestsPerHour = 0; // holds the user's desired guests per hour
    double guestsPerSecond = 0; // this is used to calculate how many guests enter the queue per second
    int totalGuestsCarried = 0; // amount of guests loaded onto the boats total
    int boatsDispatched = 0; // amount of boats that have been dispatched total
    int hoursOpen = 0; // how many hours the ride is open per day
    int secondsOpen = 0; // number of seconds/ticks the simulation will run for


    std::mt19937 rng(42); // rng with a fixed seed for reproducibility. This will generate the same random numbers each time the program is run, which is useful for testing and debugging.

    // set vector of guests for a 12 hour day if the user doesn't want to enter guests per hour
    const std::vector<double> arrivalsByHour = {
        1000, 2000, 3000, 4000, 4000, 3500, 3000, 2500, 2000, 1500, 1000, 500
    };
    
    if (!askGuestsPerHour) {   
        hoursOpen = arrivalsByHour.size(); // how many hours the attraction has hardcoded to be open for a day. Could be hardcoded to 12 hours but running the math in case vector length changes
        secondsOpen = arrivalsByHour.size() * 3600; // how many seconds the attraction is open
    }
    // Ask the user how many guests enter per hour
    if (askGuestsPerHour) {
        while (guestsPerHour <= 0) { // loop until the user enters a valid number of guests per hour
            cout << "How many guests enter the queue per hour: ";
            cin >> guestsPerHour; // guests entering the queue per hour to be divided out to per second

            if (!cin) { // if the user enters a non-numerical value
                cout << "Please enter a valid number." << endl;
                cin.clear(); // clear the error flag
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ignore the rest of the line
                guestsPerHour = 0; // sends us back to the beginning of the loop
            }
        }
    
        guestsPerSecond = guestsPerHour / 3600.0; // results in guests per second


        // Ask the user how many hours in a day the ride is open. Cannot use just total simulation hours because there is a small ramp up at the beginning of the day where the queue may not support filling every boat to capacity. This will give a more accurate guests carried per hour number.
        while (hoursOpen <= 0) {
            cout << "How many hours is the attraction open per operating day: ";
            cin >> hoursOpen; 

            if (!cin) {
                cout << "Please enter a valid integer." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                hoursOpen = 0;
            }
        }
        secondsOpen = hoursOpen * 3600; // converts the number of hours into seconds
    }
    
    /* =================================
            Create Hours Vector
    ==================================*/
    std::vector<Hour> parkHours; // create a vector of Hour instances to hold the data for each hour of the day
    for (int i = 0; i < hoursOpen; i++) { // loop through the number of hours the attraction is open and create an Hour instance for each hour and add it to the hours vector
        Hour newHour;
        newHour.name = std::format("hour{:02}", i);
        parkHours.push_back(newHour);
    }


    if (showMoves) {
        // Print the boats and their zones
        cout << "STARTING POINT\n++++++++++++++++++\n";
        for (int i = 0; i < boats.size(); i++) {
            cout << boats[i].name << " is in zone: " << zones[boats[i].boatZone].name << endl;
    }
    cout << "+++++++++++++++++\n" << endl;
    }
    

    /*===============================
    loop through the simulation ticks
    ============================== */

    for (int i = 0; i < secondsOpen; i++) { // loop for however many seconds or ticks the attraction is open for one simulated day

        // === if using vector of guests entering queue ===
        if (!askGuestsPerHour) {
            guestsPerSecond = arrivalsByHour[i / 3600] / 3600; // if using the vector of guests, i/3600 gives us the index of what hour we're in and then dividing that value in the vector, which is the total guests per that hour, gives us guests per second for that hour
        }

        // === Calculate guests in queue each second ===
        guestsInQueueRollover += guestsPerSecond; // add the new guests entering the queue to the rollover
        guestsInQueue = guestsInQueue + static_cast<int>(guestsInQueueRollover); // removes the decimal from guestsInQueueRollover and makes it an int then adds it to the guests already in the queue
        guestsInQueueRollover -= static_cast<int>(guestsInQueueRollover); // gives just the remaining decimal to hold over until the next tick


        for (int j = 0; j < boats.size(); j++) { // loop through all of the boats for each tick
            const Boat& boatAhead = boats[(j + boats.size() - 1) % boats.size()]; // creates a constant named boatAhead so we don't have to calculate what the boat ahead is insid the condition logic each time
            const Boat& partner = boats[(j + 1) % boats.size()]; // creats a constant named partner so we don't have to calculate what the partner boat is inside the condition logic each time
            if (boats[j].zoneTime != 0) { // if the boat is in a zone that has a time associated with it, we will decrement the zoneTime by 1 each tick
                boats[j].zoneTime -= 1;


            } else { // if the boat is in a zone and has no time left in that zone, we will move the boat to the next zone in the zones vector
                int nextZone = (boats[j].boatZone + 1) % zones.size(); // this gives us the index of the next zone in the zones vector, wrapping around to the beginning if we reach the end
                int usedCapacity = countBoatsInZone(boats, nextZone); // this counts how many boats are currently in the next zone we're trying to move the boat into
                
                // the boat enters a new zone
                if (zones[nextZone].boatCapacity > usedCapacity && canLeave(boats[j], partner, boatAhead)) {    // if the next zone has space for the boat to move into, we will move the boat into that zone.
                                                                                                                // this also checks if the boat can leave the zone it is currently in, which includes logic for boats at load/unload zones
                    boats[j].boatZone = nextZone; // sets the current boat's boatZone to the next zone
                    boats[j].zoneTime = zones[nextZone].zoneTime; // sets the current boat's zoneTime to the time of the next zone

                    if (nextZone == COVE02) {
                        boatsDispatched += 1; // if the boat is moving into cove02, we will increment the boatsDispatched counter by 1
                        parkHours[i / 3600].boatsDispatched += 1; // if the boat is moving into cove02, we will increment the boatsDispatched counter for that hour by 1
                    }                   
                    
                    // output when a boat enters a new zone
                    if (showMoves) {
                        cout << "tick # " << i << ": " << boats[j].name << " moved from " << zones[(nextZone - 1 + zones.size()) % zones.size()].name << " to " << zones[nextZone].name << endl;
                    }
                }
            }
             // === Set Station Time and Guests Boarding ===
            if ((boats[j].boatZone == LOAD01 || (boats[j].boatZone == LOAD02 && shouldLoadAtLoad02(boatAhead))) && boats[j].zoneTime == 0 && !boats[j].boatIsLoaded) {
                // - Set random load time -
                boats[j].zoneTime = randomInt(rng, 40, 60) + randomInt(rng, 1, 5); // assign a random number between 40 and 60 for guests loading and between 1 and 5 for the time it takes a cast member to dispatch the boat

                // - Set number of guests that board the boat -
                int guestsToBoard = randomInt(rng, 18, 23); // picks a random number of guests set to board the boat
                if (guestsToBoard > guestsInQueue) { // if the random number of guests to board is more than the amount available in the queue, then the max to board will only be the max available in the queue
                    guestsToBoard = guestsInQueue;
                }

                // - Load the guests onto the boat and adjust the queue -
                boats[j].guestsOnBoard = guestsToBoard; // the guests are now on board and the number of guests is now held by the boat instance
                guestsInQueue -= guestsToBoard; // remove the number of guests getting on the ride from the total number of guests available in the queue
                totalGuestsCarried += guestsToBoard; // adds the number of guests getting on the ride to the total amount of guests who rode for the day
                parkHours[i / 3600].guestsCarried += guestsToBoard; // adds the number of guests getting on the ride to the total amount of guests who rode for that hour
                guestsToBoard = 0; // guests are on the boat and no longer waiting to board

                // - set flag states for loading
                boats[j].boatIsLoaded = true; // says the boat is now loaded
                boats[j].unloadedAtUnload02 = false; // reset the unloadedAtUnload02 flag
                if (boats[j].boatZone == LOAD02) {
                    boats[j].loadedAtLoad02 = true; // if the boat is being loaded at load02, we set this flag to true so that it doesn't try to get loaded again when it moves up to load01
                }

            }
            
            // === Set Station Time and Guests Unloading ===
            else if ((boats[j].boatZone == UNLOAD01 || (boats[j].boatZone == UNLOAD02 && shouldUnloadAtUnload02(boatAhead))) && boats[j].zoneTime == 0 && boats[j].boatIsLoaded){
                // - Set random unload time -
                boats[j].zoneTime = randomInt(rng, 30, 45); // assign a random number between 30 and 45 for guests getting out of the boat

                // - remove guests from the boats -
                boats[j].guestsOnBoard = 0; // set guests on board to 0 when they unload from the boat

                // - set flag states for unloading -
                boats[j].boatIsLoaded = false;
                boats[j].loadedAtLoad02 = false;
                if (boats[j].boatZone == UNLOAD02) {
                    boats[j].unloadedAtUnload02 = true;
                }

            }
        }   

        // - Set lineRanOut flag for the hour -
        if (!guestsInQueue > 0) {
            parkHours[i / 3600].lineRanOut = true; // if the line runs out of guests at any tick during the hour, we set the lineRanOut flag to true for the entire hour
        }
    }

    // copy every hour that had sustained demand into its own list
    std::vector<Hour> demandHours;
    for (int i = 0; i < parkHours.size(); i++) {
        if (!parkHours[i].lineRanOut) {
            demandHours.push_back(parkHours[i]);
        }
    }

    /* ===============================
                Print Results
    ============================== */

    cout << "Total boats: " << boats.size() << endl;

    if (askGuestsPerHour) {
        cout << "# of guests entering queue per hour: " << guestsPerHour << endl;
    }
    cout << "Guests left in queue: " << guestsInQueue << endl;

    cout << "\nAll Hours Summary\n++++++++++++++++++\n"; // includes hours where the line ran out of guests
    printStats(parkHours);

    cout << "\nHours with Demand Summary\n++++++++++++++++++\n"; // only includes hours where the line did not run out of guests
    printStats(demandHours);
};
