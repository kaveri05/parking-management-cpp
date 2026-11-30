#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

struct Vehicle{
    string number;
    string type;
    time_t entryTime;
};

vector<Vehicle>parked;
const int MAX_SLOTS=10;

void loadData(){
    ifstream file("parking.txt");
    Vehicle v;
    while (file>>v.number>>v.type>>v.entryTime){
        parked.push_back(v);

    }
    file.close();
}
void saveDate(){
    ofstream file("parking.txt");
    for(size_t i=0;i<parked.size();i++){
         file << parked[i].number << " " << parked[i].type << " "
             << parked[i].entryTime << endl;
    }
    file.close();
}
void parkVehicle() {
    if (parked.size() >= MAX_SLOTS) {
        cout << "Parking full!\n";
        return;
    }
    Vehicle v;
    cout << "Vehicle number (no spaces, ex: TN01AB1234): ";
    cin >> v.number;  
        for (size_t i = 0; i < parked.size(); i++) {
        if (parked[i].number == v.number) {
            cout << "This vehicle is already parked!\n";
            return;
        }
    }
   int choice;
    cout << "1. Bike   2. Car : ";
    cin >> choice;
    if (choice == 1) v.type = "Bike";
    else if (choice == 2) v.type = "Car";
    else {
        cout << "Invalid choice!\n";
        return;
    }
    v.entryTime = time(0);
    parked.push_back(v);
    saveDate();
    cout << "Vehicle parked successfully.\n";
    cout << "Slots left: " << MAX_SLOTS - parked.size() << endl;
}
void exitVehicle() {
    string num;
    cout << "Vehicle number to exit: ";
    cin >> num;

    for (size_t i = 0; i < parked.size(); i++) {
        if (parked[i].number == num) {
            time_t now = time(0);
            double seconds = difftime(now, parked[i].entryTime);
            int hours = (int)((seconds + 3599) / 3600);
            if (hours < 1) hours = 1;

            int rate = (parked[i].type == "Bike") ? 10 : 20;
            int fee = hours * rate;

            cout << "\n----- BILL -----\n";
            cout << "Vehicle : " << parked[i].number << endl;
            cout << "Type    : " << parked[i].type << endl;
            cout << "Hours   : " << hours << endl;
            cout << "Rate/hr : Rs." << rate << endl;
            cout << "Total   : Rs." << fee << endl;
            cout << "----------------\n";

            parked.erase(parked.begin() + i);
            saveDate();
            return;
        }
    }
    cout << "Vehicle not found!\n";
}

void showVehicles() {
    if (parked.empty()) {
        cout << "No vehicles parked.\n";
        return;
    }
    cout << "\nNumber\t\tType\tEntry Time\n";
    cout << "-----------------------------------------\n";
    for (size_t i = 0; i < parked.size(); i++) {
        char buf[30];
        strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M",
                 localtime(&parked[i].entryTime));
        cout << parked[i].number << "\t" << parked[i].type
             << "\t" << buf << endl;
    }
    cout << "Slots left: " << MAX_SLOTS - parked.size() << endl;
}

int main() {
    loadData();
    int choice;

    do {
        cout << "\n===== PARKING MANAGEMENT =====\n";
        cout << "1. Park Vehicle\n";
        cout << "2. Exit Vehicle (Bill)\n";
        cout << "3. Show Parked Vehicles\n";
        cout << "4. Quit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: parkVehicle(); break;
            case 2: exitVehicle(); break;
            case 3: showVehicles(); break;
            case 4: cout << "Thank you!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}
