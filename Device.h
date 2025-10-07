#ifndef DEVICE_H
#define DEVICE_H

#include <iostream>
#include <string>
using namespace std;

class Device {
private:
    string name;
    bool state;
public:
    Device(string n) : name(n), state(false) {}

    void turnOn() {
        state = true;
        cout << "✅ " << name << " turned ON.\n";
    }

    void turnOff() {
        state = false;
        cout << "❎ " << name << " turned OFF.\n";
    }

    bool getState() const { return state; }

    string getName() const { return name; }

    void displayStatus() const {
        cout << name << " -> " << (state ? "ON" : "OFF") << endl;
    }
};
#endif
