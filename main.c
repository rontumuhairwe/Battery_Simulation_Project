#include <stdio.h>
#include "battery.h"

int main() {
    BatteryPack pack;
    initBatteryPack(&pack, MAX_CELLS);

    FILE *logFile = fopen("battery_pack_log.csv", "w");
    if (!logFile) {
        printf("Error: Unable to open log file.\n");
        return 1;
    }

    // CSV header
    fprintf(logFile, "time");
    for (int i = 0; i < MAX_CELLS; i++) fprintf(logFile, ",cell%d_voltage", i+1);
    for (int i = 0; i < MAX_CELLS; i++) fprintf(logFile, ",cell%d_soc", i+1);
    for (int i = 0; i < MAX_CELLS; i++) fprintf(logFile, ",cell%d_temp", i+1);
    fprintf(logFile, "\n");

    float sim_time = 0.0f;
    float dt = 1.0f;          // 1 second
    int total_steps = 3600;   // 1 hour

    for (int step = 0; step <= total_steps; step++) {
        updateBatteryPack(&pack, dt, sim_time);

        // Apply active balancing every step
        activeBalanceCells(&pack);

        logBatteryPack(&pack, logFile, sim_time);
        sim_time += dt;
    }

    fclose(logFile);
    printf("Multi-cell pack simulation with active balancing complete. Data saved to battery_pack_log.csv\n");
    return 0;
}
