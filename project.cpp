#include <iostream>
#include <string>

using namespace std;

struct Appliance {
    string name;
    double wattage;
    double offpeakhours;
    double peakhours;
};

double dailyoff(const Appliance* app) {
    return (app->wattage * app->offpeakhours) / 1000.0;
}

double dailypeak(const Appliance* app) {
    return (app->wattage * app->peakhours) / 1000.0;
}

double cost(double dailykwh, double rate) {
    return dailykwh * 30.0 * rate;
}

int main() {
    const int MAX_APPLIANCES = 50;
    int count = 0;

    cout << "=========================================" << endl;
    cout << " SMART HOUSEHOLD ENERGY LOAD CALCULATOR  " << endl;
    cout << "=========================================" << endl;

    cout << "Enter number of appliances to track : ";
    cin >> count;
    while (count < 1 || count > MAX_APPLIANCES) { // maximum 50 appliances
        cout << "Invalid count. Enter a value between 1 and 50: ";
        cin >> count;
    }

    Appliance appliances[MAX_APPLIANCES];
    Appliance* ptr = appliances;

    cout << endl;
    cout << "--- Enter Appliance Details ---" << endl;
    for (int i = 0; i < count; i++) {
        cout << "\nAppliance #" << (i + 1) << endl;
        cout << "Name: ";
        cin >> (ptr + i)->name;

        cout << "Power rating in Watts (e.g., 1500 for AC): ";
        do {
            cin >> (ptr + i)->wattage;
            if ((ptr + i)->wattage <= 0) {
                cout << "Invalid wattage. Please enter a positive value: ";
            }
        } while ((ptr + i)->wattage <= 0);

        cout << "Daily usage off-peak hours (between 10pm to 6pm): ";
        do {
            cin >> (ptr + i)->offpeakhours;
            if ((ptr + i)->offpeakhours < 0 || (ptr + i)->offpeakhours > 20) {
                cout << "Invalid off-peak hours. Please enter a value between 0 and 20: ";
            }
        } while ((ptr + i)->offpeakhours < 0 || (ptr + i)->offpeakhours > 20);

        cout << "Daily usage peak hours (between 6pm to 10pm): ";
        do {
            cin >> (ptr + i)->peakhours;
            if ((ptr + i)->peakhours < 0 || (ptr + i)->peakhours > 4) {
                cout << "Invalid peak hours. Please enter a value between 0 and 4: ";
            }
        } while ((ptr + i)->peakhours < 0 || (ptr + i)->peakhours > 4);
    }

    cout << "-----------------------------------------" << endl;
    cout << "appliance\tDaily Off-Peak Usage (kWh)\tDaily Peak Usage (kWh)\tMonthly Off-Peak Cost\tMonthly Peak Cost" << endl;

    double peak = 20, off = 12, total = 0;
    for (int i = 0; i < count; i++) {
        double dailyoffpeak = dailyoff(&appliances[i]);
        double dailypeakusage = dailypeak(&appliances[i]);
        double sum = dailyoffpeak + dailypeakusage;
        double offcost = cost(dailyoffpeak, off);
        double peakcost = cost(dailypeakusage, peak);
        total += offcost + peakcost;

        cout << appliances[i].name << "\t" << dailyoffpeak << "\t" << dailypeakusage << "\t" << offcost << "\t" << peakcost << "\t";
        if ((ptr + i)->peakhours > 0 && (ptr + i)->wattage >= 1000) {
            cout << "Tip: Shift " << (ptr + i)->name << " away from peak hours." << endl;
        } else if (sum > 3.0) {
            cout << "Tip: Reduce usage of " << (ptr + i)->name << " to save energy." << endl;
        } else {
            cout << endl;
        }
    }

    cout << "-----------------------------------------" << endl;
    cout << "Total Monthly Cost: $" << total << endl;
    if (total > 10000) {
        cout << "Warning: Your monthly energy cost is very high. Consider reducing usage or upgrading to energy-efficient appliances." << endl;
    }

    return 0;
}