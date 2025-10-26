#include "battery.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Initialize battery
void initBattery(BatteryCell *cell, float voltage, float soc, float temperature) {
    cell->voltage = voltage;
    cell->current = 0.0;
    cell->soc = soc;
    cell->temperature = temperature;

    // Seed RNG for dynamic current
    srand((unsigned int)time(NULL));
}

// Internal function: generate realistic dynamic current
static void generateDynamicCurrent(BatteryCell *cell, float sim_time) {
    // Base load: sinusoidal variation 1–3 A
    float base_current = 2.0f + 1.0f * sinf(sim_time / 10.0f);

    // Small random jitter ±0.2 A
    float noise = ((float)rand() / RAND_MAX - 0.5f) * 0.4f;

    // Occasional charging pulse (negative current)
    if (((int)sim_time % 50) < 5) {
        cell->current = -1.5f;  // short charge pulse
    } else {
        cell->current = base_current + noise;
    }

    // Prevent overcharging beyond 100% SOC
    if (cell->soc >= 100.0f && cell->current < 0)
        cell->current = 0.0f;
}

// Update battery based on dynamic current
void updateBattery(BatteryCell *cell, float dt, float sim_time) {
    // Generate dynamic current
    generateDynamicCurrent(cell, sim_time);

    // Update SOC
    float delta_soc = (cell->current * dt) / (NOMINAL_CAPACITY * 3600.0f) * 100.0f;
    cell->soc -= delta_soc;
    if (cell->soc > 100.0f) cell->soc = 100.0f;
    if (cell->soc < 0.0f)   cell->soc = 0.0f;

    // Voltage model
    cell->voltage = MIN_VOLTAGE + (cell->soc / 100.0f) * (MAX_VOLTAGE - MIN_VOLTAGE) - (cell->current * INTERNAL_RESISTANCE);
    if (cell->voltage < MIN_VOLTAGE) cell->voltage = MIN_VOLTAGE;
    if (cell->voltage > MAX_VOLTAGE) cell->voltage = MAX_VOLTAGE;

    // Temperature rise proportional to current²
    cell->temperature += 0.005f * cell->current * cell->current * dt;
    if (cell->temperature > MAX_TEMPERATURE) cell->temperature = MAX_TEMPERATURE;

    // Safety checks
    checkSafety(cell);
}

// Safety checks
void checkSafety(BatteryCell *cell) {
    if (cell->voltage < MIN_VOLTAGE)
        printf("Warning: Low Voltage (%.2f V)\n", cell->voltage);
    if (cell->voltage > MAX_VOLTAGE)
        printf("Warning: Over Voltage (%.2f V)\n", cell->voltage);
    if (cell->temperature > MAX_TEMPERATURE)
        printf("Warning: Overheating (%.2f °C)\n", cell->temperature);
}

// Log to CSV
void logBatteryState(BatteryCell *cell, FILE *logFile, float sim_time) {
    fprintf(logFile, "%.2f,%.3f,%.2f,%.2f,%.1f\n",
            sim_time,
            cell->voltage,
            cell->current,
            cell->soc,
            cell->temperature);
}
