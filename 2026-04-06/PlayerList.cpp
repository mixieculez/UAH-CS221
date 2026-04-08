/*
 * Created by Michael Boyer on 2/17/26.
 * LLVM/Clang on macOS 26.4
 * CS 221-01 : Spring 2026
 *
 * Updated 4/7/26.
 */

#include "PlayerList.h"
#include <iomanip>

using namespace std;

PlayerList::PlayerList() {
    root = NULL;
}

PlayerList::~PlayerList() { 
    free(); 
}

/* Simple insert method for a single player */
void PlayerList::insert(const Player& p) {
    insert(root, p);
}

/* Recursive insert for a single player */
void PlayerList::insert(ListNode*& node, const Player& p) {
    if (node == NULL) {
        node = new ListNode(p); // Base case
    } else {
        if (p.getLastName() < node->player.getLastName()) { // Less than (last name)
            insert(node->left, p);
        } else if (p.getLastName() == node->player.getLastName()) { // Equal to
            if (p.getFirstName() < node->player.getFirstName()) { // Less than (first name)
                insert(node->left, p);
            } else { // Greater than (first name)
                insert(node->right, p);
            }
        } else { // Greater than (last name)
            insert(node->right, p);
        }
    }
}

void PlayerList::free() {
    free(root);
    root = NULL;
}

/* Recursive free method for a single node */
void PlayerList::free(ListNode* node) {
    if (node != NULL) {
        free(node->left);
        free(node->right);
        delete node;
    }
}

int PlayerList::count() const {
    return count(root);
}

int PlayerList::count(ListNode* node) const {
    int totalCount = 0;
    
    // If not empty, count current node and recursively count children/subtrees
    if (node != NULL) { 
        totalCount = 1 + count(node->left) + count(node->right);
    }
    
    return totalCount;
}

void PlayerList::print(ostream& o) const {
    print(root, o);
}

void PlayerList::print(ListNode* node, ostream& o) const {
    string pName;
    
    if (node != NULL) {
        print(node->left, o); // Recursively call for left child
        
        // Format and print the node's name and stats
        pName = node->player.getLastName() + ", " + node->player.getFirstName();
        o << right << setw(20) << pName << " : " << right << setw(6)
            << fixed << setprecision(3) << node->player.getBattingAverages() << " "
            << right << setw(6) << fixed << setprecision(3) << node->player.getOPS()
            << endl;
            
        print(node->right, o); // Recursively call for right child
    }
}

void PlayerList::printReverse(ostream& o) const {
    printReverse(root, o);
}

void PlayerList::printReverse(ListNode* node, ostream& o) const {
    string pName;

    if (node != NULL) {
        printReverse(node->right, o); // Recursively call for right child
        
        // Format and print the current node's name and stats
        pName = node->player.getLastName() + ", " + node->player.getFirstName();
        o << right << setw(20) << pName << " : " << right << setw(6)
            << fixed << setprecision(3) << node->player.getBattingAverages() << " "
            << right << setw(6) << fixed << setprecision(3) << node->player.getOPS()
            << endl;
            
        printReverse(node->left, o); // Recursively call for left child
    }
}

/* Helper functions from earlier program assignments */

double PlayerList::getTeamAverage() const {
    double averageVal;
    int numPlayers;
    
    numPlayers = count();
    if (numPlayers == 0) {
        averageVal = 0.0;
    } else {
        averageVal = getTotalBatting(root) / static_cast<double>(numPlayers);
    }
    
    return averageVal;
}

double PlayerList::getTotalBatting(ListNode* node) const {
    double totalBatting = 0.0;
    
    if (node != NULL) {
        totalBatting = node->player.getBattingAverages() + 
                       getTotalBatting(node->left) + 
                       getTotalBatting(node->right);
    }
    
    return totalBatting;
}
