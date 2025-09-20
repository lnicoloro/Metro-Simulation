/*
 *  PassengerQueue.cpp
 *  Louis Nicoloro
 *  February 12, 2025
 *
 *  CS 15 Proj 1 Metro Sim
 *
 *  implimentation of PassengerQueue class
 *
 */

#include <iostream>
#include <string>
#include "PassengerQueue.h"

/* size
 * Purpose: return size of PassengerQueue
 * Parameters: nothing
 * Returns: int
 * Effects:  calls vector size() method then converts to an int using static
 *          cast
 */
int PassengerQueue::size() {
    return static_cast<int>(queue.size());
}

/* print
 * Purpose: print out each passenger element in PassengerQueue
 * Parameters: output
 * Returns: nothing
 * Effects:  iterates through the PassengereQueue then calls the Passenger print
 *          method to print out each passeneger element
 */
void PassengerQueue::print(std::ostream &output) {
    for (int i = 0; i < size(); i++) {
        queue[i].print(output);
    }
}

/* enqueue
 * Purpose: add passenger to the end of the queue
 * Parameters: passenger
 * Returns: nothing
 * Effects:  calls the vector push_back() method to add passenger element to
 *           the end of the queue
 */
void PassengerQueue::enqueue(const Passenger &passenger) {
    queue.push_back(passenger);
}

/* dequeue
 * Purpose: removes passenger from the front of the queue
 * Parameters: nothing
 * Returns: nothing
 * Effects:  calls the vector erase() and begin() method to delete the 
 *          passenger element at the front of the queue        
 */
void PassengerQueue::dequeue() {
    queue.erase(queue.begin());
}

/* front
 * Purpose: returns passenger at the front of the queue
 * Parameters: nothing
 * Returns: passenger
 * Effects:  calls the vector front() method return the passenger at the front
 *           of the queue
 */
Passenger PassengerQueue::front() {
    return queue.front();
}