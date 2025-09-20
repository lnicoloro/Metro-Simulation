/*
 *  main.cpp
 *  Louis Nicoloro
 *  February 21, 2025
 *
 *  CS 15 Proj 1 Metro Sim
 *
 *  main implimentation
 *
 */

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

#include <stdexcept>

#include "MetroSim.h"
#include "Passenger.h"

using namespace std;

/* parse_passenger
 * Purpose: create passenger strcut with command input
 * Parameters: istream command, int id_counter
 * Returns: Passenger
 * Effects: parses command input by whitespace to create a vector with the
 *          passenger info then creates a passenger struct with that info
 */
Passenger parse_passenger(istream &command, int &id_counter) {
        string temp;
        vector<string> p_info;
        while (command >> temp) {
                p_info.push_back(temp);
        }
        Passenger p{id_counter, stoi(p_info[1]), stoi(p_info[2])};
        return p;
}

/* parse_commands
 * Purpose: create passenger strcut with command input
 * Parameters: istream input, MetroSim metroSim, ofstream output
 * Returns: nothing
 * Effects: parses commands by line, depending on input will print to cout and
 *          call simulationPrint and/or parse_passengers, addToStation, and/or
 *          metroMove. Contains bool stop, if true after iterating through
 *          commands ends simulation (ends sim if no "m f" command)
 */
void parse_commands(istream &input, MetroSim metroSim, ofstream &output) {
        int id_counter = 1;
        string command;
        bool stop = true;
        string message = "Thanks for playing MetroSim. Have a nice day!";

        while (getline(input, command)) {
                cout << "Command? ";
                if (command == "m f") {
                        cout <<  message << endl;
                        stop = false;
                        return;
                } else {        
                        if (command[0] == 'p') {
                                stringstream c_stream;
                                c_stream << command;
                                Passenger p = parse_passenger(c_stream, 
                                        id_counter);
                                id_counter++;
                                metroSim.addToStation(p);
                                metroSim.simulationPrint(cout);
                        } else if (command == "m m") {
                               metroSim.metroMove(output);
                        }  
                }
        }
        if (stop) {
                cout << "Command? ";
                cout << message << endl;
        }
}


int main(int argc, char *argv[]) {
        if (argc == 3 or argc == 4) {

                if (argc == 4) {
                        string fname = argv[3];
                        ifstream command_file;
                        command_file.open(fname);
                        if (not command_file.is_open()) {
                                cerr << "Error: could not open file " << fname;
                                cerr << endl;
                                return EXIT_FAILURE;
                        }
                }

                MetroSim sim;
                string fname_out = argv[2];
                ofstream output_file;
                output_file.open(fname_out);

                if (output_file.is_open()) {
                        string station_file = argv[1];
                        if (not sim.parseStations(station_file)) {
                                cerr << "Error: could not open file "; 
                                cerr << station_file;
                                cerr << endl;
                                return EXIT_FAILURE; 
                        }
                        
                        if (argc == 3) {
                                parse_commands(cin, sim, output_file);

                        } else if (argc == 4) {
                                string fname = argv[3];
                                ifstream command_file;
                                command_file.open(fname);
                                if (command_file.is_open()) {
                                        parse_commands(command_file, 
                                                sim, output_file);
                                        command_file.close();
                                } else {
                                        cerr << "Error: could not open file "; 
                                        cerr << fname;
                                        cerr << endl;
                                        return EXIT_FAILURE; 
                                }

                        } 
                        output_file.close();

                } else {
                        cerr << "Error: could not open file " << fname_out;
                        cerr << endl;
                        return EXIT_FAILURE;
                }
        } else {
                string str = "Usage : ./MetroSim stationFiles" 
                        "outputFile [commandsFile]";
                throw invalid_argument(str);
        }
        return 0;
}


