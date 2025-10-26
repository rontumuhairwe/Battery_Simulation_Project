import pandas as pd
import matplotlib.pyplot as plt

# Load CSV
data = pd.read_csv("battery_log.csv")

# Create figure
plt.figure(figsize=(10,6))

# Plot voltage and SOC together (scaled)
plt.plot(data["time"], data["voltage"], label="Voltage (V)")
plt.plot(data["time"], data["soc"]/20, label="SOC (% / 20)")  # scaled to match visually

# Plot current and temperature on second y-axis
plt.twinx()
plt.plot(data["time"], data["current"], label="Current (A)", linestyle='--')
plt.plot(data["time"], data["temperature"], label="Temperature (°C)", linestyle=':')

# Titles & labels
plt.title("Battery Behavior Over Time")
plt.xlabel("Time (s)")
plt.legend()
plt.grid(True)

plt.show()
