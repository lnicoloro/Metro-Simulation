/*
 *  TestMetroSim.h
 *  Louis Nicoloro
 *  February 28, 2025
 *
 *  CS 15 Proj 1 Metro Sim
 *
 *  TestMetroSim class header file
 *  used to test all memebers of the MetroSim class by making them public
 */

 #ifndef _TESTMETROSIM_H_
 #define _TESTMETROSIM_H_
 
 #include "Passenger.h"
 #include "PassengerQueue.h"
 
 #include <iostream>
 #include <fstream>
 #include <string>
 #include <sstream>
 
 
 
 class TestMetroSim
 {
 public:
     int current_station = 0;
     
     void addToStation(Passenger p);
     void simulationPrint(std::ostream &output);
     void metroMove(std::ostream &output);
     void newPassenger(Passenger p);
     bool parseStations(std::string filename);
 

     std::vector<PassengerQueue> train;
     std::vector<PassengerQueue> stations;
     std::vector<std::string> station_names;
     void removeFromTrain(int station_number, std::ostream &output);
     void addStation(std::vector<std::string> station_names);
     void addToTrain(int station_number);
 
 };
 
 #endif
 