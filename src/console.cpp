// Terminal version: g++ -std=c++17 src/console.cpp -o berth
#include <iostream>
#include <limits>
#include "berth.hpp"
using namespace std;

// Keeps asking until a number in range is typed (the old version looped forever).
int readInt(const string &prompt, int lo, int hi) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= lo && v <= hi) return v;
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a number from " << lo << " to " << hi << ".\n";
    }
}

void show(const Passenger &p) {
    cout << "PNR " << p.pnr << " | " << p.name << " | priority " << p.priority << " | ";
    if (p.seat < 0) cout << "waiting\n";
    else cout << "coach " << p.coach + 1 << " seat " << p.seat + 1
              << (p.seat < LOWER ? " lower\n" : " upper\n");
}

int main() {
    BerthSystem sys;
    while (true) {
        int choice = readInt("\n1 Book  2 List  3 Cancel  4 Set hours  0 Exit: ", 0, 4);
        if (choice == 0) break;
        if (choice == 1) {
            string name;
            cout << "Name: ";
            getline(cin >> ws, name);
            int pr = readInt("Priority (1 pregnant, 2 senior, 3 disability, 4 child, 5 general): ", 1, 5);
            bool lower = readInt("Berth (1 lower, 2 upper): ", 1, 2) == 1;
            bool strict = readInt("Only that berth? (1 yes, 0 no): ", 0, 1);
            int pnr = sys.book(name, pr, lower, strict);
            if (pnr > 0) show(sys.passengers[sys.byPnr[pnr]]);
        } else if (choice == 2) {
            for (auto &p : sys.passengers)
                if (p.active) show(p);
        } else if (choice == 3) {
            cout << (sys.cancel(readInt("PNR: ", 1, 1000000)) ? "Cancelled.\n" : "PNR not found.\n");
        } else {
            sys.setHours(readInt("Hours before departure: ", 0, 100000));
        }
    }
}
