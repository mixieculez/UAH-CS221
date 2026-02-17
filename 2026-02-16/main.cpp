//
// Created by Michael Boyer on 1/27/26.
// Clang++ Compiler (LLVM) on macOS 26.2
// CS 221-01 : Spring 2026
//

#include <iostream>
#include <string>
#include "Player.h"
using namespace std;

int main()
{
    // Our sentinel value for the loop.
    char test = 'y';

    // Printing our introduction.
    cout << "Welcome to the Baseball Player Statistics Calculator." << endl;
    cout << "Please enter the player's data in the following format, separated by spaces: " << endl;
    cout << "firstname lastname plateapps atbats singles doubles triples homeruns walks hbp" << endl;

    // Starting our loop.
    while (test == 'y')
    {
        // Creating our player object.
        Player player;

        // Prompting for data.
        cout << "Enter your player data > ";
        player.readInput(cin);

        // Output batting average and OBP.
        cout << "PLAYER: " << player.getFirstName() << " " << player.getLastName() << endl;
        cout << "Batting Average: " << player.computeBattingAverages() << endl;
        cout << "On-Base Percentage: " << player.computeOnBasePercentage() << endl;

        // Prompting if the user wants to continue with a new player.
        cout << "Do you wish to test another player [y/n]? > ";
        cin >> test;
    }
    return 0;
}
