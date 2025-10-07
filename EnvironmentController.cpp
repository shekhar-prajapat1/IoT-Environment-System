#ifndef ENVIRONMENTCONTROLLER_H
#define ENVIRONMENTCONTROLLER_H

#include <iostream>
#include <vector>
#include "Device.h"
#include "Sensor.h"
#include "DataLogger.h"
using namespace std;

class EnvironmentController {
private:
    vector<Device> devices;
    vector<Sensor> sensors;
    DataLogger logger;

public:
    EnvironmentController() {
        // Devices
        devices.push_back(Device("Light"));
        devices.push_back(Device("Fan"));
        devices.push_back(Device("AirPurifier"));

        // Sensors
        sensors.push_back(Sensor("temperature"));
        sensors.push_back(Sensor("humidity"));
        sensors.push_back(Sensor("light"));
        sensors.push_back(Sensor("air"));
    }

    void showDevices() {
        cout << "\n--- Device Status ---\n";
        for (auto &d : devices)
            d.displayStatus();
        cout << "----------------------\n";
    }

    void controlDevice(string name, bool on) {
        for (auto &d : devices) {
            if (d.getName() == name) {
                if (on) d.turnOn();
                else d.turnOff();
                return;
            }
        }
        cout << "⚠️ Device not found!\n";
    }

    void autoControl() {
        vector<pair<string, int>> data;
        cout << "\n📊 Reading sensors...\n";

        for (auto &s : sensors) {
            int val = s.readValue();
            data.push_back({s.getType(), val});
            cout << s.getType() << ": " << val;

            if (s.getType() == "temperature") cout << "°C";
            if (s.getType() == "humidity") cout << "%";
            if (s.getType() == "light") cout << "%";
            if (s.getType() == "air") cout << " AQI";
            cout << endl;
        }

        // Logic for automatic control
        int temp = data[0].second;
        int hum = data[1].second;
        int light = data[2].second;
        int air = data[3].second;

        if (temp > 30) controlDevice("Fan", true);
        else controlDevice("Fan", false);

        if (light < 40) controlDevice("Light", true);
        else controlDevice("Light", false);

        if (air > 80) controlDevice("AirPurifier", true);
        else controlDevice("AirPurifier", false);

        logger.logData(data);
    }

    void showLogs() {
        logger.showLog();
    }
};

#endif
