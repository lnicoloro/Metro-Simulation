/*
 *  MetroSim.h
 *  Louis Nicoloro
 *  February 14, 2025
 *
 *  CS 15 Proj 1 Metro Sim
 *
 *  MetroSim class header file
 *
 */

#ifndef _METROSIM_H_
#define _METROSIM_H_

#include "Passenger.h"
#include "PassengerQueue.h"

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>



class MetroSim
{
public:
    friend class TestMetroSim;
    
    int current_station = 0;
    
    void addToStation(Passenger p);
    void simulationPrint(std::ostream &output);
    void metroMove(std::ostream &output);
    void newPassenger(Passenger p);
    bool parseStations(std::string filename);

private:
    std::vector<PassengerQueue> train;
    std::vector<PassengerQueue> stations;
    std::vector<std::string> station_names;
    void removeFromTrain(int station_number, std::ostream &output);
    void addStation(std::vector<std::string> station_names);
    void addToTrain(int station_number);

};

#endif
