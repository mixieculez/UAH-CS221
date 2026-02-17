#include <iostream>
using namespace std;

class Clock {
    int hour;
    int minute;
    int second;

   public:
    // initialize a clock's values
    void initialize(int h, int m, int s) {
        hour = h;
        minute = m;
        second = s;
    }
};
int main() {
    // A double pointer for dynamic allocation
    double *myNums;

    // Allocate the array of 50 doubles to myNums
    myNums = new double[50];

    // Free the array from memory
    delete[] myNums;
    return 0;
}
