/*
 * Created by Michael Boyer on 2/17/26.
 * LLVM/Clang on macOS 26.3.1
 * CS 221-01 : Spring 2026
 *
 * Updated 3/6/26.
 */

#include "PlayerList.h"

#include "Player.h"

PlayerList::PlayerList() {
    head = NULL, tail = NULL, iter = NULL;
    length = 0;
}

PlayerList::~PlayerList() { clear(); }

int PlayerList::getLen() const { return length; }

bool PlayerList::isEmpty() const { return (head == NULL); }

bool PlayerList::hasPrev() const { return (iter != NULL); }

bool PlayerList::hasNext() const { return (iter != NULL); }

Player PlayerList::getPrev() {
    Player p = iter->player;
    iter = iter->prev;
    return p;
}

Player PlayerList::getNext() {
    Player p = iter->player;
    iter = iter->next;
    return p;
}

bool PlayerList::add(const Player &p) {
    // Create a new node with the given Player.
    ListNode *temp = new ListNode(p);
    ListNode *curr = head;

    // This is a sorted list, so we will iterate through the linked list
    // until we find the correct position for the new node.
    while (curr != NULL) {
        // If our new Player's last name is less than the current player's last
        // name, we found the spot.
        if (temp->player.getLastName() < curr->player.getLastName()) break;

        // If the last names are the same, we will compare first names to find
        // the correct spot.
        else if (temp->player.getLastName() == curr->player.getLastName())
            if (temp->player.getFirstName() < curr->player.getFirstName())
                break;

        // Otherwise, keep moving
        curr = curr->next;
    }

    // We have the position for the node.
    // First case: list is empty.
    if (isEmpty()) {
        head = temp;
        tail = temp;
    }

    // Second case: inserting at the start of the list.
    else if (curr == head) {
        temp->prev = NULL;
        temp->next = head;
        head->prev = temp;
        head = temp;
    }

    // Third case: inserting at the end of the list.
    else if (curr == NULL) {
        temp->prev = tail;
        temp->next = NULL;
        tail->next = temp;
        tail = temp;
    }

    // Fourth case: inserting in the middle of the list.
    else {
        (curr->prev)->next = temp;
        temp->prev = curr->prev;
        temp->next = curr;
        curr->prev = temp;
    }

    length++;
    return true;
}

bool PlayerList::remove(const string& first, const string& last) {
    ListNode *curr = head;

    while (curr != NULL) {
       if (curr->player.getLastName() == last && curr-> player.getFirstName() == first) break;
       curr = curr->next;
    }

    if (curr == NULL) return false;  // Player not found

    // First case: removing only node in the list.
    if (head == curr && tail == curr) {
        head = NULL;
        tail = NULL;
        delete curr;
    }

    // Second case: removing first node in the list.
    else if (head == curr) {
        head = head->next;
        head->prev = NULL;
        delete curr;
    }

    // Third case: removing last node in the list.
    else if (tail == curr) {
        tail = tail->prev;
        tail->next = NULL;
        delete curr;
    }

    // Fourth case: removing node in the middle of the list.
    else {
        (curr->prev)->next = curr->next;
        (curr->next)->prev = curr->prev;
        delete curr;
    }

    length--;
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

    // Resetting tail, iterator and length.
    tail = NULL;
    iter = NULL;
    length = 0;
}

double PlayerList::getTeamAverage() {
    double teamBattingSum = 0.0;
    this->resetToForward();  // Pointing iterator to the head of the list.

    while (this->hasNext()) {        // While we have another player...
        Player p = this->getNext();  // Get current Player pointed at and then
                                     // move to the next.
        teamBattingSum += p.getBattingAverages();
    }
    this->resetToForward();  // Pointing iterator back where we found it.

    return (teamBattingSum / static_cast<double>(length));
}
