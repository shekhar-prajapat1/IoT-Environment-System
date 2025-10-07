#ifndef SENSOR_H
#define SENSOR_H

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

class Sensor {
private:
    string type;
public:
    Sensor(string t) : type(t) {
        srand(time(0));
    }

    int readValue() {
        if (type == "temperature") return rand() % 16 + 20; // 20–35°C
        if (type == "humidity") return rand() % 61 + 20;    // 20–80%
        if (type == "light") return rand() % 101;           // 0–100%
        if (type == "air") return rand() % 51 + 50;         // AQI 50–100
        return 0;
    }

    string getType() const { return type; }
};
#endif
