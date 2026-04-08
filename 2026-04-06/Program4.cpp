/*
 * Created by Michael Boyer on 2/17/26.
 * LLVM/Clang on macOS 26.4
 * CS 221-01 : Spring 2026
 *
 * Updated 4/7/26.
 *
 * This program is a continuation of Program 3 that uses an implementation of a
 * binary search tree. The program reads player data from a file, stores
 * it in the tree, and then outputs the player data to a file in forward order,
 * and to the screen in reverse order.
 */
#include <fstream>
#include <iomanip>
#include <iostream>

#include "Player.h"
#include "PlayerList.h"

using namespace std;

void outputPlayers(const PlayerList& players, ostream& o);

int main() {
    string ifilePath;       // Variable to hold the input file path.
    string ofilePath;       // Variable to hold the output file path.
    PlayerList players;     // Binary search tree to hold our players.
    int exitCode;           // Variable to hold return code.
    Player p;               // Temporary Player object to add.

    exitCode = 0;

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
    cin >> ifilePath;

    cout << "Enter the path to the output file: ";
    cin >> ofilePath;

    // Opening our file streams.
    ifstream ifile(ifilePath);
    ofstream ofile(ofilePath);

    // Checking for invalid fpaths.
    if (!ifile || !ofile) {
        cout << "Invalid filepath(s) given." << endl;
        exitCode = 1;
    } else {
        // Starting our loops.
        cout << "Reading from file..." << endl;
        while (ifile.peek() != EOF) {
            p.readInput(ifile);         // Read player details from the current line.
            if (ifile) players.insert(p);  // Add a node to the tree.
        }

        // Writing the output data to the file in forward order.
        outputPlayers(players, ofile);

        // Notifying user that it has been written and exit.
        cout << "Output data has been written to: " << ofilePath << endl;

        cout << endl << "Reversed order: " << endl;
        players.printReverse(cout);  // Write the tree to screen in reverse order.

        players.free();  // Clearing our tree.

        // Closing our fstreams.
        ifile.close();
        ofile.close();
    }

    return exitCode;
}

void outputPlayers(const PlayerList& players, ostream& o) {
    // Printing the header for our output
    o << "Team Report —  " << players.count() << " Players Found" << endl;
    o << "Overall batting average is " << setprecision(3)
      << players.getTeamAverage() << endl;
    o << right << setw(20) << "PLAYER NAME" << " : " << right << setw(6)
      << "AVERAGE" << " " << right << setw(4) << "OPS" << endl;
    o << setw(22) << setfill('-') << "+" << setw(14) << setfill('-') << "-"
      << setfill(' ') << endl;

    players.print(o);
}
