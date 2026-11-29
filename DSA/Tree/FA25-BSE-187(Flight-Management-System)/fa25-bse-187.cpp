#include <iostream>
#include <string>
#include "fa25-bse-187(treeNode).h"
#include "fa25-bse-187(flightNode).h"
using namespace std;

int main()
{
    tree<flightRecord> tn;
    int choice;

    do
    {
        cout << "\n1. Insert Flight\n";
        cout << "2. Display Inorder\n";
        cout << "3. Search Flight by ID:\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        { // input details by user for flight
            flightRecord f;

            int flightIDCheck;
            cout << "Enter Flight ID: ";
            cin >> flightIDCheck;
            if (tn.checkDuplicate(flightIDCheck)) // if no  duplicate found
            {
                f.flightID = flightIDCheck;
            }
            else
            {
                cout << "FlightID exist, try another\n";
                continue;
            }

            cout << "Enter Source: ";
            cin >> f.source;
            cout << "Enter Destination: ";
            cin >> f.destination;
            cout << "Enter Airline: ";
            cin.ignore();
            getline(cin, f.airLine);

            cout << "\n\n";
            cout << "(HH:MM:SS)->int\n";
            cout << "User enters 345 ->00:03:45\n"
                 << "User enters 3654 ->00 : 36 : 54\n"
                 << "User enters 365455 ->36 : 54 : 55\n";

            cout << "Enter departure Time (HHMMSS):\n";
            cin >> f.departureTime;
            cout << "Enter Arrival Time (HHMMSS):\n";
            cin >> f.arrivalTime;

            cout << "Enter Price: ";
            cin >> f.flightRecordPrice;
            cout << "Enter Status: ";
            cin >> f.status;

            tn.insert(f); // insert this flight record into the treeNode
            f.write(f);
            break;
        }
        case 2:
            tn.displayInorder();

            break;
        case 3:
            int no;
            cout << "Enter flightNo to find:\n";
            cin >> no;
            if (tn.searchFlight(no))
                cout << "Found\n";

            else
                cout << "Flight not found\n";
            break;

        case 0:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice\n";
        }
    } while (choice != 0);

    return 0;
}