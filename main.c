#include <stdio.h>
#include "battery.h"

int main() {
    BatteryCell cell;
    initBattery(&cell, 4.2, 100.0, 25.0);  // Start at 4.2V, 100% SoC, 25°C

    FILE *logFile = fopen("battery_log.csv", "w");
    if (!logFile) {
        printf("Error opening log file!\n");
        return 1;
    }

    // Write CSV header
    fprintf(logFile, "Voltage(V),Current(A),SoC(%%),Temperature(C)\n");

    float load_current = 2.0; // 2A discharge
    float dt = 1.0;           // timestep = 1 second
    int total_time = 3600;    // simulate 1 hour

    for (int t = 0; t < total_time; t++) {
        cell.current = load_current;

        updateBattery(&cell, load_current, dt);
        checkSafety(&cell);
        logBatteryState(&cell, logFile);

        // Print progress to terminal every 600 seconds
        if (t % 600 == 0) {
            printf("Time: %ds | Voltage: %.2fV | SoC: %.1f%% | Temp: %.2f°C\n",
                   t, cell.voltage, cell.soc, cell.temperature);
        }

        // Stop simulation if battery is fully discharged
        if (cell.soc <= 0.0) {
            printf("Battery depleted at %d seconds.\n", t);
            break;
        }
    }

    fclose(logFile);
    printf("Simulation complete. Results saved to battery_log.csv\n");
    return 0;
}