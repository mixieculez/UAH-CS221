//
// Created by Michael Boyer on 2/17/26.
// Clang++ Compiler (LLVM) on macOS 26.2
// CS 221-01 : Spring 2026
//

#ifndef PLAYERLIST_H
#define PLAYERLIST_H

#include "Player.h"

class PlayerList;

class ListNode {
    Player player;      // Player object we want to store
    ListNode *next;     // Pointer to the next node in the list
    friend PlayerList;  // Allow PlayerList class to access/modify nodes.
   public:
    ListNode(const Player &p) {
        this->player = p;
        next = NULL;
    }
};

class PlayerList {
    int length;          // List length
    ListNode *head;      // First node
    ListNode *tail;      // Last node
    ListNode *iterator;  // Iterator for traversing the list

   public:
    PlayerList();   // Constructor
    ~PlayerList();  // Destructor

    // Accessors
    int getLen() const;
    bool isEmpty() const;
    bool hasNext() const;
    Player getNext();
    double getTeamAverage();

    // Mutators
    bool add(const Player &p);
    void clear();  // Clear list
    void resetIterator() { iterator = head; };
};

#endif
