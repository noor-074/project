# Smart Household Energy Load & Peak-Hour Calculator

A C++ program that calculates daily electricity consumption (kWh) and estimated 30-day cost (PKR) across off-peak and peak hours (6:00 PM – 10:00 PM) for household appliances, prints usage tips, and saves a report to `energy.txt`.

## Authors
- [Noor Sultan]
- [Shahzaib Saqib]

## Features

- **`Appliance` Struct & Pointer Access:** Stores appliance `name`, `wattage`, `offpeakhours` (`0–20`), and `peakhours` (`0–4`) inside a fixed array (`Appliance appliances[50]`) accessed via an `Appliance* ptr` pointer.
- **Calculation Functions:**
  - `dailyoff` — calculates daily off-peak energy in kWh (`(wattage * offpeakhours) / 1000.0`).
  - `dailypeak` — calculates daily peak energy in kWh (`(wattage * peakhours) / 1000.0`).
  - `cost` — calculates estimated 30-day cost in PKR (`dailykwh * 30.0 * rate`).
- **Input Validation:** Validates appliance count (`1–50`), positive wattage (`> 0`), off-peak hours (`0–20`), and peak hours (`0–4`).
- **Tariff, Tips & High-Bill Warning:** Applies `12.5` PKR/kWh for off-peak hours and `20.0` PKR/kWh for peak hours, suggests shifting high-wattage peak loads or reducing heavy runtimes, flags bills above `10000` PKR, and writes the report to `energy.txt`.