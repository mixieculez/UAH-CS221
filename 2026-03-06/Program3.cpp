/*
 * Created by Michael Boyer on 2/17/26.
 * LLVM/Clang on macOS 26.3.1
 * CS 221-01 : Spring 2026
 *
 * Updated 3/6/26.
 *
 * This program is a continuation of Program 2 that uses an implementation of a
 * sorted, doubly-linked list. The program reads player data from a file, stores
 * it in the linked list, and then outputs the player data to a file in both
 * forward and reverse order. It also allows players to be deleted from the list
 * by a first and last name.
 */
#include <fstream>
#include <iomanip>
#include <iostream>

#include "Player.h"
#include "PlayerList.h"
using namespace std;

void outputPlayers(PlayerList& players, ostream& o, bool reverse = false);

int main() {
    string ifilePath;       // Variable to hold the input file path.
    string ofilePath;       // Variable to hold the output file path.
    PlayerList players;     // Linked list to hold our players.
    char deleteFlag = 'N';  // Variable to hold user input on player deletion.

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
        return 1;
    }

    // Starting our loops.
    cout << "Reading from file..." << endl;
    while (ifile.peek() != EOF) {
        Player p;            // Temporary Player object to add.
        p.readInput(ifile);  // Read player details from the current line.
        if (ifile) players.add(p);  // Add a node to the linked list.
    }

    // Writing the output data to the file in forward order.
    outputPlayers(players, ofile, false);

    // Notifying user that it has been written and exit.
    cout << "Output data has been written to: " << ofilePath << endl;

    // Begin player deletion loop.
    cout << "Would you like to delete a player from the list? (Y/N): " << endl;
    cin >> deleteFlag;
    deleteFlag = toupper(deleteFlag);

    while (deleteFlag == 'Y') {
        string first, last;

        // User input
        cout << "Enter the first name of the player to delete: ";
        cin >> first;

        cout << "Enter the last name of the player to delete: ";
        cin >> last;

        // Attempt player removal and if we get true, then it worked.
        // Otherwise, print we didn't find the player.
        if (players.remove(first, last)) {
            cout << "   " << first << " " << last << " successfully removed."
                 << endl;
        } else {
            cout << "   " << first << " " << last << " was not found." << endl;
        }

        cout << "Would you like to delete another player from the list? (Y/N): "
             << endl;
        cin >> deleteFlag;
        deleteFlag = toupper(deleteFlag);
    }

    ofile << endl << "After deletions:" << endl;
    outputPlayers(players, ofile);  // Write the list after deletion.

    ofile << endl << "Reversed order: " << endl;
    outputPlayers(players, ofile, true);  // Print the list in reverse order.

    players.clear();  // Clearing our linked list.

    // Closing our fstreams.
    ifile.close();
    ofile.close();

    return 0;
}

void outputPlayers(PlayerList& players, ostream& o, bool reverse) {
    // Printing the header for our output
    o << "Team Report —  " << players.getLen() << " Players Found" << endl;
    o << "Overall batting average is " << setprecision(3)
      << players.getTeamAverage() << endl;
    o << right << setw(20) << "PLAYER NAME" << " : " << right << setw(6)
      << "AVERAGE" << " " << right << setw(4) << "OPS" << endl;
    o << setw(22) << setfill('-') << "+" << setw(14) << setfill('-') << "-"
      << setfill(' ') << endl;

    if (reverse) {  // Using the reverse iterator if the flag is set to true.
        players.resetToReverse();
        while (players.hasPrev()) {
            Player p =
                players.getPrev();  // Getting the Player from the current
                                    // node and move to the previous.
            string pName = p.getLastName() + ", " +
                           p.getFirstName();  // Formatting name: Last, First.

            o << right << setw(20) << pName << " : " << right << setw(6)
              << fixed << setprecision(3) << p.getBattingAverages() << " "
              << right << setw(6) << fixed << setprecision(3) << p.getOPS()
              << endl;
        }

    } else {
        players.resetToForward();
        while (players.hasNext()) {
            Player p = players.getNext();  // Getting the Player from the
                                           // current node and move to the next.
            string pName = p.getLastName() + ", " +
                           p.getFirstName();  // Formatting name: Last, First.

            o << right << setw(20) << pName << " : " << right << setw(6)
              << fixed << setprecision(3) << p.getBattingAverages() << " "
              << right << setw(6) << fixed << setprecision(3) << p.getOPS()
              << endl;
        }
    }
}
