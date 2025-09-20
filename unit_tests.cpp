/*
 *  unit_tests.cpp
 *  Louis Nicoloro
 *  February 12, 2025
 *
 *  CS 15 Proj 1 Metro Sim
 *
 *  unit tests for Passenger struct and PassengerQueue Class
 *
 */

#include "Passenger.h"
#include "PassengerQueue.h"
#include "MetroSim.h"

#include <cassert>
#include <iostream>
#include <vector>
#include <sstream>



// tests the passenger.print() method by printing to string stream 
void passenger_print_test() {
    std::stringstream ss;
    
    Passenger person(1, 0, 4);
    person.print(ss);

    assert(ss.str() == "[1, 0->4]");
}

// tests the passengerqueue.enqueue() method by printing to string stream 
void passengerQueue_enqueue_test() {
    std::stringstream ss;

    Passenger person0(1, 0, 4);
    Passenger person1(2, 0, 4);
    Passenger person2(3, 0, 4);
    PassengerQueue queue;
    queue.enqueue(person0);
    queue.enqueue(person1);
    queue.enqueue(person2);
    queue.print(ss);

    assert(ss.str() == "[1, 0->4][2, 0->4][3, 0->4]");
}

// tests the passengerqueue.dequeue() method by printing to string stream 
void passengerQueue_dequeue_test() {
    std::stringstream ss;
    
    Passenger person0(1, 0, 4);
    Passenger person1(2, 0, 4);
    Passenger person2(3, 0, 4);
    PassengerQueue queue;
    queue.enqueue(person0);
    queue.enqueue(person1);
    queue.enqueue(person2);
    queue.dequeue();
    queue.print(ss);

    assert(ss.str() == "[2, 0->4][3, 0->4]");
}

// tests the passengerqueue.front() method by printing to string stream 
void passengnerQueue_front_test() {
    std::stringstream ss;
    
    Passenger person0(1, 0, 4);
    Passenger person1(2, 0, 4);
    Passenger person2(3, 0, 4);
    PassengerQueue queue;
    queue.enqueue(person0);
    queue.enqueue(person1);
    queue.enqueue(person2);
    queue.front().print(ss);

    assert(ss.str() == "[1, 0->4]");
}

// tests printing an empty passsengerQueue
void passengerQueue_empty_print_test() {
    std::stringstream ss;
    PassengerQueue queue;
    assert(ss.str() == "");
}


// class that uses the Freind Class TestMetroSim to make testing the private
// methods in MetroSim testable
class TestMetroSim {
    public:
        MetroSim sim;

        // creates simulation by adding stations and initializing train vector
        void create() {
            sim.addStation({"zero", "one", "two", "three"});
        }

        // tests that stations were added to station_names vector correcly
        void test_stations() {
            assert(sim.station_names[0] == "zero");
            assert(sim.station_names[1] == "one");
            assert(sim.station_names[2] == "two");
            assert(sim.station_names[3] == "three");
        }

        // tests adding passengers to stations
        void test_add_passenger_to_station() {
            Passenger person0(1, 0, 1);
            Passenger person1(2, 0, 2);
            Passenger person2(3, 2, 0);

            sim.addToStation(person0);
            sim.addToStation(person1);
            sim.addToStation(person2);

            std::stringstream ss;
            sim.simulationPrint(ss);
            
            std::string expected_output = 
            "Passengers on the train: {}\n"
            "TRAIN: [0] zero {[1, 0->1][2, 0->2]}\n"
            "       [1] one {}\n"
            "       [2] two {[3, 2->0]}\n"
            "       [3] three {}\n";

            assert(ss.str() == expected_output);
        }

        // tests that passenger queue is added to train in correct order
        void test_addToTrain() {
            sim.addToTrain(0);
            std::stringstream ss;
            sim.simulationPrint(ss);
            std::string expected_output = 
            "Passengers on the train: {[1, 0->1][2, 0->2]}\n"
            "TRAIN: [0] zero {}\n"
            "       [1] one {}\n"
            "       [2] two {[3, 2->0]}\n"
            "       [3] three {}\n";
            assert(ss.str() == expected_output);
        }

        // tests that passengers are removed from train at correct station
        void test_removeFromTrain() {
            std::stringstream ss1;
            sim.removeFromTrain(1, ss1);

            std::stringstream ss2;
            sim.simulationPrint(ss2);

            std::string expected_output = 
            "Passengers on the train: {[2, 0->2]}\n"
            "TRAIN: [0] zero {}\n"
            "       [1] one {}\n"
            "       [2] two {[3, 2->0]}\n"
            "       [3] three {}\n";

            assert(ss1.str() == "Passenger 1 left train at station one\n");
            assert(ss2.str() == expected_output);
        }
};




int main() {
    // passenger struct test
    passenger_print_test();

    // PassengerQueue tests
    passengerQueue_enqueue_test();
    passengerQueue_dequeue_test();
    passengnerQueue_front_test();
    passengerQueue_empty_print_test();

    // MetroSim tests
    TestMetroSim testSim;
    testSim.create();
    testSim.test_stations();
    testSim.test_add_passenger_to_station();
    testSim.test_addToTrain();
    testSim.test_removeFromTrain();
    
    return 0;
}