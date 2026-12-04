#include <iostream>
#include <string>

using namespace std;

struct Appliance {
    string name;
    double wattage;
    double offpeakhours;
    double peakhours;
};

int main()
{
    int count=0;
    cout << "=========================================" << endl;
    cout << " SMART HOUSEHOLD ENERGY LOAD CALCULATOR  " << endl;
    cout << "=========================================" << endl;

    cout << "Enter number of appliances to track : ";
    cin >> count;
    while (count < 1 || count > 50) { //maximum 50 appliances
        cout << "Invalid count. Enter a value between 1 and 50: ";
        cin >> count;
    }

    Appliance appliances[count];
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
return 0;
}