"""
Filename: simulator_engine.py
Description: Local database logger and metrics visualization tool.
"""

import os
import csv
import datetime
import random
import matplotlib.pyplot as plt

class EnvironmentalDataPipeline:
    def __init__(self, root_dir="."):
        self.data_dir = os.path.join(root_dir, "data")
        self.output_dir = os.path.join(root_dir, "outputs")
        self.report_dir = os.path.join(root_dir, "reports")
        
        # Build clean operational workspace trees automatically
        for folder in [self.data_dir, self.output_dir, self.report_dir]:
            os.makedirs(folder, exist_ok=True)
            
        self.csv_path = os.path.join(self.data_dir, "air_quality_logs.csv")
        self.initialize_csv_database()

    def initialize_csv_database(self):
        if not os.path.exists(self.csv_path):
            with open(self.csv_path, mode='w', newline='', encoding='utf-8') as file:
                writer = csv.writer(file)
                writer.writerow(["Timestamp", "AQI_PPM", "Temperature_C", "Humidity_Percent", "Category", "Alert_Status"])
            print(f"[INIT] Local data log sheet established at: {self.csv_path}")

    def generate_scenario_telemetry(self, scenario="Normal"):
        timestamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        
        if scenario == "Normal":
            aqi_ppm = round(random.uniform(40.0, 230.0), 1)
            temp_c = round(random.uniform(22.0, 25.5), 1)
            humid_pct = round(random.uniform(42.0, 52.0), 1)
        elif scenario == "Moderate Pollution":
            aqi_ppm = round(random.uniform(260.0, 480.0), 1)
            temp_c = round(random.uniform(26.0, 29.5), 1)
            humid_pct = round(random.uniform(53.0, 62.0), 1)
        elif scenario == "Gas Leakage/Smoke":
            aqi_ppm = round(random.uniform(520.0, 735.0), 1)
            temp_c = round(random.uniform(31.0, 34.5), 1)
            humid_pct = round(random.uniform(32.0, 40.0), 1)
        elif scenario == "Hazardous":
            aqi_ppm = round(random.uniform(760.0, 985.0), 1)
            temp_c = round(random.uniform(36.0, 41.5), 1)
            humid_pct = round(random.uniform(22.0, 30.0), 1)
        else:
            aqi_ppm, temp_c, humid_pct = 120.0, 24.0, 45.0

        if aqi_ppm <= 250.0:
            category, alert = "Good", "OFF"
        elif aqi_ppm <= 500.0:
            category, alert = "Moderate", "OFF"
        elif aqi_ppm <= 750.0:
            category, alert = "Poor", "WARNING_ON"
        else:
            category, alert = "Hazardous", "CRITICAL_ALARM_ON"

        return [timestamp, aqi_ppm, temp_c, humid_pct, category, alert]

    def log_record(self, record):
        with open(self.csv_path, mode='a', newline='', encoding='utf-8') as file:
            writer = csv.writer(file)
            writer.writerow(record)
        print(f"[{record[0]}] Logged -> AQI: {record[1]} PPM ({record[4]}) | Alert State: {record[5]}")

    def generate_plots(self):
        timestamps, aqi_vals = [], []
        if not os.path.exists(self.csv_path): return

        with open(self.csv_path, mode='r', encoding='utf-8') as file:
            reader = csv.reader(file)
            next(reader)
            for row in reader:
                if row:
                    timestamps.append(row[0].split(" ")[1])
                    aqi_vals.append(float(row[1]))

        # Limit tracking slice window array to preserve layout balance
        x_data = timestamps[-15:]
        y_data = aqi_vals[-15:]

        plt.figure(figsize=(10, 4))
        plt.plot(x_data, y_data, marker='s', color='#2ca02c', linestyle='-', linewidth=2, label='Air Index Baseline')
        plt.axhline(y=500.0, color='orange', linestyle=':', label='Warning Boundary')
        plt.axhline(y=750.0, color='red', linestyle=':', label='Hazard Boundary')
        
        plt.title('Air Quality Index (AQI) Scenario Analytics Log', fontsize=12, fontweight='bold')
        plt.xlabel('Timestamp Clock Log Window', fontsize=10)
        plt.ylabel('Concentration Value (PPM)', fontsize=10)
        plt.grid(True, linestyle='--', alpha=0.5)
        plt.legend(loc='upper left')
        plt.xticks(rotation=45)
        plt.tight_layout()
        
        dest_path = os.path.join(self.output_dir, "environmental_trends.png")
        plt.savefig(dest_path, dpi=150)
        plt.close()
        print(f"[VISUALIZATION] Exported chart visualization panel to: {dest_path}")

    def compile_text_report(self):
        report_path = os.path.join(self.report_dir, "environmental_audit_report.txt")
        aqi_values = []
        
        with open(self.csv_path, mode='r', encoding='utf-8') as file:
            reader = csv.reader(file)
            next(reader)
            for row in reader:
                if row: aqi_values.append(float(row[1]))

        peak_value = max(aqi_values) if aqi_values else 0.0
        mean_value = sum(aqi_values) / len(aqi_values) if aqi_values else 0.0

        with open(report_path, mode='w', encoding='utf-8') as file:
            file.write("========================================================================\n")
            file.write("                AUTOMATED AIR DATA ANALYTICS REPORT AUDIT              \n")
            file.write("========================================================================\n")
            file.write(f"Generated On: {datetime.datetime.now().strftime('%Y-%m-%d %H:%M:%S')}\n")
            file.write("------------------------------------------------------------------------\n")
            file.write(f"Total Database Sub-Records Sampled:  {len(aqi_values)}\n")
            file.write(f"Maximum Peak Air Quality Spike:      {peak_value:.1f} PPM\n")
            file.write(f"Calculated Ambient Running Mean:     {mean_value:.1f} PPM\n")
            file.write("========================================================================\n")
        print(f"[REPORT] Executive data tracking summary text document saved to: {report_path}")