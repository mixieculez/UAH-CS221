#include <iomanip>
#include <iostream>
using namespace std;

class Clock {
    int hh;
    int mm;
    int ss;

   public:
    Clock();
    void setHour(int hh) { this->hh = hh; }
    void setMin(int mm)  { this->mm = mm; }
    void setSec(int ss)  { this->ss = ss; }
    int getHour() { return hh; }
    int getMin()  { return mm; }
    int getSec()  { return ss; }
    bool isAM();
};

Clock::Clock() {
    this->hh = 12;
    this->mm = 0;
    this->ss = 0;
}

bool Clock::isAM() {
    if (hh < 12)
        return true;
    return false;
}

int main() {

    Clock c;

    return 0;
}
