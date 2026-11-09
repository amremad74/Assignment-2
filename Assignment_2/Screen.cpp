#include "Screen.h"
#include <iostream>
#include <iomanip>

using namespace std;

void Screen::display(uint8_t value) {
    cout << "Screen Output: "
         << hex << uppercase << setfill('0') << setw(2)
         << (int) value
         << " (ASCII: " << (char)value << ")" << "\n";

    cout << dec;
}   


void Screen::clear() {
    cout << "\n----- Screen Cleared -----\n";
}