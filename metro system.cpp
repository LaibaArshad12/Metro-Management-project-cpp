#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;
struct Route 
{
    string routeName;
    string routeFrom;
    string routeTo;
    string driverName;
    string fromTime;
    string endTime;
};

// Add a route
void addRoute() {
    Route r;
    cin.ignore();
    cout << "Enter Route Name: ";
    getline(cin, r.routeName);
    cout << "Enter Route From: ";
    getline(cin, r.routeFrom);
    cout << "Enter Route To: ";
    getline(cin, r.routeTo);
    cout << "Enter Driver Name: ";
    getline(cin, r.driverName);
    cout << "Enter From Time: ";
    getline(cin, r.fromTime);
    cout << "Enter End Time: ";
    getline(cin, r.endTime);

   ofstream fout("routes.txt", ios::app);
   fout << r.routeName << "|" << r.routeFrom << "|" << r.routeTo << "|" 
         << r.driverName << "|" << r.fromTime << "|" << r.endTime << endl;
    fout.close();

    cout << "** Route added successfully.**\n";
}

// Display all routes
void displayAllRoutes() {
    ifstream fin("routes.txt");
    string line;
    int count = 0;
    cout << "\n All Routes:\n";
    while (getline(fin, line)) {
        stringstream ss(line);
        Route r;
        getline(ss, r.routeName, '|');
        getline(ss, r.routeFrom, '|');
        getline(ss, r.routeTo, '|');
        getline(ss, r.driverName, '|');
        getline(ss, r.fromTime, '|');
        getline(ss, r.endTime, '|');

        cout << "\nRoute Name : " << r.routeName;
        cout << "\nFrom       : " << r.routeFrom;
        cout << "\nTo         : " << r.routeTo;
        cout << "\nDriver     : " << r.driverName;
        cout << "\nFrom Time  : " << r.fromTime;
        cout << "\nEnd Time   : " << r.endTime << "\n";
        count++;
    }
    if (count == 0)
        cout << "No routes found.\n";
    fin.close();
}

// Display a single route by name
void displaySingleRoute() {
    ifstream fin("routes.txt");
    string searchName, line;
    bool found = false;
    cin.ignore();
    cout << "\nEnter Route Name to search: ";
    getline(cin, searchName);

    while (getline(fin, line)) {
        stringstream ss(line);
        Route r;
        getline(ss, r.routeName, '|');
        getline(ss, r.routeFrom, '|');
        getline(ss, r.routeTo, '|');
        getline(ss, r.driverName, '|');
        getline(ss, r.fromTime, '|');
        getline(ss, r.endTime, '|');

        if (r.routeName == searchName) {
            cout << "\nRoute Name : " << r.routeName;
            cout << "\nFrom       : " << r.routeFrom;
            cout << "\nTo         : " << r.routeTo;
            cout << "\nDriver     : " << r.driverName;
            cout << "\nFrom Time  : " << r.fromTime;
            cout << "\nEnd Time   : " << r.endTime << "\n";
            found = true;
            break;
        }
    }
    fin.close();

    if (!found)
        cout << " Route not found.\n";
}

// Amend a route
void amendRoute() {
    ifstream fin("routes.txt");
    ofstream fout("temp.txt");

    string name, line;
    bool found = false;

    cin.ignore();
    cout << "\nEnter Route Name to amend: ";
    getline(cin, name);

    while (getline(fin, line)) {
        stringstream ss(line);
        Route r;
        getline(ss, r.routeName, '|');
        getline(ss, r.routeFrom, '|');
        getline(ss, r.routeTo, '|');
        getline(ss, r.driverName, '|');
        getline(ss, r.fromTime, '|');
        getline(ss, r.endTime, '|');

        if (r.routeName == name) {
            cout << "\nEnter New Route From: ";
            getline(cin, r.routeFrom);
            cout << "Enter New Route To: ";
            getline(cin, r.routeTo);
            cout << "Enter New Driver Name: ";
            getline(cin, r.driverName);
            cout << "Enter New From Time: ";
            getline(cin, r.fromTime);
            cout << "Enter New End Time: ";
            getline(cin, r.endTime);
            found = true;
        }

        fout << r.routeName << "|" << r.routeFrom << "|" << r.routeTo << "|" 
             << r.driverName << "|" << r.fromTime << "|" << r.endTime << endl;
    }

    fin.close();
    fout.close();
    remove("routes.txt");
    rename("temp.txt", "routes.txt");

    if (found)
        cout << " Route updated successfully.\n";
    else
        cout << " Route not found.\n";
}

// Delete a route
void deleteRoute() {
    ifstream fin("routes.txt");
    ofstream fout("temp.txt");

    string name, line;
    bool found = false;

    cin.ignore();
    cout << "\nEnter Route Name to delete: ";
    getline(cin, name);

    while (getline(fin, line)) {
        stringstream ss(line);
        Route r;
        getline(ss, r.routeName, '|');
        getline(ss, r.routeFrom, '|');
        getline(ss, r.routeTo, '|');
        getline(ss, r.driverName, '|');
        getline(ss, r.fromTime, '|');
        getline(ss, r.endTime, '|');

        if (r.routeName != name)
            fout << r.routeName << "|" << r.routeFrom << "|" << r.routeTo << "|" 
                 << r.driverName << "|" << r.fromTime << "|" << r.endTime << endl;
        else
            found = true;
    }

    fin.close();
    fout.close();
    remove("routes.txt");
    rename("temp.txt", "routes.txt");

    if (found)
        cout << " Route deleted successfully.\n";
    else
        cout << " Route not found.\n";
}

// Search by any stop (either From or To)
void searchByStop() {
    ifstream fin("routes.txt");
    string stop, line;
    bool found = false;
    cin.ignore();
    cout << "\nEnter stop name to search (from/to): ";
    getline(cin, stop);

    while (getline(fin, line)) {
        stringstream ss(line);
        Route r;
        getline(ss, r.routeName, '|');
        getline(ss, r.routeFrom, '|');
        getline(ss, r.routeTo, '|');
        getline(ss, r.driverName, '|');
        getline(ss, r.fromTime, '|');
        getline(ss, r.endTime, '|');

        if (r.routeFrom == stop || r.routeTo == stop) {
            cout << "\nRoute Name : " << r.routeName;
            cout << "\nFrom       : " << r.routeFrom;
            cout << "\nTo         : " << r.routeTo;
            cout << "\nDriver     : " << r.driverName;
            cout << "\nFrom Time  : " << r.fromTime;
            cout << "\nEnd Time   : " << r.endTime << "\n";
            found = true;
        }
    }

    if (!found)
        cout << " No route found for that stop.\n";

    fin.close();
}

// Menu
int main() {
    int choice;
    do {
        cout << "\n====== Metro Bus Route Manager ======\n";
        cout << "1. Add Route\n";
        cout << "2. Display All Routes\n";
        cout << "3. Display Single Route\n";
        cout << "4. Amend Route\n";
        cout << "5. Delete Route\n";
        cout << "6. Search by Stop\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addRoute(); break;
            case 2: displayAllRoutes(); break;
            case 3: displaySingleRoute(); break;
            case 4: amendRoute(); break;
            case 5: deleteRoute(); break;
            case 6: searchByStop(); break;
            case 7: cout << " Exiting program.\n"; break;
            default: cout << " Invalid choice.\n";
        }

    } while (choice != 7);

    return 0;
}

