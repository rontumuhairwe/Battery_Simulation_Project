#include <stdio.h>
#include "battery.h"
#include <math.h>

int main() {
    BatteryCell cell;
    initBattery(&cell, 4.2, 100.0, 25.0);

    FILE *logFile = fopen("battery_log.csv", "w");
    if (!logFile) {
        printf("Error: Unable to open log file.\n");
        return 1;
    }

    // CSV header
    fprintf(logFile, "time,voltage,current,soc,temperature\n");

    float sim_time = 0.0f;
    float dt = 1.0f; // 1 second
    int total_steps = 3600; // 1 hour

    for (int step = 0; step <= total_steps; step++) {
        // Update battery based on internal dynamic current
        updateBattery(&cell, dt, sim_time);

        // Log battery state
        logBatteryState(&cell, logFile, sim_time);

        // Advance time
        sim_time += dt;
    }

    fclose(logFile);
    printf("Simulation complete. Data saved to battery_log.csv\n");
    return 0;
}
