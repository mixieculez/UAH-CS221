/*
 * Created by Michael Boyer on 2/17/26.
 * LLVM/Clang on macOS 26.4
 * CS 221-01 : Spring 2026
 *
 * Updated 4/7/26.
 */

#include "Player.h"

#include <iostream>
using namespace std;

/**
 * Default constructor for Player.
 */
Player::Player() {
    // Populate names with 'unknown' if we receive no names.
    this->firstname = "unknown";
    this->lastname = "unknown";

    // Fill array with 0s if we receive no array parameter.
    for (int i = 0; i < 8; i++) this->stats[i] = 0;
}

/**
 * Constructor for the Player class.
 * @param firstname First name of the player
 * @param lastname Last name of the player
 * @param stats Array of stats for the player; plateappearances, atbats,
 * singles, doubles, triples, homeruns, walks, hitbypitch
 */
Player::Player(const string& firstname, const string& lastname, int stats[8]) {
    // Assigning parameters to member variables.
    this->firstname = firstname;
    this->lastname = lastname;

    // For every element in the member array,
    // assign the value in stats to it.
    for (int i = 0; i < 8; i++) this->stats[i] = stats[i];
}

/**
 * Method to read player details from user.
 * @param in Input stream to read from.
 */
void Player::readInput(istream& in) {
    // Taking the first and last name.
    in >> this->firstname >> this->lastname;

    // Accept 8 integers for our stats.
    for (int i = 0; i < 8; i++) {
        in >> this->stats[i];
    }
}

/**
 * Computes batting average for the player using number of total hits divided by
 * at-bats.
 * @return Batting average of the player.
 */
double Player::getBattingAverages() const {
    double retVal;
    int hits;
    
    // Sum up all total hits (singles, doubles, triples, etc.)
    hits = stats[2] + stats[3] + stats[4] + stats[5];

    // If there are no at-bats, return 0.
    if (stats[1] == 0) {
        retVal = 0.0;
    } else {
        // Return completed math.
        retVal = static_cast<double>(hits) / stats[1];
    }
    
    return retVal;
}

/**
 * Computes on-base percentage of the player using no. of total hits + walks +
 * hit by pitch / by total PAs.
 * @return On-base percentage of the player.
 */
double Player::getOnBasePercentage() const {
    double retVal;
    int hitsAndMore;
    
    // Sum up all total hits + walks + hit by pitch.
    hitsAndMore = stats[2] + stats[3] + stats[4] + stats[5] + stats[6] + stats[7];

    // If there are no PAs, return 0.
    if (stats[0] == 0) {
        retVal = 0.0;
    } else {
        // Return completed math.
        retVal = static_cast<double>(hitsAndMore) / stats[0];
    }
    
    return retVal;
}

/**
 * Computes slugging percentage of the player using no. of total bases /
 * at-bats.
 * @return Slugging percentage of the player.
 */
double Player::getSluggingPercentage() const {
    double slugging;
    
    // If there are no at-bats, return 0.
    if (stats[1] == 0) {
        slugging = 0.0;
    } else {
        // slugging = singles + 2 * doubles + 3 * triples + 4 * homeruns / atbats
        slugging = (stats[2] + 2 * stats[3] + 3 * stats[4] + 4 * stats[5]) /
                          static_cast<double>(stats[1]);
    }
    
    return slugging;
}

/**
 * Computes OPS (on-base plus slugging) of the player using on-base percentage +
 * slugging percentage.
 * @return OPS of the player.
 */
double Player::getOPS() const {
    double ops;
    // Sum of on-base percentage and slugging percentage.
    ops = getOnBasePercentage() + getSluggingPercentage();
    return ops;
}
