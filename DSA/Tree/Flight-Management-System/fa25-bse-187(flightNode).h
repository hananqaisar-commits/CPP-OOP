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

    void DisplayRecordFlightTime()
    {

        int depraturehour = departureTime % 10000;
        int depratureMinute = (departureTime % 100) / 100;
        int depratureSecond = departureTime % 100;

        int arrivalHour = departureTime % 10000;
        int arrivalMinute = (departureTime % 100) / 100;
        int arrivalSecond = departureTime % 100;

        cout << "--------------------------------------------------------------\n";
        cout << "DepartureTime: " << depraturehour << ":" << depratureMinute << ":" << depratureMinute << "\n";
        cout << "--------------------------------------------------------------\n";
        cout << "ArrivalTime: " << depraturehour << ":" << depratureMinute << ":" << depratureMinute << "\n";
        cout << "--------------------------------------------------------------\n";
        cout << "Flight Duration:" << arrivalHour - depraturehour << ":" << arrivalMinute - depratureMinute << ":" << arrivalSecond - depratureSecond << "\n";
        cout << "--------------------------------------------------------------\n";
    }
};