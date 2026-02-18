//
// Created by Michael Boyer on 2/17/26.
// Clang++ Compiler (LLVM) on macOS 26.2
// CS 221-01 : Spring 2026
//

#include "PlayerList.h"

#include "Player.h"

PlayerList::PlayerList() {
    head = NULL, tail = NULL, iterator = NULL;
    length = 0;
}

PlayerList::~PlayerList() { clear(); }

int PlayerList::getLen() const { return length; }

bool PlayerList::isEmpty() const { return (head == NULL); }

bool PlayerList::hasNext() const { return (iterator != NULL); }

Player PlayerList::getNext() {
    Player p = iterator->player;
    iterator = iterator->next;
    return p;
}

bool PlayerList::add(const Player &p) {
    ListNode *temp = new ListNode(p);

    // List is currently empty...
    if (isEmpty()) {
        head = temp;

        // List is not empty...
    } else
        tail->next = temp;

    // Operations we do in either scenario.
    tail = temp;
    length++;
    return true;
}

void PlayerList::clear() {
    ListNode *temp = NULL;

    // Iterate through the list and delete each node until we reach the end.
    while (!isEmpty()) {
        temp = head->next;
        delete head;
        head = temp;
    }

    // Resetting tail and length.
    tail = NULL;
    length = 0;
}

double PlayerList::getTeamAverage() {
    double teamBattingSum = 0.0;
    while (this->hasNext()) { // While we have another player...
        Player p = this->getNext(); // Get current Player pointed at and then move to the next.
        teamBattingSum += p.getBattingAverages();
    }
    this->resetIterator(); // Pointing iterator back where we found it (head).

    return (teamBattingSum / static_cast<double>(length));
}
