#include <DHT.h>
#include <WiFi.h>


#define SENSOR_PIN 34
#define SECOND_SENSOR_PIN 35
#define DHT_PIN 4
#define DHT_TYPE DHT22

const char* ssid = "Wokwi-GUEST";
const char* password = "";

DHT dht(DHT_PIN, DHT_TYPE);

const int VOLTAGE_WARNING_THRESHOLD = 2500;
const int VOLTAGE_CRITICAL_THRESHOLD = 3500;

const int POWER_LOSS_THRESHOLD = 100;

const int CURRENT_WARNING_THRESHOLD = 2000;
const int CURRENT_CRITICAL_THRESHOLD = 3000;

const int OVERLOAD_WARNING_THRESHOLD = 2000;
const int OVERLOAD_CRITICAL_THRESHOLD = 3000;

const float TEMP_WARNING_THRESHOLD = 40.0;
const float TEMP_CRITICAL_THRESHOLD = 60.0;

String previousStatus = "";
String previousPowerStatus = "";

// FAULT LOGGING
String faultLogs[10];
int faultLogCount = 0;


// ======================================
// 4. SYSTEM INITIALIZATION
// ======================================

void setup() {

  Serial.begin(115200);

    WiFi.begin(ssid, password);

  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("PULSEGRID WI-FI CONNECTED");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  
  dht.begin();

  pinMode(SENSOR_PIN, INPUT);
  pinMode(SECOND_SENSOR_PIN, INPUT);

  Serial.println("PULSEGRID SYSTEM STARTING...");
  Serial.println("PULSEGRID SENSOR INITIALIZED");

}


// ======================================
// 5. MAIN MONITORING LOOP
// ======================================

void loop() {

  // Read sensor values
  int sensorValue = analogRead(SENSOR_PIN);
  int secondSensorValue = analogRead(SECOND_SENSOR_PIN);
  float temperature = dht.readTemperature();

  String currentStatus = "";
  String voltageStatus = "";
  String temperatureStatus = "";
  String overloadStatus = "";
  String systemStatus = "";
  String powerStatus = "";


  // Determine power availability

  if (sensorValue <= POWER_LOSS_THRESHOLD) {
    powerStatus = "INTERRUPTED";
  }
  else {
    powerStatus = "AVAILABLE";
  }


  // ======================================
  // DETERMINE VOLTAGE STATUS
  // ======================================

  if (sensorValue >= VOLTAGE_CRITICAL_THRESHOLD) {
    voltageStatus = "CRITICAL";
  }
  else if (sensorValue >= VOLTAGE_WARNING_THRESHOLD) {
    voltageStatus = "WARNING";
  }
  else {
    voltageStatus = "NORMAL";
  }


  // ======================================
  // 7. DETERMINE CURRENT STATUS
  // ======================================

  if (secondSensorValue >= CURRENT_CRITICAL_THRESHOLD) {
    currentStatus = "CRITICAL";
  }
  else if (secondSensorValue >= CURRENT_WARNING_THRESHOLD) {
    currentStatus = "WARNING";
  }
  else {
    currentStatus = "NORMAL";
  }


  // ======================================
  // DETERMINE OVERLOAD STATUS
  // ======================================

  if (secondSensorValue >= OVERLOAD_CRITICAL_THRESHOLD) {
    overloadStatus = "CRITICAL";
  }
  else if (secondSensorValue >= OVERLOAD_WARNING_THRESHOLD) {
    overloadStatus = "APPROACHING LIMIT";
  }
  else {
    overloadStatus = "NORMAL";
  }


  // ======================================
  // DETERMINE TEMPERATURE STATUS
  // ======================================

  if (temperature >= TEMP_CRITICAL_THRESHOLD) {
    temperatureStatus = "CRITICAL";
  }
  else if (temperature >= TEMP_WARNING_THRESHOLD) {
    temperatureStatus = "WARNING";
  }
  else {
    temperatureStatus = "NORMAL";
  }


  // ======================================
  // DETERMINE OVERALL SYSTEM STATUS
  // ======================================

  if (voltageStatus == "CRITICAL" ||
      currentStatus == "CRITICAL" ||
      temperatureStatus == "CRITICAL" ||
      overloadStatus == "CRITICAL" ||
      powerStatus == "INTERRUPTED") {

    systemStatus = "CRITICAL";
  }
  else if (voltageStatus == "WARNING" ||
           currentStatus == "WARNING" ||
           temperatureStatus == "WARNING" ||
           overloadStatus == "APPROACHING LIMIT") {

    systemStatus = "WARNING";
  }
  else {
    systemStatus = "NORMAL";
  }


  // Detect power status changes

  if (powerStatus != previousPowerStatus) {

    if (powerStatus == "INTERRUPTED") {
      Serial.println("PULSEGRID POWER INTERRUPTION DETECTED");
    }
    else if (powerStatus == "AVAILABLE" &&
             previousPowerStatus == "INTERRUPTED") {

      Serial.println("PULSEGRID POWER RESTORED");
    }

    previousPowerStatus = powerStatus;
  }


  // Detect system status changes

  if (systemStatus != previousStatus) {

    Serial.println("Monitoring Node: NODE-01");

    if (systemStatus == "CRITICAL") {

      Serial.println("PULSEGRID CRITICAL ALERT");
      Serial.println("Severity: HIGH");
      Serial.println("Administrator Attention Required");

    }
    else if (systemStatus == "WARNING") {

      Serial.println("PULSEGRID WARNING");
      Serial.println("Severity: MEDIUM");
      Serial.println("Monitor the Situation");

    }
    else {

      Serial.println("PULSEGRID SYSTEM NORMAL");
      Serial.println("Monitoring Conditions Restored");

    }


    Serial.println("================================");
    Serial.println("PULSEGRID STATUS CHANGE DETECTED");
    Serial.print("Previous Status: ");
    Serial.println(previousStatus);
    Serial.print("systemStatus: ");
    Serial.println(systemStatus);
    Serial.println("================================");

    previousStatus = systemStatus;

    diagnoseFault(systemStatus, voltageStatus, currentStatus,
                  temperatureStatus, overloadStatus, powerStatus);

  }


  // Display sensor readings

  Serial.print("Sensor 1 Reading (GPIO 34): ");
  Serial.println(sensorValue);

  Serial.print("Sensor 2 Reading (GPIO 35): ");
  Serial.println(secondSensorValue);

  Serial.print("Overload Status: ");
  Serial.println(overloadStatus);

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");


  delay(1000);

}


