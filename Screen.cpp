#include "Screen.h"
#include <iostream>
#include <iomanip>

using namespace std;

void Screen::display(uint8_t value) {
    cout << "Screen Output: " << hex << uppercase << setfill('0') << setw(2)
         << int(value) << dec << setfill(' ');
    if (value >= 32 && value <= 126)
        cout << " (ASCII: " << char(value) << ")";
    cout << "\n";
}   


void Screen::clear() {

}