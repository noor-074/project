# Smart Household Energy Load & Peak-Hour Calculator

A C++ console application designed to estimate daily and monthly household electricity consumption, separate off-peak and peak-hour billing costs using seasonal tariff rates, flag high electricity bills, generate energy-saving suggestions, and persist appliance records across sessions using file handling.

---

## Features

- **Seasonal Month Selector at Startup:** Prompts for the current month (`1–12`) via `selectMonthAndRates` to automatically set the seasonal peak-hour window and corresponding off-peak/peak electricity rates.
- **Pre-loaded Sample Data:** Starts with 4 common household appliances (`Ceiling Fan`, `LED Bulb`, `Refrigerator`, `Split AC`) so calculations and reports can be tested immediately.
- **Appendable Input & Auto-Save (Option 1):** Adds new appliances without overwriting existing records (up to `MAX_APPLIANCES = 100`) and automatically saves all data to `appliances.txt` using `outFile`.
- **Load Table & Monthly Bill Summary (Options 2 & 3):** Displays aligned tabular reports with wattage, off-peak/peak hours, daily kWh, and estimated 30-day monthly cost in PKR. Flags bills exceeding `10,000 PKR`.
- **Energy-Saving Suggestions (Option 4):** Provides per-appliance recommendations based on wattage, total runtime, and the active seasonal peak-hour window.
- **Formatted Report Export (Option 5):** Saves a human-readable summary report to `energy.txt`.
- **File Reloading (Option 6):** Reads saved appliance records (including multi-word names with spaces) back from `appliances.txt` into memory using `inFile`.
- **Input Validation:** Validates month (`1–12`), wattage (`> 0`), off-peak hours (`0–20`), peak hours (`0–4`), and array capacity.

---

## Seasonal Peak Hours & Default Rates

| Season | Months | Peak-Hour Window | Off-Peak Rate | Peak Rate |
| :--- | :--- | :--- | :--- | :--- |
| **Winter** | Nov, Dec, Jan, Feb | 5:00 PM – 9:00 PM | 12.50 PKR/kWh | 20.00 PKR/kWh |
| **Summer** | May, Jun, Jul, Aug | 7:00 PM – 11:00 PM | 16.00 PKR/kWh | 28.00 PKR/kWh |
| **Spring / Autumn** | Mar, Apr, Sep, Oct | 6:00 PM – 10:00 PM | 14.00 PKR/kWh | 24.00 PKR/kWh |

---

## Menu Workflow (7 Options)

| Option | Action | Description |
| :--- | :--- | :--- |
| **1** | Add Appliances Data (Auto-saves) | Appends new appliances to the array and auto-saves to `appliances.txt` |
| **2** | View Appliances Load Table | Prints a formatted table of all stored appliances and monthly costs |
| **3** | View Monthly Bill & Warnings | Displays total kWh/day, off-peak/peak costs, total bill, and high-bill warning |
| **4** | View Energy-Saving Suggestions | Gives per-appliance recommendations based on wattage and peak hours |
| **5** | Save Report to `energy.txt` | Exports the formatted summary table and bill total to `energy.txt` |
| **6** | Load Appliances from `appliances.txt` | Reads saved appliance records back into memory using `inFile` |
| **7** | Exit | Exits the program |

---

## Formulas Used

- **Daily Energy (kWh):**
  $$\text{Daily kWh} = \frac{\text{Wattage (W)} \times \text{Hours}}{1000}$$
- **Monthly Cost (PKR, 30 days):**
  $$\text{Monthly Cost} = \text{Daily kWh} \times 30 \times \text{Rate (PKR/kWh)}$$
