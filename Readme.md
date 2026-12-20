# Smart Household Energy Load & Peak-Hour Calculator

A C++ console application that calculates daily electricity consumption (kWh) and estimated 30-day cost (PKR) across off-peak and peak hours (6:00 PM – 10:00 PM) for household appliances, prints energy-saving tips, allows changing tariff rates at runtime, and saves a formatted report to `energy.txt`.

## Developers 
- [Noor Sultan]
- [Shahzaib Saqib]

## Features

- **`Appliance` Struct & Pointer Access:** Stores appliance `name`, `wattage`, `offpeakhours` (`0–20`), and `peakhours` (`0–4`) inside a fixed array (`MAX_APPLIANCES = 100`) accessed via an `Appliance* ptr` pointer.
- **Interactive Menu (`do-while` + `switch`):**
  1. Add Appliances Data
  2. View Appliances Load Table
  3. View Monthly Bill & Warnings
  4. View Energy-Saving Suggestions
  5. Save Report to `energy.txt`
  6. Change Tariff Rates (Off-Peak & Peak)
  7. Exit
- **Calculation Functions:**
  - `dailyoff` — calculates daily off-peak energy in kWh (`(wattage * offpeakhours) / 1000.0`).
  - `dailypeak` — calculates daily peak energy in kWh (`(wattage * peakhours) / 1000.0`).
  - `cost` — calculates estimated 30-day cost in PKR (`dailykwh * 30.0 * rate`).
- **Input Validation & State Checks:** Validates appliance count (`1–100`), positive wattage (`> 0`), off-peak hours (`0–20`), peak hours (`0–4`), and positive tariff rates. Uses `count == 0` checks to prevent viewing or saving empty data.
- **Tariff, Tips & High-Bill Warning:** Defaults to `12.5` PKR/kWh for off-peak hours and `20.0` PKR/kWh for peak hours (editable via Option 6). Displays per-appliance tips for high-wattage peak loads or heavy runtimes, flags monthly bills above `10000` PKR, and exports the full report to `energy.txt`.