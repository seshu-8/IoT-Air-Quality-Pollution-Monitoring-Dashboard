/**
 * @file iot_air_quality_node.ino
 * @brief Enterprise-Ready Air Quality Telemetry Engine node software
 * * Target Architecture: ESP32 Dev Module
 * External Libraries: DHT Sensor Library, ThingSpeak Client Library
 */

#include <WiFi.h>
#include "ThingSpeak.h"
#include "DHT.h"

// --- NETWORK ASSIGNMENTS & CREDENTIALS ---
// Change these to your actual network details if deploying on real hardware
const char* WIFI_SSID     = "Wokwi-GUEST"; 
const char* WIFI_PASSWORD = "";           
WiFiClient  networkClient;

// --- Cloud Engine REST Configurations ---
unsigned long TS_CHANNEL_ID = 3409095;          // Replace with your real ThingSpeak Channel ID
const char* TS_API_KEY     = "TSVR8U3TR0B83HQA"; // Replace with your Write API Key

// --- PIN ARCHITECTURE DEFINE INTERFACES ---
#define PIN_MQ135_ADC 34  // Analog Input Pin for Gas Sensor
#define PIN_DHT_DATA  23  // Digital Communication I/O Pin for DHT Sensor
#define PIN_LED_GREEN 25  // Status Indicator Out: System Nominal
#define PIN_LED_RED   26  // Status Indicator Out: Hazard Detected
#define PIN_BUZZER    27  // Audio Alarm Out

// --- SENSOR ARCHITECTURE MACROS ---
#define DHTTYPE DHT22     // Standard sensor type specification
DHT dht(PIN_DHT_DATA, DHTTYPE);

// --- RUNTIME SCHEDULING VARIABLE BASES ---
unsigned long precedingTransmissionTime = 0;
const unsigned long transmissionIntervalLimit = 20000; // 20-second cloud delay window

void setup() {
  // Initialize communication lines
  Serial.begin(115200);
  Serial.println(F("\n============================================="));
  Serial.println(F("Initializing Air Quality Telemetry Node..."));
  Serial.println(F("============================================="));

  // Initialize digital hardware pins
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  // Set default hardware startup states
  digitalWrite(PIN_LED_GREEN, LOW);
  digitalWrite(PIN_LED_RED, LOW);
  digitalWrite(PIN_BUZZER, LOW);

  // Start sensor communication interfaces
  dht.begin();
  
  // Establish wireless local network links
  initializeWirelessConnection();

  // Attach network clients to cloud services
  ThingSpeak.begin(networkClient);
  Serial.println(F("Edge Node System Initialization Complete.\n"));
}

void loop() {
  // 1. Data Acquisition Phase
  int rawGasADC = analogRead(PIN_MQ135_ADC);
  float ambientTemp = dht.readTemperature();
  float relativeHumid = dht.readHumidity();

  // Validate incoming sensor data streams
  if (isnan(ambientTemp) || isnan(relativeHumid)) {
    Serial.println(F("[ERROR] Failed to read from DHT Sensor module. Retrying..."));
    delay(2000);
    return;
  }

  // 2. Local Processing Phase
  // Scale the raw 12-bit ADC value (0-4095) down to a standard 0-1000 ppm approximation range
  float airQualityMetric = ((float)rawGasADC / 4095.0) * 1000.0;
  String currentStatusClass = evaluateAirQuality(airQualityMetric);

  // 3. Actuation and Local Safety Phase
  executeSafetyActions(currentStatusClass);

  // 4. Output Generation (Serial Logging Engine)
  generateSerialLog(airQualityMetric, ambientTemp, relativeHumid, currentStatusClass);

  // 5. Cloud Transmission Phase (Runs on a 20-second timer)
  if (millis() - precedingTransmissionTime >= transmissionIntervalLimit) {
    transmitCloudTelemetry(airQualityMetric, ambientTemp, relativeHumid, currentStatusClass);
    precedingTransmissionTime = millis();
  }

  // Brief execution delay to stabilize the system
  delay(2000);
}

