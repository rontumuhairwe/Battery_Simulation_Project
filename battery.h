#ifndef BATTERY_H
#define BATTERY_H

#include <stdio.h>

typedef struct {
    float voltage;
    float current;
    float soc;
    float temperature;
}BatteryCell;

// Function prototypes (declared here, defined in battery.c)
void initBattery(BatteryCell *cell, float voltage, float soc, float temperature);
void updateBattery(BatteryCell *cell, float load_current, float dt);
void checkSafety(BatteryCell *cell);
void logBatteryState(BatteryCell *cell, FILE *logFile);

#endif
