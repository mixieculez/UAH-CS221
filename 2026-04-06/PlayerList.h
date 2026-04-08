/*
 * Created by Michael Boyer on 2/17/26.
 * LLVM/Clang on macOS 26.4
 * CS 221-01 : Spring 2026
 *
 * Updated 4/7/26.
 */

#ifndef PLAYERLIST_H
#define PLAYERLIST_H

#include "Player.h"
#include <iostream>

using namespace std;

class PlayerList;

class ListNode {
    Player player;              // Player object we want to store
    ListNode* left;             // Pointer to the left child node
    ListNode* right;            // Pointer to the right child node
    friend PlayerList;
   public:
    ListNode(const Player& p) {
        this->player = p;
        left = NULL;
        right = NULL;
    }
};

class PlayerList {
    ListNode* root;  // Root node for the binary search tree

    // Helper methods for recursion
    void insert(ListNode*& node, const Player& p);
    void free(ListNode* node);
    int count(ListNode* node) const;
    void print(ListNode* node, ostream& o) const;
    void printReverse(ListNode* node, ostream& o) const;
    double getTotalBatting(ListNode* node) const;

   public:
    PlayerList();   // Constructor
    ~PlayerList();  // Destructor

    // Accessors
    int count() const;
    double getTeamAverage() const;
    void print(std::ostream& out) const;
    void printReverse(std::ostream& out) const;

    // Mutators
    void insert(const Player& p); 
    void free();                     
};

#endif
