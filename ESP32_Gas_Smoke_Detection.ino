
#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi Access Point
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// GPIO configuration
const int MQ2_PIN = 34;
const int LED_PIN = 18;
const int BUZZER_PIN = 19;

// Calibration settings
// These are starting values only.
// Calibrate using your actual sensor readings.
const int GAS_THRESHOLD = 1800;
const int HYSTERESIS = 100;

// Change to false if your module's
// readings decrease when gas concentration rises.
const bool HIGHER_VALUE_MEANS_ALERT = true;

WebServer server(80);

int gasValue = 0;
bool gasAlert = false;

unsigned long lastReadTime = 0;
const unsigned long readInterval = 500;

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics Gas Monitor</title>
<style>
body {
  font-family: Arial, sans-serif;
  background: #eef3f8;
  text-align: center;
  padding: 18px;
}
.card {
  max-width: 420px;
  margin: auto;
  background: white;
  padding: 24px;
  border-radius: 16px;
  box-shadow: 0 3px 14px #0002;
}
h2 { color: #173765; }
.value {
  font-size: 42px;
  font-weight: bold;
  color: #0878bd;
  margin: 18px;
}
.status {
  font-size: 23px;
  font-weight: bold;
  margin: 18px;
}
.safe { color: green; }
.alert { color: red; }
.small { color: #666; font-size: 13px; }
.bar {
  height: 14px;
  background: #ddd;
  border-radius: 10px;
  overflow: hidden;
}
#level {
  height: 14px;
  width: 0%;
  background: #0878bd;
}
</style>
</head>
<body>
<div class="card">
  <h2>Rajan Robotics</h2>
  <h3>Gas & Smoke Monitor</h3>
  <hr>

  <p>Analog Sensor Reading</p>
  <div class="value" id="reading">----</div>

  <div class="bar">
    <div id="level"></div>
  </div>

  <div id="status" class="status">
    Connecting...
  </div>

  <p class="small">
    ESP32 Wi-Fi Dashboard<br>
    No Internet Required
  </p>
  <p class="small">
    Educational prototype only – not a certified safety alarm.
  </p>
</div>

<script>
async function updateData() {
  try {
    const response = await fetch('/data');
    const data = await response.json();

    document.getElementById('reading').textContent =
      data.value;

    const status = document.getElementById('status');

    if (data.alert) {
      status.textContent = 'GAS / SMOKE ALERT';
      status.className = 'status alert';
    } else {
      status.textContent = 'NORMAL';
      status.className = 'status safe';
    }

    document.getElementById('level').style.width =
      (data.value / 4095 * 100) + '%';

  } catch (error) {
    document.getElementById('status').textContent =
      'Connection lost';
  }
}

setInterval(updateData, 1000);
updateData();
</script>
</body>
</html>
)rawliteral";

// Average ADC readings
int readGasSensor() {
  long total = 0;

  for (int i = 0; i < 10; i++) {
    total += analogRead(MQ2_PIN);
    delay(5);
  }

  return total / 10;
}

// Determine whether the threshold is crossed
bool checkGasAlert(int value) {
  if (HIGHER_VALUE_MEANS_ALERT) {
    if (!gasAlert && value >= GAS_THRESHOLD) {
      gasAlert = true;
    }
    else if (gasAlert &&
             value < GAS_THRESHOLD - HYSTERESIS) {
      gasAlert = false;
    }
  } else {
    if (!gasAlert && value <= GAS_THRESHOLD) {
      gasAlert = true;
    }
    else if (gasAlert &&
             value > GAS_THRESHOLD + HYSTERESIS) {
      gasAlert = false;
    }
  }

  return gasAlert;
}

void updateSensor() {
  gasValue = readGasSensor();

  checkGasAlert(gasValue);

  digitalWrite(LED_PIN, gasAlert ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, gasAlert ? HIGH : LOW);

  Serial.print("MQ-2 ADC: ");
  Serial.print(gasValue);
  Serial.print(" | Status: ");
  Serial.println(gasAlert ? "ALERT" : "NORMAL");
}

void handleRoot() {
  server.send(200, "text/html", webpage);
}

void handleData() {
  String json = "{";
  json += "\"value\":" + String(gasValue) + ",";
  json += "\"alert\":";
  json += gasAlert ? "true" : "false";
  json += "}";

  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);

  pinMode(MQ2_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  analogReadResolution(12);
  analogSetPinAttenuation(MQ2_PIN, ADC_11db);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("MQ-2 sensor warming up...");

  // Initial stabilization period.
  // First-time sensor conditioning requires
  // a much longer period; see README.
  delay(60000);

  updateSensor();

  WiFi.softAP(ssid, password);

  Serial.println("Wi-Fi Access Point Started");
  Serial.print("SSID: ");
  Serial.println(ssid);
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();

  Serial.println("Web server started");
}

void loop() {
  server.handleClient();

  if (millis() - lastReadTime >= readInterval) {
    lastReadTime = millis();
    updateSensor();
  }
}
