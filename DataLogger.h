#ifndef DATALOGGER_H
#define DATALOGGER_H

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <vector>
#include <sstream>
using namespace std;

class DataLogger {
private:
    string filename;
public:
    DataLogger(string fname = "data_log.txt") : filename(fname) {}

    void logData(vector<pair<string, int>> data) {
        ofstream file(filename, ios::app);
        time_t now = time(0);
        string timestamp = ctime(&now);
        timestamp.pop_back(); // remove newline

        file << timestamp << " | ";
        for (auto &d : data)
            file << d.first << ":" << d.second << " ";
        file << endl;
        file.close();
    }

    void showLog() {
        ifstream file(filename);
        string line;
        cout << "\n📜 --- Logged Data --- 📜\n";
        while (getline(file, line))
            cout << line << endl;
        cout << "------------------------\n";
        file.close();
    }
};
#endif
