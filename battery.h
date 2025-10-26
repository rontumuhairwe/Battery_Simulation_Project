#ifndef BATTERY_H
#define BATTERY_H

#include <stdio.h>

typedef struct {
    float voltage;
    float current;
    float soc;          // State of Charge (%)
    float temperature;  // °C
} BatteryCell;

// Constants
#define MAX_VOLTAGE 4.2
#define MIN_VOLTAGE 3.0
#define MAX_TEMPERATURE 60.0
#define NOMINAL_CAPACITY 5.0    // Ah
#define INTERNAL_RESISTANCE 0.05 // Ohms

// Function declarations
void initBattery(BatteryCell *cell, float voltage, float soc, float temperature);
void updateBattery(BatteryCell *cell, float dt, float sim_time);
void checkSafety(BatteryCell *cell);
void logBatteryState(BatteryCell *cell, FILE *logFile, float sim_time);

#endif
