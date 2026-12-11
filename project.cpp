#include <iostream>
#include <iomanip>
#include <fstream>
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
    int count = 0;
    cout << "==========================================================" << endl;
    cout << "          SMART HOUSEHOLD ENERGY LOAD CALCULATOR          " << endl;
    cout << "==========================================================" << endl;

    cout << "Enter number of appliances to track : ";
    cin >> count;
    while (count < 1 || count > 50) {
        cout << "Invalid count. Enter a value between 1 and 50: ";
        cin >> count;
    }

    Appliance appliances[50];
    Appliance* ptr = appliances;

    cout << endl;
    cout << "--- Enter Appliance Details ---" << endl;
    for (int i = 0; i < count; i++) {
        cout << "\nAppliance #" << (i + 1) << endl;
        cout << "Name: ";
        getline(cin >> ws, (ptr + i)->name);

        cout << "Power rating in Watts (e.g., 1500 for AC): ";
        do {
            cin >> (ptr + i)->wattage;
            if ((ptr + i)->wattage <= 0) {
                cout << "Invalid wattage. Please enter a positive value: ";
            }
        } while ((ptr + i)->wattage <= 0);

        cout << "Daily usage off-peak hours (outside 6pm to 10pm, 0-20): ";
        do {
            cin >> (ptr + i)->offpeakhours;
            if ((ptr + i)->offpeakhours < 0 || (ptr + i)->offpeakhours > 20) {
                cout << "Invalid off-peak hours. Please enter a value between 0 and 20: ";
            }
        } while ((ptr + i)->offpeakhours < 0 || (ptr + i)->offpeakhours > 20);

        cout << "Daily usage peak hours (between 6pm to 10pm, 0-4): ";
        do {
            cin >> (ptr + i)->peakhours;
            if ((ptr + i)->peakhours < 0 || (ptr + i)->peakhours > 4) {
                cout << "Invalid peak hours. Please enter a value between 0 and 4: ";
            }
        } while ((ptr + i)->peakhours < 0 || (ptr + i)->peakhours > 4);
    }

    ofstream outFile("energy.txt");
    double offpeakRate = 12.5, peakRate = 20.0, total = 0;
    if (outFile.is_open()) {
        outFile << "=====================================================================" << endl;
        outFile << left << setw(18) << "Appliance" << setw(12) << "Wattage" << setw(13) << "Daily Hours" << setw(13) << "Daily kWh" << setw(15) << "Monthly Cost" << endl;
        outFile << "=====================================================================" << endl;
    }
    else {
        cout << "Error: Unable to open file for writing." << endl;
    }
    
    cout << "\n=====================================================================" << endl;
    cout << left << setw(18) << "Appliance" << setw(12) << "Wattage" << setw(13) << "Daily Hours" << setw(13) << "Daily kWh" << setw(15) << "Monthly Cost" << endl;
    cout << "=====================================================================" << endl;

    for (int i = 0; i < count; i++) {
        double offKwh = dailyoff(ptr + i);
        double peakKwh = dailypeak(ptr + i);
        double totalhours = (ptr + i)->offpeakhours + (ptr + i)->peakhours;
        double dailykwh = offKwh + peakKwh;
        double sum = cost(offKwh, offpeakRate) + cost(peakKwh, peakRate);
        total += sum;

        cout << fixed << setprecision(2);
        cout << left << setw(18) << (ptr + i)->name << setw(12) << (ptr + i)->wattage << setw(13) << totalhours << setw(13) << dailykwh << setw(15) << sum << "\t";

        if ((ptr + i)->peakhours > 0 && (ptr + i)->wattage >= 1000) {
            cout << "  Tip: Shift " << (ptr + i)->name << " away from peak hours." << endl;
        } else if (dailykwh > 3.0) {
            cout << "  Tip: Reduce daily runtime on " << (ptr + i)->name << "." << endl;
        } else {
            cout << endl;
        }

        if (outFile.is_open()) {
            outFile << fixed << setprecision(2);
            outFile << left << setw(18) << (ptr + i)->name << setw(12) << (ptr + i)->wattage << setw(13) << totalhours << setw(13) << dailykwh << setw(15) << sum << endl;
        }
    }

    cout << "=====================================================================" << endl;
    cout << fixed << setprecision(2) << "Total Monthly Cost: " << total << " PKR" << endl;
    if (total > 10000) {
        cout << "Warning: High monthly electricity bill. Consider energy-saving measures." << endl;
    }
    cout << "=====================================================================" << endl;

    cout << "Suggestions for energy saving: " << endl;
    cout << "1. Use energy-efficient appliances." << endl;
    cout << "2. Shift usage of high-wattage appliances to off-peak hours." << endl;
    cout << "3. Reduce daily runtime of appliances where possible." << endl;
    cout << "4. Unplug appliances when not in use to avoid standby power consumption." << endl;
    cout << "5. Consider using renewable energy sources." << endl;
    cout << "Thank you for using the Smart Household Energy Load Calculator!" << endl;
    cout << "=====================================================================" << endl;
    if (outFile.is_open()) {
        outFile << "=====================================================================" << endl;
        outFile << fixed << setprecision(2) << "Total Monthly Cost: " << total << " PKR" << endl;
        if (total > 10000) {
            outFile << "Warning: High monthly electricity bill. Consider energy-saving measures." << endl;
        }
        outFile << "=====================================================================" << endl;
        outFile << "Suggestions for energy saving: " << endl;
        outFile << "1. Use energy-efficient appliances." << endl;
        outFile << "2. Shift usage of high-wattage appliances to off-peak hours." << endl;
        outFile << "3. Reduce daily runtime of appliances where possible." << endl;
        outFile << "4. Unplug appliances when not in use to avoid standby power consumption." << endl;
        outFile << "5. Consider using renewable energy sources." << endl;
        outFile.close();
        cout << "Energy report saved to energy.txt" << endl;
    }
    return 0;
}