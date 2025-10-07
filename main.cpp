#include "EnvironmentController.h"
#include <thread>
#include <chrono>

using namespace std;

int main() {
    EnvironmentController system;
    string command;

    cout << "🌍 IoT-Based Environmental Monitoring System 🌍\n";
    cout << "Commands:\n";
    cout << "  STATUS          - Show all device status\n";
    cout << "  AUTO            - Read sensors + auto control\n";
    cout << "  ON <device>     - Turn ON device manually\n";
    cout << "  OFF <device>    - Turn OFF device manually\n";
    cout << "  LOG             - Show logged data\n";
    cout << "  EXIT            - Quit program\n";

    while (true) {
        cout << "\n> ";
        cin >> command;
        for (auto &c : command) c = toupper(c);

        if (command == "STATUS") system.showDevices();
        else if (command == "AUTO") system.autoControl();
        else if (command == "LOG") system.showLogs();
        else if (command == "ON") {
            string name; cin >> name;
            name[0] = toupper(name[0]);
            system.controlDevice(name, true);
        } else if (command == "OFF") {
            string name; cin >> name;
            name[0] = toupper(name[0]);
            system.controlDevice(name, false);
        } else if (command == "EXIT") {
            cout << "👋 Exiting System...\n";
            break;
        } else {
            cout << "❌ Unknown command!\n";
        }
        this_thread::sleep_for(chrono::milliseconds(600));
    }

    return 0;
}
