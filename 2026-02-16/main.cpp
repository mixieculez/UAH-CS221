//
// Created by Michael Boyer on 1/27/26.
// Clang++ Compiler (LLVM) on macOS 26.2
// CS 221-01 : Spring 2026
//
// UPDATED 2/17/26
//

#include <iostream>
#include "Player.h"
using namespace std;

int main()
{
    // Our sentinel value for the loop.
    char test = 'y';

    // Printing our introduction.
    cout << "Welcome to the Baseball Player Statistics Calculator." << endl;
    cout << "First, provide the input data file using the following format: " << endl;
    cout << "   firstname lastname plateapps atbats singles doubles triples homeruns walks hbp" << endl;
    cout << "Then provide the output data file to write the results to." << endl;

    // Starting our loop.
    while (test == 'y')
    {
        // Creating our player object.
        Player player;

        // Prompting for data.
        cout << "Enter the path to the input file: ";
        player.readInput(cin);

        // Output batting average and OBP.
        cout << "PLAYER: " << player.getFirstName() << " " << player.getLastName() << endl;
        cout << "Batting Average: " << player.getBattingAverages() << endl;
        cout << "On-Base Percentage: " << player.getOnBasePercentage() << endl;

        // Prompting if the user wants to continue with a new player.
        cout << "Do you wish to test another player [y/n]? > ";
        cin >> test;
    }
    return 0;
}
