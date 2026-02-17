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
        next = nullptr;
    }
};

class PlayerList {
    int lsLen;       // List length
    ListNode *head;  // First node
    ListNode *tail;  // Last node

   public:
    PlayerList();   // Constructor
    ~PlayerList();  // Destructor

    bool isEmpty();
    int getLen();

    bool add(const Player &p);
    bool remove(const Player &p);
    void clear();  // Clear list
};

#endif
