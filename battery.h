#ifndef BATTERY_H
#define BATTERY_H

#include <stdio.h>

#define MAX_CELLS 4            // number of cells in your pack
#define MAX_VOLTAGE 4.2
#define MIN_VOLTAGE 3.0
#define MAX_TEMPERATURE 60.0
#define NOMINAL_CAPACITY 5.0    // Ah per cell
#define INTERNAL_RESISTANCE 0.05 // Ohms per cell

// Single battery cell
typedef struct {
    float voltage;
    float current;
    float soc;          // State of Charge (%)
    float temperature;  // °C
} BatteryCell;

// Battery pack
typedef struct {
    BatteryCell cells[MAX_CELLS];
    int num_cells;
} BatteryPack;

// Single-cell functions
void initBattery(BatteryCell *cell, float voltage, float soc, float temperature);
void updateBattery(BatteryCell *cell, float dt, float sim_time);
void checkSafety(BatteryCell *cell);

// Pack-level functions
void initBatteryPack(BatteryPack *pack, int num_cells);
void updateBatteryPack(BatteryPack *pack, float dt, float sim_time);
void logBatteryPack(BatteryPack *pack, FILE *logFile, float sim_time);

// Balancing
void activeBalanceCells(BatteryPack *pack);

#endif
