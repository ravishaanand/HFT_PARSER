# HFT_PARSER

# Features
## Parses Packets which are coming from Exchange and convert them into their suitable format
## Lock Free Ring Buffer is being used for it
## Strategy is written in cython and its hash version is embedded into this application
## For the time being we have written momentum strategy
## Matching engine is implemented using pointer to struct and for every symbol we are storing price levels in an array



# Prerequisites
## C++ Compiler: C++11 or later.
## CMake: Version 3.10 or later.
## Visual Studio 2022: (or another C++ IDE)

# Dependencies
## perf:- Install perf for performance measurement

# Run the project:-
## g++ -c {file_name}.cpp
## g++ -std=c++20 {file_name}.o -o mypgm
## ./mypgm

