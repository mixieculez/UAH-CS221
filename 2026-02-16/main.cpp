//
// Created by Michael Boyer on 1/27/26.
// Clang++ Compiler (LLVM) on macOS 26.2
// CS 221-01 : Spring 2026
//
// UPDATED 2/17/26
//

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

#include "Player.h"
#include "PlayerList.h"
using namespace std;

int main() {
    char test = 'y';              // Our sentinel value for the loop.
    string inputFile;             // Variable to hold the input file path.
    string outputFile;            // Variable to hold the output file path.
    PlayerList players;           // Linked list to hold our players.
    double teamBattingSum = 0.0;  // Variable to hold the team batting average.

    // Printing our introduction.
    cout << "Welcome to the Baseball Player Statistics Calculator." << endl;
    cout << "First, provide the input data file using the following format: "
         << endl;
    cout << "   firstname lastname plateapps atbats singles doubles triples "
            "homeruns walks hbp"
         << endl;
    cout << "Then provide the output data file to write the results to."
         << endl;

    // Prompting for data.
    cout << "Enter the path to the input file: ";
    cin >> inputFile;

    cout << "Enter the path to the output file: ";
    cin >> outputFile;

    // Opening our file streams.
    ifstream input(inputFile);
    ofstream output(outputFile);

    // Checking for invalid fpaths.
    if (!input || !output) {
        cout << "Invalid filepath(s) given." << endl;
        return 1;
    }

    // Starting our loops.
    cout << "Reading from file..." << endl;
    while (input.peek() != EOF) {
        Player p;            // Temporary Player object to add.
        p.readInput(input);  // Read player details from the current line.
        if (input) players.add(p);  // Add a node to the linked list.
    }

    // Getting the iterator pointing to head.
    players.resetIterator();

    // Beginning header for output file.
    output << "Team Report — " << players.getLen() << " Players Found" << endl;
    output << setw(22) << setfill('-') << "+" << setw(14) << setfill('-') << "-"
           << endl;
    output << setfill(' ');

    // Beginning iteration through the list and outputting to file.
    while (players.hasNext()) {
        Player p = players.getNext();  // Getting the Player from the current
                                       // node and move to the next.
        string pName = p.getLastName() + ", " +
                       p.getFirstName();  // Formatting name: Last, First.

        output << right << setw(20) << pName << " : " << right << setw(6)
               << fixed << setprecision(3) << p.getBattingAverages() << " "
               << right << setw(6) << fixed << setprecision(3) << p.getOPS()
               << endl;

        teamBattingSum +=
            p.getBattingAverages();  // Adding the player's batting average to
                                     // the team total.
    }

    // Adding the team batting average at the end of the file.
    output << "Team's batting average is "
           << (teamBattingSum / static_cast<double>(players.getLen()));
    players.clear();  // Clearing our linked list.

    // Closing our fstreams.
    input.close();
    output.close();

    // Notifying user that it has been written and exit.
    cout << "Output data has been written to: " << outputFile << endl;

    return 0;
}
