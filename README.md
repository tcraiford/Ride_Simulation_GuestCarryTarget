# Guest Carry Target Simulation

**Work in progress.**

A C++ simulation of a boat ride where the boats run in a continuous loop. The goal is to run a full park day in a few seconds and see how many guests the ride carries and what slows it down.

## How it works

- The ride is split into 15 zones, in order. Each zone has a max number of boats and a set travel time.
- Time moves in 1 second ticks. On every tick, each boat either counts down its time in the current zone or tries to move to the next one.
- A boat can only move if the next zone has room, so boats back up behind a slow spot like they would on a real ride.
- Boats never pass each other, so their order in the list is their order on the ride.

Zone times and capacities are estimates based on what a guest could see from the ride.

## Working now

- Choose a fleet of 2 to 47 boats
- Boats get placed at their starting spots, backwards from load
- Boats move through the full loop and wait when the next zone is full

## Next

- Load and unload stations, where boats dispatch in pairs
- Guest queue and total guests carried
- Random load and unload times
- Ride delays and multi-day runs
- Maybe a visual version in Unreal Engine

## Build and run

Needs a compiler with C++20 support.
