/*
 *  PassengerQueue.h
 *  Louis Nicoloro
 *  February 12, 2025
 *
 *  CS 15 Proj 1 Metro Sim
 *
 *  PassengerQueue class header file
 *
 */

#ifndef __PASSENGERQUEUE_H__
#define __PASSENGERQUEUE_H__

#include <iostream>
#include <vector>
#include "Passenger.h"

class PassengerQueue {
    
    public:
        Passenger front();
        void dequeue();
        void enqueue(const Passenger &passenger);
        int size();
        void print(std::ostream &output);

    private:
        std::vector<Passenger> queue;
};

#endif