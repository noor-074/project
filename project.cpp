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
    const int MAX_APPLIANCES = 100;
    Appliance appliances[MAX_APPLIANCES];
    Appliance* ptr = appliances;

    int count = 0;
    int choice = 0;
    double offpeakRate = 12.5, peakRate = 20.0, total = 0.0;

    do {
        cout << "\n==========================================================" << endl;
        cout << "          SMART HOUSEHOLD ENERGY LOAD CALCULATOR          " << endl;
        cout << "==========================================================" << endl;
        cout << "1. Add Appliances Data" << endl;
        cout << "2. View Appliances Load Table" << endl;
        cout << "3. View Monthly Bill & Warnings" << endl;
        cout << "4. View Energy-Saving Suggestions" << endl;
        cout << "5. Save Report to energy.txt" << endl;
        cout << "6. Change Tariff Rates (Off-Peak & Peak)" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                cout << "\nEnter number of appliances to track (1-" << MAX_APPLIANCES << "): ";
                cin >> count;
                while (count < 1 || count > MAX_APPLIANCES) {
                    cout << "Invalid count. Enter a value between 1 and " << MAX_APPLIANCES << ": ";
                    cin >> count;
                }

                cout << "\n--- Enter Appliance Details ---" << endl;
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

                cout << "\nAppliance data saved in memory successfully." << endl;
                break;
            }

            case 2: {
                if (count == 0) {
                    cout << "No appliance data entered yet. Choose option 1 first." << endl;
                    break;
                }

                total = 0.0;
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
                }

                cout << "=====================================================================" << endl;
                break;
            }

            case 3: {
                if (count == 0) {
                    cout << "No appliance data entered yet. Choose option 1 first." << endl;
                    break;
                }

                total = 0.0;
                for (int i = 0; i < count; i++) {
                    double offKwh = dailyoff(ptr + i);
                    double peakKwh = dailypeak(ptr + i);
                    total += cost(offKwh, offpeakRate) + cost(peakKwh, peakRate);
                }

                cout << "\n=====================================================================" << endl;
                cout << fixed << setprecision(2);
                cout << "Current Rates: Off-Peak = " << offpeakRate << " PKR/kWh | Peak = " << peakRate << " PKR/kWh" << endl;
                cout << "Total Monthly Cost: " << total << " PKR" << endl;
                if (total > 10000) {
                    cout << "Warning: High monthly electricity bill. Consider energy-saving measures." << endl;
                }
                cout << "=====================================================================" << endl;
                break;
            }

            case 4: {
                cout << "\nSuggestions for energy saving:" << endl;
                cout << "1. Use energy-efficient appliances." << endl;
                cout << "2. Shift usage of high-wattage appliances to off-peak hours." << endl;
                cout << "3. Reduce daily runtime of appliances where possible." << endl;
                cout << "4. Unplug appliances when not in use to avoid standby power consumption." << endl;
                cout << "5. Consider using renewable energy sources." << endl;
                break;
            }

            case 5: {
                if (count == 0) {
                    cout << "No appliance data to save. Choose option 1 first." << endl;
                    break;
                }

                ofstream outFile("energy.txt");
                if (!outFile.is_open()) {
                    cout << "Error: Unable to open file for writing." << endl;
                    break;
                }

                total = 0.0;
                outFile << "=====================================================================" << endl;
                outFile << left << setw(18) << "Appliance" << setw(12) << "Wattage" << setw(13) << "Daily Hours" << setw(13) << "Daily kWh" << setw(15) << "Monthly Cost" << endl;
                outFile << "=====================================================================" << endl;

                for (int i = 0; i < count; i++) {
                    double offKwh = dailyoff(ptr + i);
                    double peakKwh = dailypeak(ptr + i);
                    double totalhours = (ptr + i)->offpeakhours + (ptr + i)->peakhours;
                    double dailykwh = offKwh + peakKwh;
                    double sum = cost(offKwh, offpeakRate) + cost(peakKwh, peakRate);
                    total += sum;

                    outFile << fixed << setprecision(2);
                    outFile << left << setw(18) << (ptr + i)->name << setw(12) << (ptr + i)->wattage << setw(13) << totalhours << setw(13) << dailykwh << setw(15) << sum << endl;
                }

                outFile << "=====================================================================" << endl;
                outFile << fixed << setprecision(2);
                outFile << "Rates: Off-Peak = " << offpeakRate << " PKR/kWh | Peak = " << peakRate << " PKR/kWh" << endl;
                outFile << "Total Monthly Cost: " << total << " PKR" << endl;
                if (total > 10000) {
                    outFile << "Warning: High monthly electricity bill. Consider energy-saving measures." << endl;
                }
                outFile << "=====================================================================" << endl;
                outFile << "Suggestions for energy saving:" << endl;
                outFile << "1. Use energy-efficient appliances." << endl;
                outFile << "2. Shift usage of high-wattage appliances to off-peak hours." << endl;
                outFile << "3. Reduce daily runtime of appliances where possible." << endl;
                outFile << "4. Unplug appliances when not in use to avoid standby power consumption." << endl;
                outFile << "5. Consider using renewable energy sources." << endl;

                outFile.close();
                cout << "Energy report saved to energy.txt" << endl;
                break;
            }

            case 6: {
                cout << "\nCurrent Off-Peak Rate: " << offpeakRate << " PKR/kWh" << endl;
                cout << "Enter new Off-Peak Rate: ";
                do {
                    cin >> offpeakRate;
                    if (offpeakRate <= 0) {
                        cout << "Invalid rate. Enter a positive value: ";
                    }
                } while (offpeakRate <= 0);

                cout << "Current Peak Rate: " << peakRate << " PKR/kWh" << endl;
                cout << "Enter new Peak Rate: ";
                do {
                    cin >> peakRate;
                    if (peakRate <= 0) {
                        cout << "Invalid rate. Enter a positive value: ";
                    }
                } while (peakRate <= 0);

                cout << "Tariff rates updated successfully." << endl;
                break;
            }

            case 7:
                cout << "Thank you for using the Smart Household Energy Load Calculator!" << endl;
                break;

            default:
                cout << "Invalid choice. Please enter a number from 1 to 7." << endl;
                break;
        }
    } while (choice != 7);

    return 0;
}