// ======================================
// FAULT LOGGING
// ======================================

void recordFault(String faultMessage) {

  if (faultLogCount < 10) {

    faultLogs[faultLogCount] = faultMessage;

    faultLogCount++;

    displayFaultLogs();

    Serial.println("FAULT SUCCESSFULLY RECORDED");

  }
  else {

    Serial.println("FAULT LOG IS FULL");

  }

}


// ======================================
// FAULT DIAGNOSIS
// ======================================

void diagnoseFault(String status, String voltageStatus,
                   String currentStatus, String temperatureStatus,
                   String overloadStatus, String powerStatus) {

  if (status == "CRITICAL") {

    Serial.println("PULSEGRID FAULT DIAGNOSIS");
    Serial.println("Severity: HIGH");

    if (powerStatus == "INTERRUPTED") {

      Serial.println("Fault: Unexpected Power Interruption");
      Serial.println("Action: Inspect the power supply.");

      recordFault("Unexpected Power Interruption");
    }

    if (voltageStatus == "CRITICAL") {

      Serial.println("Fault: Critical Voltage Level");
      Serial.println("Action: Inspect the voltage supply.");

      recordFault("Critical Voltage Level");
    }

    if (currentStatus == "CRITICAL") {

      Serial.println("Fault: Critical Current Level");
      Serial.println("Action: Inspect the current load.");

      recordFault("Critical Current Level");
    }

    if (overloadStatus == "CRITICAL") {

      Serial.println("Fault: System Overload");
      Serial.println("Action: Reduce the connected load.");

      recordFault("System Overload");
    }

    if (temperatureStatus == "CRITICAL") {

      Serial.println("Fault: Excessive Temperature");
      Serial.println("Action: Inspect the system cooling.");

      recordFault("Excessive Temperature");
    }

  }

  else if (status == "WARNING") {

    Serial.println("PULSEGRID FAULT DIAGNOSIS");
    Serial.println("Severity: MEDIUM");

    if (voltageStatus == "WARNING") {

      Serial.println("Warning: Elevated Voltage Level");

      recordFault("Voltage Warning");
    }

    if (currentStatus == "WARNING") {

      Serial.println("Warning: Elevated Current Level");

      recordFault("Current Warning");
    }

    if (overloadStatus == "APPROACHING LIMIT") {

      Serial.println("Warning: Load Approaching Overload Limit");

      recordFault("Overload Warning");
    }

    if (temperatureStatus == "WARNING") {

      Serial.println("Warning: Elevated Temperature");

      recordFault("Temperature Warning");
    }

    Serial.println("Recommended Action: Monitor the situation.");

  }

}


// ======================================
// FAULT DISPLAY
// ======================================

void displayFaultLogs() {

  Serial.println("================================");
  Serial.println("PULSEGRID FAULT HISTORY");

  if (faultLogCount == 0) {

    Serial.println("No faults recorded.");

  }
  else {

    for (int i = 0; i < faultLogCount; i++) {

      Serial.print("Fault ");
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.println(faultLogs[i]);

    }

  }

  Serial.print("Total Recorded Faults: ");
  Serial.println(faultLogCount);

  Serial.println("================================");

}