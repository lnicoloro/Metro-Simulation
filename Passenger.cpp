/*
 *  Passenger.cpp
 *  Louis Nicoloro
 *  February 12, 2025
 *
 *  CS 15 Proj 1 Metro Sim
 *
 *  implimentation of Passenger structure
 *
 */

#include <iostream>
#include <string>
#include "Passenger.h"


/* print
 * Purpose: print out passenger element
 * Parameters: output
 * Returns: nothing
 * Effects:  creates a stringstream and adds the passenger
 *           information before converting to string and 
 *           printing
 */
void Passenger::print(std::ostream &output)
{
        output << "[" << id << ", ";
        output << from << "->" << to << "]";
}