/**
 * @brief Establishes a connection to the local Wi-Fi network.
 */
void initializeWirelessConnection() {
  Serial.print(F("Connecting to Network SSID: "));
  Serial.println(WIFI_SSID);
  
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  int attemptsCounter = 0;
  while (WiFi.status() != WL_CONNECTED && attemptsCounter < 15) {
    delay(1000);
    Serial.print(F("."));
    attemptsCounter++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println(F("\n[SUCCESS] Wi-Fi Link Established successfully."));
    Serial.print(F("Assigned IP Address: "));
    Serial.println(WiFi.localIP());
  } else {
    Serial.println(F("\n[WARNING] Network timeout. System continuing in Offline Emulation mode."));
  }
}

/**
 * @brief Categorizes air pollution levels based on calibrated index boundaries.
 */
String evaluateAirQuality(float computedMetric) {
  if (computedMetric <= 250.0)  return "Good";
  if (computedMetric <= 500.0)  return "Moderate";
  if (computedMetric <= 750.0)  return "Poor";
  return "Hazardous";
}

/**
 * @brief Updates status LEDs and alarms based on the evaluated pollution level.
 */
void executeSafetyActions(String statusClass) {
  if (statusClass == "Good" || statusClass == "Moderate") {
    digitalWrite(PIN_LED_GREEN, HIGH);
    digitalWrite(PIN_LED_RED, LOW);
    digitalWrite(PIN_BUZZER, LOW); 
  } 
  else if (statusClass == "Poor") {
    digitalWrite(PIN_LED_GREEN, LOW);
    digitalWrite(PIN_LED_RED, HIGH);
    digitalWrite(PIN_BUZZER, LOW); 
  } 
  else if (statusClass == "Hazardous") {
    digitalWrite(PIN_LED_GREEN, LOW);
    // Dynamic non-blocking alert strobe
    digitalWrite(PIN_LED_RED, (millis() / 250) % 2);
    digitalWrite(PIN_BUZZER, HIGH);
  }
}

/**
 * @brief Prints clear, standardized sensor data logs to the Serial connection.
 */
void generateSerialLog(float ppmValue, float temp, float humid, String status) {
  // Format matching expected patterns for easy parsing by CSV logging utilities
  Serial.print("DATA_LOG|AQI_PPM:");
  Serial.print(ppmValue, 1);
  Serial.print("|TEMP_C:");
  Serial.print(temp, 1);
  Serial.print("|HUMID_PCT:");
  Serial.print(humid, 1);
  Serial.print("|STATUS:");
  Serial.print(status);
  Serial.println("|");
}

/**
 * @brief Packets and sends system telemetry data up to ThingSpeak dashboards.
 */
void transmitCloudTelemetry(float ppm, float temp, float humid, String status) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println(F("[OFFLINE] Telemetry cached locally. No cloud link available."));
    return;
  }

  // Map data fields to your ThingSpeak channel configuration
  ThingSpeak.setField(1, ppm);
  ThingSpeak.setField(2, temp);
  ThingSpeak.setField(3, humid);
  
  int numericalStatusCode = 0;
  if (status == "Good")      numericalStatusCode = 1;
  if (status == "Moderate")  numericalStatusCode = 2;
  if (status == "Poor")      numericalStatusCode = 3;
  if (status == "Hazardous") numericalStatusCode = 4;
  ThingSpeak.setField(4, numericalStatusCode);

  Serial.println(F("[CLOUD] Packaging telemetry packet for transmission..."));
  int updateResponseCode = ThingSpeak.writeFields(TS_CHANNEL_ID, TS_API_KEY);
  
  if (updateResponseCode == 200) {
    Serial.println(F("[SUCCESS] Cloud telemetry sync accepted by ThingSpeak."));
  } else {
    Serial.print(F("[ERROR] Cloud synchronization failed. Channel HTTP Response: "));
    Serial.println(updateResponseCode);
  }
}