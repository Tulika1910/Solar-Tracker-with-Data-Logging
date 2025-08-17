import pandas as pd
import matplotlib.pyplot as plt

# Read the data
data = pd.read_csv('D:/Tracker.TXT')

# Plot LDR readings over time
plt.figure(figsize=(12, 8))
plt.subplot(2, 2, 1)
plt.plot(data['Runtime_min'], data['TL'], label='Top Left')
plt.plot(data['Runtime_min'], data['TR'], label='Top Right')
plt.plot(data['Runtime_min'], data['BL'], label='Bottom Left')
plt.plot(data['Runtime_min'], data['BR'], label='Bottom Right')
plt.xlabel('Runtime (minutes)')
plt.ylabel('LDR Reading')
plt.title('LDR Sensor Readings')
plt.legend()

# Plot servo positions
plt.subplot(2, 2, 2)
plt.plot(data['Runtime_min'], data['H_Pos'], label='Horizontal')
plt.plot(data['Runtime_min'], data['V_Pos'], label='Vertical')
plt.xlabel('Runtime (minutes)')
plt.ylabel('Servo Position (degrees)')
plt.title('Servo Positions')
plt.legend()

# Plot light intensity over time
plt.figure(figsize=(15, 10))

plt.subplot(3, 2, 1)
plt.plot(data['Runtime_min'], data['Avg_Light'], 'b-', linewidth=2)
plt.xlabel('Time (minutes)')
plt.ylabel('Average Light Intensity')
plt.title('Solar Panel Light Intensity Over Time')

plt.subplot(3, 2, 2)
plt.plot(data['Runtime_min'], data['Max_Light'], 'r-', linewidth=2)
plt.xlabel('Time (minutes)')
plt.ylabel('Maximum Light Reading')
plt.title('Peak Light Intensity')

# Correlation between servo position and light intensity
plt.subplot(3, 2, 3)
plt.scatter(data['H_Pos'], data['Avg_Light'], alpha=0.6)
plt.xlabel('Horizontal Position (degrees)')
plt.ylabel('Light Intensity')
plt.title('Light vs Horizontal Position')

# Plot solar panel performance
plt.figure(figsize=(15, 10))

plt.subplot(2, 2, 1)
plt.plot(data['Runtime_min'], data['Solar_Voltage'], 'g-', linewidth=2)
plt.xlabel('Time (minutes)')
plt.ylabel('Solar Panel Voltage (V)')
plt.title('Solar Panel Power Output')

plt.subplot(2, 2, 2)
plt.scatter(data['Avg_Light'], data['Solar_Voltage'], alpha=0.6)
plt.xlabel('LDR Light Reading')
plt.ylabel('Solar Voltage (V)')
plt.title('Light Intensity vs Solar Output')

plt.tight_layout()
plt.show()
