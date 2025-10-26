import pandas as pd
import matplotlib.pyplot as plt

# Load CSV
csv_file = "battery_pack_log.csv"
data = pd.read_csv(csv_file)

time = data['time']
num_cells = (len(data.columns) - 1) // 3  # voltage, soc, temp per cell

# -------------------- SOC Plot --------------------
plt.figure(figsize=(12, 5))
for i in range(num_cells):
    plt.plot(time, data[f'cell{i+1}_soc'], label=f'Cell {i+1}')
plt.title('SOC Convergence with Active Balancing')
plt.xlabel('Time (s)')
plt.ylabel('SOC (%)')
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.show()

# -------------------- Voltage Plot --------------------
plt.figure(figsize=(12, 5))
for i in range(num_cells):
    plt.plot(time, data[f'cell{i+1}_voltage'], label=f'Cell {i+1}')
plt.title('Cell Voltages Over Time')
plt.xlabel('Time (s)')
plt.ylabel('Voltage (V)')
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.show()

# -------------------- Temperature Plot --------------------
plt.figure(figsize=(12, 5))
for i in range(num_cells):
    plt.plot(time, data[f'cell{i+1}_temp'], label=f'Cell {i+1}')
plt.title('Cell Temperatures Over Time')
plt.xlabel('Time (s)')
plt.ylabel('Temperature (°C)')
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.show()
