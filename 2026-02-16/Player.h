//
// Created by Michael Boyer on 1/27/26.
// Clang++ Compiler (LLVM) on macOS 26.2
// CS 221-01 : Spring 2026
//

#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>
using namespace std;

class Player
{
    string firstname;
    string lastname;

    // plateappearances, atbats, singles, doubles, triples, homeruns, walks, hitbypitch
    int stats[8] = {};

public:
    Player();
    Player(const string& firstname, const string& lastname, int stats[8]);

    // Input reader
    void readInput(istream&);

    // Getters
    string getFirstName() const { return firstname; };
    string getLastName() const { return lastname; };
    int getStat(int index) const { return stats[index]; };
    double computeBattingAverages() const;
    double computeOnBasePercentage() const;
};

#endif
