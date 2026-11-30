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
    cout << endl;
    cout << "--- Enter Appliance Details ---" << endl;
    for (int i = 0; i < count; i++) {
        cout << "\nAppliance #" << (i + 1) << endl;
        cout << "Name: ";
        cin >> appliances[i].name;
        cout << "Power rating in Watts (e.g., 1500 for AC): ";
        cin >> appliances[i].wattage;
        cout << "Daily usage off-peak hours (between 10pm to 6pm): ";
        cin >> appliances[i].offpeakhours;
        cout << "Daily usage peak hours (between 6pm to 10pm): ";
        cin >> appliances[i].peakhours;
    }
    
return 0;
}