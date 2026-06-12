# IoT-Based Air Quality & Pollution Monitoring Dashboard
[![Framework: Arduino ESP32](https://img.shields.io/badge/Framework-Arduino%20ESP32-blue.svg)](https://www.espressif.com/)
[![Language: Python 3](https://img.shields.io/badge/Language-Python%203-green.svg)](https://www.python.org/)
[![Cloud: ThingSpeak Engine](https://img.shields.io/badge/Cloud-ThingSpeak-orange.svg)](https://thingspeak.com/)


An enterprise-grade, multi-tiered Edge-to-Cloud environmental telemetry framework. This system utilizes an ESP32 edge platform to sample atmospheric inputs, executes non-blocking safety overrides, streams synchronized tracking metrics to a live ThingSpeak cloud interface, and operates a local Python background data gateway for historical database logging and compliance reporting.

---

## 📌 Project Overview & Industrial Problem Statement

Rapid urbanization and industrial emissions have made continuous ambient air monitoring critical for public health, regulatory compliance, and occupational safety. Traditional sensing stations are bulky, expensive, and capture data isolated from local automated control loops.

This project implements an **Edge-to-Gateway-to-Cloud IoT Ecosystem** that solves these challenges through:

1. **Immediate Edge Processing:** Fast local sensor polling and automated hardware alerts (LED indicators/Piezo Buzzers) to protect workers instantly without relying on internet availability.
2. **Global Cloud Analytics:** Reliable cloud syncing to stream telemetry points to remote web dashboards for macro-trend visualization.
3. **Local Data Persistence:** An offline fallback layer running on Python to log database spreadsheets, ensuring zero data loss during network dropouts.

---

## 🛠️ System Architecture & Workflow

```text
[ ATMOSPHERIC EMISSION INPUTS ]
               │
               ▼

┌──────────────────────────────────────────┐
│                EDGE LAYER                │
│  - MQ135 Simulated Gas Transceiver (A0)  │
│  - DHT22 High-Precision Climate Tracker  │
└────────────────────┬─────────────────────┘
                     │
                     ▼ (2-Second Local Safety Loop)

┌──────────────────────────────────────────┐
│         ESP32 FIRMWARE MATRIX            │
│  - Multi-Channel 12-Bit ADC Attenuation  │
│  - Non-Blocking millis() Schedulers      │
│  - Actuator Drive (Green/Red LED/Buzzer) │
└────────────────────┬─────────────────────┘
                     │
       ┌─────────────┴─────────────┐
       ▼                           ▼

(Wi-Fi HTTP POST JSON)     (Serial Terminal Data Pipe)

┌────────────────────────┐  ┌────────────────────────┐
│      CLOUD LAYER       │  │    LOCAL GATEWAY       │
│   (ThingSpeak Core)    │  │  (Python Data Engine)  │
│  - Field 1: Gas PPM    │  │  - Sequential Sim loops│
│  - Field 2: Temp (°C)  │  │  - CSV Database Logger │
│  - Field 3: Humid (%)  │  │  - Matplotlib Plotting │
│  - Field 4: Alert Tier │  │  - Automated Reports   │
└────────────────────────┘  └────────────────────────┘
```

---

## 📁 Repository Directory Layout

The workspace is organized according to production-grade software conventions to simplify review and deployment:

```text
IoT-Air-Quality-Pollution-Monitoring-Dashboard/
│
├── arduino_code/
│   └── iot_air_quality_node/
│       └── iot_air_quality_node.ino    # Core ESP32 embedded C++ source code
│
├── circuit_diagram/
│   └── diagram.json                    # Full verified Wokwi wiring mapping file
│
├── python_simulation/
│   └── simulator_engine.py             # Python database logger and analytics engine
│
├── data/
│   └── air_quality_logs.csv            # Auto-generated time-series CSV database
│
├── outputs/
│   └── environmental_trends.png        # Auto-generated trend analysis chart
│
├── reports/
│   └── environmental_audit_report.txt  # Auto-generated text compliance report
│
├── images/
│   └── thingspeak_live_dashboard.png   # Screen capture proof of working cloud charts
│
├── .gitignore                          # Excludes system cache and Python bytecode
└── requirements.txt                    # Python package dependencies (matplotlib)
```

---

## 🔧 Component & Pin Interconnections

| External Component Module       | ESP32 Microcontroller Interface Pin | Operational Mode & Wiring Details                                        |
| ------------------------------- | ----------------------------------- | ------------------------------------------------------------------------ |
| Simulated MQ135 (Potentiometer) | GPIO 34 (Analog Input Pin)          | Connected to internal ADC1 block for safe voltage read operations.       |
| DHT22 Climate Module            | GPIO 23 (Digital I/O Pin)           | Handled via single-bus digital synchronous pulse decoding.               |
| Active Piezo Alarm Buzzer       | GPIO 27 (Digital Output Pin)        | High logic triggers immediate audio evacuation sequence.                 |
| Green Status LED                | GPIO 25 (Digital Output Pin)        | System Nominal baseline indicator. Protected by a $330,\Omega$ resistor. |
| Red Status LED                  | GPIO 26 (Digital Output Pin)        | Hazard detected indicator. Flashes non-blockingly using clock flags.     |

---

## 🚀 Execution & Deployment Instructions

### 1. Launching the Virtual Hardware Node

1. Navigate to Wokwi.com and create an ESP32 project workspace.
2. Select the `diagram.json` tab and paste the text from `circuit_diagram/diagram.json` to arrange and wire the board configuration automatically.
3. Paste the C++ source code from `arduino_code/iot_air_quality_node/iot_air_quality_node.ino` into your main editor window.
4. Verify your Write API Token keys and click **Play** to start streaming live sensor telemetry.

### 2. Launching the Local Analytics Gateway

Open a terminal panel inside the main directory on your computer and install the necessary data modules:

```bash
pip install -r requirements.txt
```

Execute the master configuration control file:

```bash
python main.py
```

The script will cycle through normal, moderate, smoke leak, and hazardous states, updating your local spreadsheets, logging charts, and text report metrics inside your workspace folders.

---

## 📊 Sample Output Profile Verification

### 1. Cloud Web Infrastructure Outputs (ThingSpeak)

The system streams scaled tracking layers directly to our cloud charts. When running under base conditions, the channel tracks data live at an ambient baseline of 74.2 PPM, proving successful synchronization across the web API gateway.

### 2. Local Database Logs Output (`data/air_quality_logs.csv`)

```csv
Timestamp,AQI_PPM,Temperature_C,Humidity_Percent,Category,Alert_Status
2026-06-12 16:14:02,74.2,24.0,40.0,Good,OFF
2026-06-12 16:32:04,342.7,27.1,54.8,Moderate,OFF
2026-06-12 16:32:07,612.8,32.4,36.2,Poor,WARNING_ON
2026-06-12 16:32:10,892.5,39.1,24.3,Hazardous,CRITICAL_ALARM_ON
```

### 3. Analytics Report Summary Output (`reports/environmental_audit_report.txt`)

```text
========================================================================
                AUTOMATED AIR DATA ANALYTICS REPORT AUDIT
========================================================================
Generated On: 2026-06-12 16:32:13
Data Source:   data\air_quality_logs.csv
------------------------------------------------------------------------
Total Database Sub-Records Sampled:  12
Maximum Peak Air Quality Spike:      945.1 PPM
Calculated Ambient Running Mean:     456.4 PPM
========================================================================
```

---

## 🎓 Learning Outcomes & Engineering Achievements

### Non-Blocking Embedded Code Design

Structured code loops around internal clock comparisons (`millis()`) instead of processor-freezing delays, ensuring immediate hardware interrupt availability.

### Dual-Layered Data Redundancy Architecture

Built isolated edge alarm protocols alongside local storage buffers to protect system integrity even during full internet dropouts.

### End-to-End Data Lifecycle Management

Gained hands-on experience routing raw analog bits through firmware conversion curves, transmitting packets across network protocols, and compiling historical CSV datasets into automated graphical trend profiles.

---

# Interview Preparation

## Q1: Explain your project.
**A:** I built an IoT-based Air Quality & Pollution Monitoring Dashboard that
reads air quality (via an MQ135 gas sensor) and temperature/humidity (via a
DHT11 sensor) using an ESP32 microcontroller. The system classifies the air
quality into Good, Moderate, Poor, or Hazardous, triggers a buzzer/LED alert
when pollution exceeds safe thresholds, logs all readings to CSV, and pushes
live data to a ThingSpeak cloud dashboard for real-time visualization. I also
built a Python-based virtual simulation so the entire pipeline - sensor data,
classification, alerts, logging, and chart/report generation - can run and be
demonstrated without physical hardware.

## Q2: Why is air quality monitoring important?
**A:** Poor air quality is linked to respiratory diseases, reduced productivity,
and long-term health risks. Continuous monitoring lets individuals, schools,
hospitals, and cities take preventive action (ventilation, masks, evacuation,
or policy decisions) before pollution becomes hazardous, rather than reacting
after the fact.

## Q3: How does the MQ135 sensor work?
**A:** The MQ135 contains a tin dioxide (SnO2) sensing layer whose electrical
resistance changes when it comes into contact with gases like CO2, ammonia,
benzene, and smoke. This resistance change is converted to an analog voltage,
which the microcontroller's ADC reads and converts into a value proportional to
gas concentration.

## Q4: How did you classify pollution levels?
**A:** I defined threshold ranges for the scaled sensor value: 0-50 = Good,
51-100 = Moderate, 101-200 = Poor, and above 200 = Hazardous. The system
compares each reading against these ranges to assign a category, which then
drives the alert logic.

## Q5: How does the alert system work?
**A:** If the classified category is "Poor" or "Hazardous", the ESP32 sets
GPIO pins HIGH to activate a buzzer and LED simultaneously. The same alert
status (0 or 1) is also sent to the cloud dashboard as a separate field so
remote alerts/notifications can be configured.

## Q6: Why did you build a virtual simulation in addition to hardware code?
**A:** Not everyone has access to physical sensors, and simulations allow
rapid testing of edge cases (e.g., a sudden smoke leak) that are hard to
reproduce physically. The Python simulation mirrors the same classification
and alert logic as the firmware, so the project's core logic can be validated,
demonstrated, and extended even without hardware.

## Q7: What cloud platform did you use and why?
**A:** ThingSpeak, because it's free, integrates directly with Arduino/ESP32
via a simple library, supports multiple data fields with automatic charting,
and offers "React" rules for threshold-based alerting - all without needing to
manage backend infrastructure.

## Q8: How is data logged and what format is used?
**A:** Sensor readings, along with timestamps and classification results, are
appended to a CSV file (`data/air_quality_log.csv`). CSV was chosen because
it's simple, human-readable, easily opened in Excel/Sheets, and works well with
Python's `csv` module and `matplotlib` for downstream analysis.

## Q9: What were the main challenges and how did you solve them?
**A:** One challenge was that MQ135 raw values aren't true PPM without
calibration against a known reference gas. I addressed this by mapping the raw
ADC range to a normalized 0-500 scale for relative classification, and noted
in the README that a calibration curve would be needed for true PPM accuracy
in a production system. Another challenge was ThingSpeak's rate limit
(15 seconds between updates on the free tier), which I handled with an
appropriate delay in the main loop.

## Q10: How would you scale or improve this project for a real deployment?
**A:** I'd add a calibrated PM2.5/PM10 particulate sensor for a true AQI
calculation matching government standards, use MQTT with a broker like
Mosquitto for lower-latency, multi-node communication, build a Node-RED
dashboard for richer visualization, add SMS/push notifications via
Twilio or IFTTT, and store historical data in a time-series database
(e.g., InfluxDB) for trend analysis and ML-based pollution forecasting.

## 🤝 Connect With Me

If you have any questions about this architecture, want to collaborate on IoT projects, or are looking to hire an enthusiastic Embedded Systems & IoT Engineer, feel free to reach out!

* **GitHub:** [github.com/YOUR_USERNAME](https://github.com/YOUR_USERNAME)
* **LinkedIn:** [linkedin.com/in/YOUR_LINKEDIN_ID](https://linkedin.com/in/YOUR_LINKEDIN_ID)
* **Project Simulation Platform:** Verified Live on [Wokwi Virtual Canvas](https://wokwi.com)
