#include "battery.h"
#include <stdlib.h>

// Initialize a battery cell
void initBattery(BatteryCell *cell, float voltage, float soc, float temperature) {
    cell->voltage = voltage;
    cell->current = 0.0; 
    cell->soc = soc;
    cell->temperature = temperature;
}

// Update the battery parameters over time
void updateBattery(BatteryCell *cell, float load_current, float dt) {
    float capacity = 5.0; // Ah, example capacity for one cell
    float delta_soc = (load_current * dt) / (capacity * 3600.0) * 100.0;

    // Decrease SOC (discharging)
    cell->soc -= delta_soc;
    if (cell->soc < 0) cell->soc = 0;

    // Approximate voltage as a function of SoC (simple model)
    cell->voltage = 3.0 + (cell->soc / 100.0) * 1.2; 

    // Simple heating effect (optional)
    cell->temperature += 0.01 * load_current * load_current; 
}

// Check for abnormal conditions
void checkSafety(BatteryCell *cell) {
    if (cell->voltage < 3.0)
        printf("Warning: Low Voltage (%.2f V)\n", cell->voltage);
    if (cell->voltage > 4.2)
        printf("Warning: Over Voltage (%.2f V)\n", cell->voltage);
    if (cell->temperature > 60.0)
        printf("Warning: Overheating (%.2f °C)\n", cell->temperature);
}

// Log state to a CSV file
void logBatteryState(BatteryCell *cell, FILE *logFile) {
    fprintf(logFile, "%.2f,%.2f,%.2f,%.2f\n",
            cell->voltage, cell->current, cell->soc, cell->temperature);
}