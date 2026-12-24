#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

const int MAX_APPLIANCES = 100;
const string DATA_FILE = "appliances.txt";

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

// function to selects month and set tariff rates based on the month
void selectMonthAndRates(int &month, string &peakWindow, double &offpeakRate, double &peakRate) {
    cout << "=============================================\n";
    cout << " Smart Household Energy Load Calculator\n";
    cout << "=============================================\n";
    cout << "Enter current month (1-12): ";
    cin >> month;

    while (month < 1 || month > 12) {
        cout << "Invalid month! Enter a value between 1 and 12: ";
        cin >> month;
    }

    switch (month) {
        case 11: case 12: case 1: case 2:
            peakWindow = "5:00 PM - 9:00 PM (Winter)";
            offpeakRate = 12.50;
            peakRate = 20.00;
        break;
        case 5: case 6: case 7: case 8:
            peakWindow = "7:00 PM - 11:00 PM (Summer)";
            offpeakRate = 16.00;
            peakRate = 28.00;
        break;
        case 3: case 4: case 9: case 10:
            peakWindow = "6:00 PM - 10:00 PM (Spring/Autumn)";
            offpeakRate = 14.00;
            peakRate = 24.00;
        break;
    }

    cout << fixed << setprecision(2);
    cout << "Selected Peak Window : " << peakWindow << "\n";
    cout << "Off-Peak Rate        : " << offpeakRate << " PKR/kWh\n";
    cout << "Peak Rate            : " << peakRate << " PKR/kWh\n";
}

// Saves raw appliance data to appliances.txt
void saveDataToFile(const Appliance* ptr, int count) {
    ofstream outFile(DATA_FILE);
    if (!outFile.is_open()) {
        cout << "\nError: Could not open " << DATA_FILE << " for saving.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        outFile << (ptr + i)->name << "\n";
        outFile << (ptr + i)->wattage << " " << (ptr + i)->offpeakhours << " " << (ptr + i)->peakhours << "\n";
    }
    outFile.close();
}

// reading saved appliances from appliances.txt
int loadDataFromFile(Appliance* ptr) {
    ifstream inFile(DATA_FILE);

    if (!inFile) {
        cout << "\nNo saved file found.\n";
        return 0;
    }

    int count = 0;

    while (count < MAX_APPLIANCES && getline(inFile >> ws, (ptr + count)->name)) {
        inFile >> (ptr + count)->wattage >> (ptr + count)->offpeakhours >> (ptr + count)->peakhours;
        count++;
    }

    inFile.close();
    cout << "\nLoaded " << count << " appliance(s) from " << DATA_FILE << "\n";
    return count;
}

