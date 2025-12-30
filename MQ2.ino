#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <ArduinoJson.h>

const char* ssid = "YOUR_WIFI_SSID"; // Replace with your WiFi SSID
const char* password = "YOUR_WIFI_PASSWORD"; // Replace with your WiFi password

WebServer server(80);

bool powerState = true;

int mq2Pin = 34; // Analog pin for MQ2 sensor

int readMQ2() {
  return analogRead(mq2Pin);
}

void handleSensorData() {
  if (!powerState) {
    DynamicJsonDocument doc(128);
    doc["error"] = "Device Off";
    String output;
    serializeJson(doc, output);
    server.send(503, "application/json", output);
    return;
  }

  int gasValue = readMQ2();

  DynamicJsonDocument doc(128);

  if (gasValue < 0) {
    doc["error"] = "Sensor read error";
    String output;
    serializeJson(doc, output);
    server.send(500, "application/json", output);
  } else {
    doc["gasValue"] = gasValue;
    String output;
    serializeJson(doc, output);
    server.send(200, "application/json", output);
  }
  delay(2000);
}

void handlePowerToggle() {
  powerState = !powerState;
  String response = "{\"power\": " + String(powerState ? "true" : "false") + "}";
  server.send(200, "application/json", response);
}

void handleRoot() {
  String html = R"rawliteral(
    <!DOCTYPE html>
    <html>
    <head>
      <meta name="viewport" content="width=device-width, initial-scale=1.0">
      <title>Gas Sensor Dashboard</title>
      <meta charset="UTF-8">
      <link rel="stylesheet" href="https://stackpath.bootstrapcdn.com/bootstrap/4.5.2/css/bootstrap.min.css">
      <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/5.15.1/css/all.min.css">
      <style>
        body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background-color: #f0f0f0; color: #333; margin: 0; padding: 0; transition: background-color 0.5s ease, color 0.5s ease; display: flex; flex-direction: column; align-items: center; }
        .dashboard { width: 90%; max-width: 600px; margin: 30px 0; padding: 30px; background-color: #e0e0e0; border-radius: 15px; box-shadow: 0 10px 20px rgba(0, 0, 0, 0.15); transition: background-color 0.5s ease; display: flex; flex-direction: column; align-items: center; }
        h1 { text-align: center; margin-bottom: 20px; color: #007bff; transition: color 0.5s ease; }
        .sensor-card { text-align: center; padding: 25px; border-radius: 12px; box-shadow: 0 4px 8px rgba(0, 0, 0, 0.1); transition: box-shadow 0.3s ease; background-color: #f9f9f9; width: 100%; margin-bottom: 20px; }
        .sensor-card:hover { box-shadow: 0 8px 16px rgba(0, 0, 0, 0.15); }
        .sensor-icon { font-size: 3em; margin-bottom: 15px; color: #007bff; transition: color 0.5s ease; }
        .sensor-value { font-size: 2em; font-weight: 600; color: #28a745; transition: color 0.5s ease; }
        .sensor-unit { font-size: 1em; color: #6c757d; transition: color 0.5s ease; }
        .toggle-button { display: block; width: 150px; margin: 15px auto; padding: 15px; border: none; border-radius: 10px; color: white; font-weight: 600; cursor: pointer; transition: background-color 0.3s ease, transform 0.2s; }
        .theme-toggle { background-color: #007bff; }
        .power-toggle.on { background-color: #28a745; }
        .power-toggle.off { background-color: #dc3545; }
        .toggle-button:hover { transform: scale(1.05); }
        .dark-mode { background-color: #1a1a1a; color: #d4d4d4; }
        .dark-mode .dashboard, .dark-mode .sensor-card { background-color: #252525; }
        .dark-mode .theme-toggle { background-color: #3498db; }
        .error-message { color: #dc3545; text-align: center; margin-top: 10px; }
        .dimmed { filter: brightness(0.6); }
        .disabled { pointer-events: none; opacity: 0.6; }
        @keyframes fadeIn { from { opacity: 0; } to { opacity: 1; } }
        .fade-in { animation: fadeIn 0.5s ease; }
        .color-scale {
          width: 100%;
          height: 25px;
          background: linear-gradient(to right, #00ff00, #ffff00, #ff8000, #ff0000);
          margin-bottom: 20px;
          border-radius: 12px;
          position: relative;
        }
        .color-scale-arrow {
          position: absolute;
          bottom: -18px;
          width: 0;
          height: 0;
          border-left: 12px solid transparent;
          border-right: 12px solid transparent;
          border-top: 18px solid black;
        }
        .color-scale-labels {
          display: flex;
          justify-content: space-between;
          margin-top: 8px;
          font-size: 0.9em;
          color: #6c757d;
          width: calc(100% + 10px);
          margin-left: -5px;
        }
        .color-scale-labels span {
          text-align: center;
          flex-grow: 1;
        }
        .controls {
          width: 100%;
          display: flex;
          justify-content: center;
          flex-wrap: wrap;
        }
      </style>
    </head>
    <body onload="loadTheme(); updateValues(); loadPowerState();">
      <div class="dashboard fade-in">
        <h1>Gas Sensor Dashboard</h1>
        <div class="color-scale">
          <div id="gasArrow" class="color-scale-arrow"></div>
        </div>
        <div class="color-scale-labels">
          <span>Low</span>
          <span>Medium</span>
          <span>High</span>
        </div>
        <div class="sensor-card">
          <i class="fas fa-fire sensor-icon"></i>
          <div id="gasValue" class="sensor-value">--</div>
          <span class="sensor-unit">PPM?</span>
          <p id="gasError" class="error-message"></p>
        </div>
        <div class="controls">
          <button id="themeButton" class="toggle-button theme-toggle" onclick="toggleTheme()">Toggle Theme</button>
          <button id="powerButton" class="toggle-button power-toggle" onclick="togglePower()"></button>
        </div>
      </div>
      <script>
        function toggleTheme() {
          if(!getPower()){return;}
          let body = document.body;
          let theme = body.classList.contains('dark-mode') ? 'light-mode' : 'dark-mode';
          body.className = theme;
          localStorage.setItem('theme', theme);
        }
        function loadTheme() {
          let savedTheme = localStorage.getItem('theme') || 'light-mode';
          document.body.className = savedTheme;
        }
        function togglePower() {
          fetch('/powerToggle')
            .then(response => response.json())
            .then(data => {
              updatePowerDisplay(data.power);
              localStorage.setItem('powerState', data.power);
              updateBodyDim();
              updateButtons();
            });
        }
        function updatePowerDisplay(power) {
          let button = document.getElementById('powerButton');
          button.textContent = power ? 'ON' : 'OFF';
          button.className = power ? 'toggle-button power-toggle on' : 'toggle-button power-toggle off';
        }
        function loadPowerState() {
          let savedPower = localStorage.getItem('powerState');
          let power = savedPower === 'true' || savedPower === null ? true : false;
          updatePowerDisplay(power);
          updateBodyDim();
          updateButtons();
        }
        function updateBodyDim() {
          let savedPower = localStorage.getItem('powerState');
          let power = savedPower === 'true' || savedPower === null ? true : false;
          document.body.classList.toggle('dimmed', !power);
        }
        function updateValues() {
          setInterval(() => {
            fetch('/sensorData')
              .then(response => response.json())
              .then(data => {
                if (data.error) {
                  console.error(data.error);
                  document.getElementById('gasValue').textContent = '--';
                  document.getElementById('gasError').textContent = data.error;
                } else {
                  document.getElementById('gasValue').textContent = data.gasValue;
                  document.getElementById('gasError').textContent = '';
                  updateGasArrow(data.gasValue);
                }
              })
              .catch(error => {
                console.error('Error fetching data:', error);
                document.getElementById('gasValue').textContent = '--';
                document.getElementById('gasError').textContent = 'Network Error';
              });
          }, 2000);
        }
        function updateButtons(){
          let power = getPower();
          document.getElementById('themeButton').classList.toggle('disabled', !power);
        }
        function getPower(){
          let savedPower = localStorage.getItem('powerState');
          return savedPower === 'true' || savedPower === null ? true : false;
        }
        function updateGasArrow(gasValue) {
          let position = (gasValue / 1023) * 100; // Assuming 10-bit ADC
          position = Math.max(0, Math.min(position, 100));
          document.getElementById('gasArrow').style.left = `calc(${position}% - 12px)`;
        }
      </script>
    </body>
    </html>
  )rawliteral";
  server.send(200, "text/html; charset=utf-8", html);
}

void setup(void) {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.println("");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  if (MDNS.begin("esp32")) {
    Serial.println("MDNS responder started");
  }
  server.on("/", handleRoot);
  server.on("/sensorData", handleSensorData);
  server.on("/powerToggle", handlePowerToggle);

  server.begin();
  Serial.println("HTTP server started");
}

void loop(void) {
  server.handleClient();
  delay(2);
}