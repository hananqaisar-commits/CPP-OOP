#pragma once
#include <iostream>
#include <string>

struct flightRecord
{
public:
    int flightID;
    std::string source;
    std::string destination;
    std::string airLine;
    int departureTime;
    int arrivalTime;
    float flightDuration;
    int flightRecordPrice;
    std::string status;

    void write(const flightRecord &f)
    {
        ofstream out("flights.txt", ios::app);
        if (!out)
        {
            cout << "Error in file opening\n";
            return;
        }

        out << f.flightID << "," << f.source << "," << f.destination << ","
            << f.airLine << "," << f.departureTime << "," << f.arrivalTime << ","
            << f.flightDuration << "," << f.flightRecordPrice << ","
            << f.status << "\n";
        out.close(); // clode the file safely
    }
    bool loadRecord(ifstream &in, flightRecord &f)
    {
        string temp;
        if (!getline(in, temp, ','))
            return false;
        f.flightID = stoi(temp);
        getline(in, f.source, ',');
        getline(in, f.destination, ',');
        getline(in, f.airLine, ',');
        getline(in, temp, ',');
        f.departureTime = stoi(temp);
        getline(in, temp, ',');
        f.arrivalTime = stoi(temp);
        getline(in, temp, ',');
        f.flightDuration = stof(temp);
        getline(in, temp, ',');
        f.flightRecordPrice = stoi(temp);
        getline(in, f.status);
        return true;
    }
    void DisplayRecordFlightTime()
    {
        int depraturehour = departureTime / 10000;
        int depratureMinute = (departureTime / 100) % 100;
        int depratureSecond = departureTime % 100;

        int arrivalHour = arrivalTime / 10000;
        int arrivalMinute = (arrivalTime % 100) / 100;
        int arrivalSecond = arrivalTime % 100;

        cout << "--------------------------------------------------------------\n";
        cout << "DepartureTime:\t\t " << depraturehour << ":" << depratureMinute << ":" << depratureMinute << "\n";
        cout << "--------------------------------------------------------------\n";
        cout << "ArrivalTime:\t\t " << depraturehour << ":" << depratureMinute << ":" << depratureMinute << "\n";
        cout << "--------------------------------------------------------------\n";
        cout << "Flight Duration:\t\t" << arrivalHour - depraturehour << ":" << arrivalMinute - depratureMinute << ":" << arrivalSecond - depratureSecond << "\n";
        cout << "--------------------------------------------------------------\n";
    }
};