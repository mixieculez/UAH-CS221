#include "PlayerList.h"

PlayerList::PlayerList() {
    head = NULL, tail = NULL;
    lsLen = 0;
}

PlayerList::~PlayerList() { clear(); }

bool PlayerList::isEmpty() { return (head == NULL); }

int PlayerList::getLen() { return lsLen; }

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
    lsLen++;
    return true;
}

bool PlayerList::remove(const Player &p) {
    ListNode *curr = head;
    ListNode *prev = NULL;

    // If the list is already empty, return false (unsuccessful).
    if (isEmpty()) return false;

    // If head is what we want to remove
    if (head->player == p) {
        head = head->next; // Move head forward
        tail = (head == NULL) ? NULL : tail; // If list is empty, make sure tail isn't dangling, otherwise we're good.

        delete curr;
        lsLen--;

        return true;
    }

    // If a middle node or tail is what we want to remove
    while (curr->player != p) {
        prev = curr;
        curr = curr->next;
        if (curr == NULL) return false;  // We did not find it
    }

    // We found it; link previous node to the one after our match
    // and delete our match.
    if (curr == tail) {
        tail = prev; // Make the previous node our new tail
        prev->next = NULL;
    } else
        prev->next = curr->next;

    // Make the deallocation and return success.
    delete curr;
    lsLen--;
    return true;
}

void PlayerList::clear() {
    ListNode *temp = NULL;

    // Put temp after the current head, deallocate current head and point it to temp's node.
    while (!isEmpty()) {
        temp = head->next;
        delete head;
        head = temp;
    }

    // Make sure tail isn't dangling and update list length
    tail = NULL;
    lsLen = 0;
}
