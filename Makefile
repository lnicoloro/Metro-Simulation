#########################################################
#             PROJECT 1: MetroSim Makefile             #
#########################################################

CXX      = clang++
CXXFLAGS = -g3 -Wall -Wextra -Wpedantic -Wshadow
LDFLAGS  = -g3 
	

# This rule builds PassengerQueue.o
PassengerQueue.o: PassengerQueue.cpp PassengerQueue.h Passenger.h 
	$(CXX) $(CXXFLAGS) -c PassengerQueue.cpp

#This rule builds Passenger.o
Passenger.o: Passenger.cpp Passenger.h
	$(CXX) $(CXXFLAGS) -c Passenger.cpp

#This rule builds unit_tests.o
unit_tests.o: unit_tests.cpp PassengerQueue.h Passenger.h MetroSim.h
	$(CXX) $(CXXFLAGS) -c unit_tests.cpp

#This rule builds main.o
main.o: main.cpp MetroSim.h PassengerQueue.h Passenger.h
	$(CXX) $(CXXFLAGS) -c main.cpp

# This rule builds MetroSim.o
MetroSim.o: MetroSim.cpp MetroSim.h PassengerQueue.h Passenger.h
	$(CXX) $(CXXFLAGS) -c MetroSim.cpp

# The below rule will be used to make unit tests.
unit_tests: unit_tests.o PassengerQueue.o Passenger.o MetroSim.o
	$(CXX) $(CXXFLAGS) -o unit_tests unit_tests.o PassengerQueue.o Passenger.o MetroSim.o

# The rule below will be used to make main
MetroSim: main.o PassengerQueue.o Passenger.o MetroSim.o
	$(CXX) $(CXXFLAGS) -o MetroSim main.o PassengerQueue.o Passenger.o MetroSim.o


# remove executables, object code, and temporary files from the current folder 
# -- the executable created by unit_test is called a.out
clean: 
	@rm -r *~ *# *.o a.out core* vgcore*