int main() {
    Appliance appliances[MAX_APPLIANCES];
    Appliance* ptr = appliances;

    int month = 0;
    string peakWindow;
    double offpeakRate = 0.0;
    double peakRate = 0.0;

    // pre loaded sample data 
    appliances[0] = {"Ceiling Fan", 75.0, 10.0, 2.0};
    appliances[1] = {"LED Bulb", 12.0, 6.0, 4.0};
    appliances[2] = {"Refrigerator", 150.0, 20.0, 4.0};
    appliances[3] = {"Split AC", 1500.0, 4.0, 2.0};
    int count = 4;

    // select month and set rates based on the month
    selectMonthAndRates(month, peakWindow, offpeakRate, peakRate);

    int choice;

    do {
        cout << "\n=============================================\n";
        cout << " Smart Household Energy Load Calculator\n";
        cout << "=============================================\n";
        cout << "Active Rates -> Off-Peak: " << fixed << setprecision(2) << offpeakRate << " PKR/kWh | Peak: " << peakRate << " PKR/kWh\n";
        cout << "Active Month : " << month << " | Peak Window: " << peakWindow << "\n";
        cout << "Appliances Stored: " << count << "/" << MAX_APPLIANCES << "\n";
        cout << "---------------------------------------------\n";
        cout << "1. Add Appliances Data (Auto-saves)\n";
        cout << "2. View Appliances Load Table\n";
        cout << "3. View Monthly Bill & Warnings\n";
        cout << "4. View Energy-Saving Suggestions\n";
        cout << "5. Save Report to energy.txt\n";
        cout << "6. Load Appliances from " << DATA_FILE << "\n";
        cout << "7. Exit\n";
        cout << "---------------------------------------------\n";
        cout << "Enter your choice (1-7): ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int remaining = MAX_APPLIANCES - count;

                if (remaining <= 0) {
                    cout << "\nStorage is full! Maximum " << MAX_APPLIANCES << " appliances allowed.\n";
                    break;
                }

                int addCount;
                cout << "\nCurrent appliances stored: " << count << "\n";
                cout << "How many new appliances do you want to add (1-" << remaining << ")? ";
                cin >> addCount;

                while (addCount < 1 || addCount > remaining) {
                    cout << "Invalid count! Enter a value between 1 and " << remaining << ": ";
                    cin >> addCount;
                }

                for (int i = count; i < count + addCount; i++) {
                    cout << "\n--- Appliance " << (i + 1) << " ---\n";

                    cout << "Name: ";
                    getline(cin >> ws, (ptr + i)->name);

                    cout << "Power rating in Watts : ";
                    cin >> (ptr + i)->wattage;
                    while ((ptr + i)->wattage <= 0) {
                        cout << "Invalid wattage! Enter a value > 0: ";
                        cin >> (ptr + i)->wattage;
                    }

                    cout << "Off-peak hours per day (0-20): ";
                    cin >> (ptr + i)->offpeakhours;
                    while ((ptr + i)->offpeakhours < 0 || (ptr + i)->offpeakhours > 20) {
                        cout << "Invalid hours! Enter a value between 0 and 20: ";
                        cin >> (ptr + i)->offpeakhours;
                    }

                    cout << "Peak hours per day (0-4): ";
                    cin >> (ptr + i)->peakhours;
                    while ((ptr + i)->peakhours < 0 || (ptr + i)->peakhours > 4) {
                        cout << "Invalid hours! Enter a value between 0 and 4: ";
                        cin >> (ptr + i)->peakhours;
                    }
                }

                count += addCount;
                saveDataToFile(ptr, count);
                cout << "\nAdded " << addCount << " appliance(s) and saved to " << DATA_FILE << ". Total stored: " << count << "\n";
                break;
            }

            case 2: {
                if (count == 0) {
                    cout << "\nNo appliances data available. Please add data first (Option 1).\n";
                    break;
                }

                cout << "\n--------------------------------------------------------------------------------\n";
                cout << left << setw(20) << "Appliance" << setw(12) << "Wattage(W)" << setw(14) << "Off-Peak(h)" << setw(10) << "Peak(h)" << setw(12) << "Daily kWh" << "Monthly Cost(PKR)\n";
                cout << "--------------------------------------------------------------------------------\n";

                cout << fixed << setprecision(2);
                for (int i = 0; i < count; i++) {
                    double offKwh = dailyoff(ptr + i);
                    double peakKwh = dailypeak(ptr + i);
                    double totalKwh = offKwh + peakKwh;
                    double monthlyCost = cost(offKwh, offpeakRate) + cost(peakKwh, peakRate);

                    cout << left << setw(20) << (ptr + i)->name << setw(12) << (ptr + i)->wattage << setw(14) << (ptr + i)->offpeakhours << setw(10) << (ptr + i)->peakhours << setw(12) << totalKwh << monthlyCost << "\n";
                }
                cout << "--------------------------------------------------------------------------------\n";
                break;
            }

            case 3: {
                if (count == 0) {
                    cout << "\nNo appliances data available. Please add data first (Option 1).\n";
                    break;
                }

                double totalOffCost = 0.0;
                double totalPeakCost = 0.0;
                double totalDailyKwh = 0.0;

                for (int i = 0; i < count; i++) {
                    double offKwh = dailyoff(ptr + i);
                    double peakKwh = dailypeak(ptr + i);
                    totalDailyKwh += (offKwh + peakKwh);
                    totalOffCost += cost(offKwh, offpeakRate);
                    totalPeakCost += cost(peakKwh, peakRate);
                }

                double totalMonthlyCost = totalOffCost + totalPeakCost;

                cout << "\n================ Monthly Bill Summary ================\n";
                cout << fixed << setprecision(2);
                cout << "Total Appliances      : " << count << "\n";
                cout << "Active Month          : " << month << " (" << peakWindow << ")\n";
                cout << "Total Daily Energy    : " << totalDailyKwh << " kWh/day\n";
                cout << "Off-Peak Rate         : " << offpeakRate << " PKR/kWh\n";
                cout << "Peak Rate             : " << peakRate << " PKR/kWh\n";
                cout << "Off-Peak Monthly Cost : " << totalOffCost << " PKR\n";
                cout << "Peak Monthly Cost     : " << totalPeakCost << " PKR\n";
                cout << "------------------------------------------------------\n";
                cout << "Estimated Monthly Bill: " << totalMonthlyCost << " PKR\n";

                if (totalMonthlyCost > 10000.0) {
                    cout << "\n[WARNING] High electricity bill detected (> 10,000 PKR)!\n";
                    cout << "Consider shifting heavy loads out of peak hours (" << peakWindow << ").\n";
                }
                cout << "======================================================\n";
                break;
            }

            case 4: {
                if (count == 0) {
                    cout << "\nNo appliances data available. Please add data first (Option 1).\n";
                    break;
                }

                cout << "\n================ Energy-Saving Suggestions ================\n";
                cout << "Active Peak Window: " << peakWindow << "\n\n";
                for (int i = 0; i < count; i++) {
                    int tipCode = 0;
                    if ((ptr + i)->wattage >= 1000.0 && (ptr + i)->peakhours > 0) {
                        tipCode = 1;
                    } else if (((ptr + i)->offpeakhours + (ptr + i)->peakhours) >= 12.0) {
                        tipCode = 2;
                    } else if ((ptr + i)->peakhours >= 3.0) {
                        tipCode = 3;
                    }

                    cout << "- " << (ptr + i)->name << ": ";
                    switch (tipCode) {
                        case 1:
                            cout << "High-wattage peak load! Shift usage outside " << peakWindow << ".\n";
                            break;
                        case 2:
                            cout << "Long daily runtime. Consider energy-efficient inverter/LED alternatives.\n";
                            break;
                        case 3:
                            cout << "Heavy peak-hour usage. Reduce peak runtime to lower your bill.\n";
                            break;
                        default:
                            cout << "Usage looks well balanced.\n";
                            break;
                    }
                }
                cout << "===========================================================\n";
                break;
            }

            case 5: {
                if (count == 0) {
                    cout << "\nNo appliances data available to save. Please add data first (Option 1).\n";
                    break;
                }

                ofstream outFile("energy.txt");
                if (!outFile.is_open()) {
                    cout << "\nError: Could not open energy.txt for writing.\n";
                    break;
                }

                outFile << "Smart Household Energy Load & Peak-Hour Report\n";
                outFile << "================================================================================\n";
                outFile << fixed << setprecision(2);
                outFile << "Active Rates -> Off-Peak: " << offpeakRate << " PKR/kWh | Peak: " << peakRate << " PKR/kWh\n";
                outFile << "Active Month : " << month << " | Peak Window: " << peakWindow << "\n\n";

                outFile << left << setw(20) << "Appliance" << setw(12) << "Wattage(W)" << setw(14) << "Off-Peak(h)" << setw(10) << "Peak(h)" << setw(12) << "Daily kWh" << "Monthly Cost(PKR)\n";
                outFile << "--------------------------------------------------------------------------------\n";

                double totalMonthlyCost = 0.0;
                for (int i = 0; i < count; i++) {
                    double offKwh = dailyoff(ptr + i);
                    double peakKwh = dailypeak(ptr + i);
                    double totalKwh = offKwh + peakKwh;
                    double monthlyCost = cost(offKwh, offpeakRate) + cost(peakKwh, peakRate);
                    totalMonthlyCost += monthlyCost;

                    outFile << left << setw(20) << (ptr + i)->name << setw(12) << (ptr + i)->wattage << setw(14) << (ptr + i)->offpeakhours << setw(10) << (ptr + i)->peakhours << setw(12) << totalKwh << monthlyCost << "\n";
                }

                outFile << "--------------------------------------------------------------------------------\n";
                outFile << "Total Estimated Monthly Bill: " << totalMonthlyCost << " PKR\n";
                if (totalMonthlyCost > 10000.0) {
                    outFile << "[WARNING] High electricity bill detected (> 10,000 PKR)!\n";
                }

                outFile.close();
                cout << "\nReport successfully saved to energy.txt!\n";
                break;
            }

            case 6:
                count = loadDataFromFile(ptr);
                break;

            case 7:
                cout << "\nThank you for using the Smart Household Energy Load & Peak-Hour Report Generator. Goodbye!\n";
                break;

            default:
                cout << "\nInvalid choice! Please select a number between 1 and 7.\n";
        }

    } while (choice != 7);

    return 0;
}