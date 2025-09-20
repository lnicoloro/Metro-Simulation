/*
 *  MetroSim.cpp
 *  Louis Nicoloro
 *  February 14, 2025
 *
 *  CS 15 Proj 1 Metro Sim
 *
 *  MetroSim class implimentation
 *
 */

#include "MetroSim.h"

/* addStation
 * Purpose: initializes station list to number of stations
 * Parameters: std::vector<string> station_names
 * Returns: nothing
 * Effects: takes a list of strings containing each station name, stores the 
 *          list as the station_names property and initializes the stations
 *          list and train list to the length of number of stations
 */
void MetroSim::addStation(std::vector<std::string> names) {
    this->station_names = names;
    int length = static_cast<int>(station_names.size());
    this->stations = std::vector<PassengerQueue>(length);
    this->train = std::vector<PassengerQueue>(length);
}

/* addToTrain
 * Purpose: dequeue passenger from station and enque same passenger to train
 * Parameters: int station_number
 * Returns: nothing
 * Effects: calls front() to set variable to passenger at front of station
 *          queue for a given station number, then enqueues passenger to the
 *          train at the index that corresponds to the passenger's to 
 *          attribute, then dequeues the passenger from the station list
 */
void MetroSim::addToTrain(int station_number) {
    while (stations[station_number].size() > 0) {
        Passenger p = stations[station_number].front();
        train[p.to].enqueue(p);
        stations[station_number].dequeue();
    }
}

/* addToStation
 * Purpose: enqueue passenger to correct station
 * Parameters: Passenger p
 * Returns: nothing
 * Effects: takes a passenger struct and adds to stations list at index
 *          corresponding to passenger from attribute
 */
void MetroSim::addToStation(Passenger p) {
    stations[p.from].enqueue(p);
}

/* removeFromTrain
 * Purpose: enqueue passenger to correct station
 * Parameters: int station_number, std::ostream &output
 * Returns: nothing
 * Effects: loops through passengerqueue at specified train index, calls
 *          front to get first passenger then sends string to output before
 *          dequeueing passenger
 */
void MetroSim::removeFromTrain(int station_number, std::ostream &output) {
    while (train[station_number].size() > 0) {
        Passenger p = train[station_number].front();

        output << "Passenger " << p.id;
        output << " left train at station ";
        output << station_names[station_number] << std::endl;

        train[station_number].dequeue();
    }
}

/* metroMove
 * Purpose: move train to next station, dequeue and enqueue passengers from
            train
 * Parameters: nothing
 * Returns: nothing
 * Effects: queues passengers from current station then increments current 
 *          station by 1 and loops back to 0 if at end of stations, then calls
 *          removeFromTrain on updated current_station and calls simulation 
 *          print to cout
 */
void MetroSim::metroMove(std::ostream &output) {
    addToTrain(this->current_station);
    this->current_station++;
    if (this->current_station >= static_cast<int>(stations.size())) {
        this->current_station = 0;
    }
    removeFromTrain(this->current_station, output);

    simulationPrint(std::cout);
}

/* simulationPrint
 * Purpose: print out the simulation
 * Parameters: std::ostream output
 * Returns: nothing
 * Effects: iterates through train vector and prints each passenger queue to 
 *          output, then iterates through each station and prints each 
 *          passenger queue to output
 */
void MetroSim::simulationPrint(std::ostream &output) {
    output << "Passengers on the train: {";
    for (int i = 0; i < static_cast<int>(train.size()); i++) {
        train[i].print(output);
    }
    output << "}" << std::endl;

    for (int i = 0; i < static_cast<int>(stations.size()); i++) {
        if (current_station == i) {
            output << "TRAIN: ";
        } else {
            output << "       ";
        }
        output << "[" << i << "] ";
        output << station_names[i];
        output << " {";
        stations[i].print(output);
        output << "}" << std::endl;
    }
}

/* parse_stations
 * Purpose: parse through a txt file containing station namse by line and add
            them to the simulation
 * Parameters: string filename
 * Returns: nothing
 * Effects: creates file stream then iterates through file queueing station
 *          names by line to the station_names vector and calling addStation 
 *          to add each station to the stations vector
 */
bool MetroSim::parseStations(std::string filename) {
    std::string station;
    std::ifstream station_file;
    station_file.open(filename);

    if (station_file.is_open()) {
            while (getline(station_file, station)) {
                    this->station_names.push_back(station);      
            }
            addStation(this->station_names);
            station_file.close();
            simulationPrint(std::cout);
            return true;
    } 
    return false;
}
