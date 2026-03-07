/*
 * Created by Michael Boyer on 2/17/26.
 * LLVM/Clang on macOS 26.3.1
 * CS 221-01 : Spring 2026
 *
 * Updated 3/6/26.
 */

#ifndef PLAYERLIST_H
#define PLAYERLIST_H

#include "Player.h"

class PlayerList;

class ListNode {
    Player player;      // Player object we want to store
    ListNode *prev;     // Pointer to the previous node in the list
    ListNode *next;     // Pointer to the next node in the list
    friend PlayerList;  // Allow PlayerList class to access/modify nodes.
   public:
    ListNode(const Player &p) {
        this->player = p;
        next = NULL;
        prev = NULL;
    }
};

class PlayerList {
    int length;      // List length
    ListNode *head;  // First node
    ListNode *tail;  // Last node
    ListNode *iter;  // Iterator for traversing the list

   public:
    PlayerList();   // Constructor
    ~PlayerList();  // Destructor

    // Accessors
    int getLen() const;
    bool isEmpty() const;
    bool hasNext() const;
    bool hasPrev() const;
    Player getNext();
    Player getPrev();
    double getTeamAverage();

    // Mutators
    bool add(const Player &p);  // Add player to sorted list
    bool remove(const string &first,
                const string &last);  // Remove player from sorted list
    void clear();                     // Clear list
    void resetToForward() { iter = head; };
    void resetToReverse() { iter = tail; };
};

#endif
