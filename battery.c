#include "battery.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// -------------------- Single-cell functions --------------------

// Initialize a single cell
void initBattery(BatteryCell *cell, float voltage, float soc, float temperature) {
    cell->voltage = voltage;
    cell->current = 0.0;
    cell->soc = soc;
    cell->temperature = temperature;
}

// Internal function: generate dynamic current
static void generateDynamicCurrent(BatteryCell *cell, float sim_time) {
    // Base sinusoidal load: 1–3 A
    float base_current = 2.0f + 1.0f * sinf(sim_time / 10.0f);
    // Random jitter ±0.2 A
    float noise = ((float)rand() / RAND_MAX - 0.5f) * 0.4f;

    // Short charging pulse
    if (((int)sim_time % 50) < 5)
        cell->current = -1.5f;
    else
        cell->current = base_current + noise;

    // Prevent overcharge
    if (cell->soc >= 100.0f && cell->current < 0)
        cell->current = 0.0f;
}

// Update single cell
void updateBattery(BatteryCell *cell, float dt, float sim_time) {
    generateDynamicCurrent(cell, sim_time);

    // Update SOC
    float delta_soc = (cell->current * dt) / (NOMINAL_CAPACITY * 3600.0f) * 100.0f;
    cell->soc -= delta_soc;
    if (cell->soc > 100.0f) cell->soc = 100.0f;
    if (cell->soc < 0.0f)   cell->soc = 0.0f;

    // Voltage with IR drop
    cell->voltage = MIN_VOLTAGE + (cell->soc / 100.0f) * (MAX_VOLTAGE - MIN_VOLTAGE) - (cell->current * INTERNAL_RESISTANCE);
    if (cell->voltage < MIN_VOLTAGE) cell->voltage = MIN_VOLTAGE;
    if (cell->voltage > MAX_VOLTAGE) cell->voltage = MAX_VOLTAGE;

    // Temperature rise (non-linear with current)
    cell->temperature += 0.005f * cell->current * cell->current * dt;
    if (cell->temperature > MAX_TEMPERATURE) cell->temperature = MAX_TEMPERATURE;

    // Safety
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

// -------------------- Pack-level functions --------------------

// Initialize battery pack
void initBatteryPack(BatteryPack *pack, int num_cells) {
    pack->num_cells = num_cells;
    for (int i = 0; i < num_cells; i++) {
        initBattery(&pack->cells[i], 4.2f, 100.0f, 25.0f);
    }
    srand((unsigned int)time(NULL));
}

// Update pack
void updateBatteryPack(BatteryPack *pack, float dt, float sim_time) {
    for (int i = 0; i < pack->num_cells; i++) {
        updateBattery(&pack->cells[i], dt, sim_time);
    }
}

// Log pack to CSV
void logBatteryPack(BatteryPack *pack, FILE *logFile, float sim_time) {
    fprintf(logFile, "%.2f", sim_time);
    // Voltages
    for (int i = 0; i < pack->num_cells; i++)
        fprintf(logFile, ",%.3f", pack->cells[i].voltage);
    // SOCs
    for (int i = 0; i < pack->num_cells; i++)
        fprintf(logFile, ",%.2f", pack->cells[i].soc);
    // Temperatures
    for (int i = 0; i < pack->num_cells; i++)
        fprintf(logFile, ",%.1f", pack->cells[i].temperature);
    fprintf(logFile, "\n");
}

// -------------------- Active balancing --------------------

// Active cell balancing: transfer charge from high SOC cells to low SOC cells
void activeBalanceCells(BatteryPack *pack) {
    float avg_soc = 0.0f;
    for (int i = 0; i < pack->num_cells; i++)
        avg_soc += pack->cells[i].soc;
    avg_soc /= pack->num_cells;

    float balance_rate = 0.05f; // fraction of SOC difference per step

    for (int i = 0; i < pack->num_cells; i++) {
        float diff = pack->cells[i].soc - avg_soc;

        if (diff > 0.5f) {
            // Find a lower SOC cell to transfer charge to
            for (int j = 0; j < pack->num_cells; j++) {
                if (pack->cells[j].soc < avg_soc - 0.5f) {
                    float transfer = diff * balance_rate;
                    pack->cells[i].soc -= transfer;
                    pack->cells[j].soc += transfer;

                    // Prevent exceeding bounds
                    if (pack->cells[i].soc < 0.0f) pack->cells[i].soc = 0.0f;
                    if (pack->cells[j].soc > 100.0f) pack->cells[j].soc = 100.0f;

                    break; // only transfer to one cell per step
                }
            }
        }
    }
}
