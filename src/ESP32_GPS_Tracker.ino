/*
 * ESP32 GPS Tracker - Complete System
 * 
 * Features:
 * - GPS location tracking (NEO-6M or similar)
 * - WiFi connectivity
 * - Real-time web interface
 * - Data logging to SD card
 * - OLED display support
 * - Battery monitoring
 * - Geofencing alerts
 * - Historical tracking
 * 
 * Hardware Required:
 * - ESP32 Development Board
 * - GPS Module (NEO-6M or compatible)
 * - Optional: OLED Display (128x64)
 * - Optional: SD Card Module
 * - Optional: Battery with voltage divider
 * 
 * Connections:
 * GPS Module:
 *   - GPS TX -> ESP32 RX2 (GPIO 16)
 *   - GPS RX -> ESP32 TX2 (GPIO 17)
 *   - VCC -> 3.3V
 *   - GND -> GND
 * 
 * OLED Display (I2C):
 *   - SDA -> GPIO 21
 *   - SCL -> GPIO 22
 *   - VCC -> 3.3V
 *   - GND -> GND
 * 
 * SD Card Module (SPI):
 *   - CS -> GPIO 5
 *   - MOSI -> GPIO 23
 *   - MISO -> GPIO 19
 *   - SCK -> GPIO 18
 *   - VCC -> 3.3V
 *   - GND -> GND
 * 
 * Battery Monitor:
 *   - Battery + -> Voltage Divider -> GPIO 34 (ADC)
 *   - Use 100K + 100K resistor divider for ~7.4V battery
 */

#include <WiFi.h>
#include <WebServer.h>
#include <TinyGPS++.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SD.h>
#include <SPI.h>
#include <SPIFFS.h>
#include <ArduinoJson.h>

// ==========================================
// CONFIGURATION
// ==========================================

// WiFi Configuration
const char* WIFI_SSID = "YourWiFiSSID";        // Change this
const char* WIFI_PASSWORD = "YourWiFiPassword"; // Change this

// Access Point Configuration (if WiFi fails)
const char* AP_SSID = "ESP32-GPS-Tracker";
const char* AP_PASSWORD = "gps123456";

// GPS Configuration
#define GPS_BAUD 9600
#define GPS_RX_PIN 16
#define GPS_TX_PIN 17

// Display Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// SD Card Configuration
#define SD_CS_PIN 5

// Battery Monitoring
#define BATTERY_PIN 34
#define BATTERY_SAMPLES 10

// Update Intervals (milliseconds)
#define GPS_UPDATE_INTERVAL 1000      // 1 second
#define DISPLAY_UPDATE_INTERVAL 2000  // 2 seconds
#define LOG_INTERVAL 10000            // 10 seconds
#define WEB_UPDATE_INTERVAL 5000      // 5 seconds

// Geofence Configuration
#define GEOFENCE_ENABLED false
#define GEOFENCE_LAT 37.7749  // San Francisco (example)
#define GEOFENCE_LON -122.4194
#define GEOFENCE_RADIUS 1000  // meters

// ==========================================
// HARDWARE OBJECTS
// ==========================================

TinyGPSPlus gps;
HardwareSerial GPS_Serial(2);  // Use UART2

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

WebServer server(80);

// ==========================================
// GLOBAL VARIABLES
// ==========================================

// GPS Data
struct GPSData {
  double latitude;
  double longitude;
  double altitude;
  double speed;
  int satellites;
  String dateTime;
  bool isValid;
  unsigned long lastUpdate;
} currentGPS;

// System Status
struct SystemStatus {
  bool wifiConnected;
  bool gpsFixed;
  bool sdCardAvailable;
  bool displayAvailable;
  float batteryVoltage;
  int batteryPercent;
  unsigned long uptime;
  int totalPoints;
  bool geofenceAlert;
} systemStatus;

// Timing Variables
unsigned long lastGPSUpdate = 0;
unsigned long lastDisplayUpdate = 0;
unsigned long lastLogUpdate = 0;
unsigned long lastWebUpdate = 0;

// Tracking History (last 100 points in memory)
const int MAX_HISTORY = 100;
struct TrackPoint {
  double lat;
  double lon;
  unsigned long timestamp;
};
TrackPoint trackHistory[MAX_HISTORY];
int historyIndex = 0;
int historyCount = 0;

// ==========================================
// SETUP
// ==========================================

void setup() {
  Serial.begin(115200);
  Serial.println("\n\n=================================");
  Serial.println("ESP32 GPS Tracker Starting...");
  Serial.println("=================================\n");

  // Initialize status
  systemStatus.wifiConnected = false;
  systemStatus.gpsFixed = false;
  systemStatus.sdCardAvailable = false;
  systemStatus.displayAvailable = false;
  systemStatus.batteryPercent = 0;
  systemStatus.totalPoints = 0;
  systemStatus.geofenceAlert = false;

  // Initialize GPS
  initGPS();
  
  // Initialize Display
  initDisplay();
  
  // Initialize SD Card
  initSDCard();
  
  // Initialize WiFi
  initWiFi();
  
  // Initialize Web Server
  initWebServer();
  
  // Initialize SPIFFS (for web files)
  initSPIFFS();

  Serial.println("\n=================================");
  Serial.println("Initialization Complete!");
  Serial.println("=================================\n");
  
  displayStatus("System Ready", "Waiting for GPS...");
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {
  // Update GPS data
  updateGPS();
  
  // Update display
  if (millis() - lastDisplayUpdate >= DISPLAY_UPDATE_INTERVAL) {
    updateDisplay();
    lastDisplayUpdate = millis();
  }
  
  // Log data to SD card
  if (millis() - lastLogUpdate >= LOG_INTERVAL) {
    logToSDCard();
    lastLogUpdate = millis();
  }
  
  // Handle web server requests
  server.handleClient();
  
  // Check geofence
  if (GEOFENCE_ENABLED && currentGPS.isValid) {
    checkGeofence();
  }
  
  // Update battery status
  updateBattery();
  
  // Update system uptime
  systemStatus.uptime = millis();
  
  // Small delay to prevent watchdog timer issues
  delay(10);
}

// ==========================================
// GPS FUNCTIONS
// ==========================================

void initGPS() {
  Serial.println("Initializing GPS...");
  GPS_Serial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
  delay(100);
  Serial.println("GPS initialized on UART2");
}

void updateGPS() {
  while (GPS_Serial.available() > 0) {
    char c = GPS_Serial.read();
    gps.encode(c);
    
    if (gps.location.isUpdated()) {
      currentGPS.latitude = gps.location.lat();
      currentGPS.longitude = gps.location.lng();
      currentGPS.altitude = gps.altitude.meters();
      currentGPS.speed = gps.speed.kmph();
      currentGPS.satellites = gps.satellites.value();
      currentGPS.isValid = gps.location.isValid();
      currentGPS.lastUpdate = millis();
      
      // Update date/time
      if (gps.date.isValid() && gps.time.isValid()) {
        char dateTime[30];
        sprintf(dateTime, "%04d-%02d-%02d %02d:%02d:%02d",
                gps.date.year(), gps.date.month(), gps.date.day(),
                gps.time.hour(), gps.time.minute(), gps.time.second());
        currentGPS.dateTime = String(dateTime);
      }
      
      systemStatus.gpsFixed = currentGPS.isValid;
      
      // Add to history
      addToHistory(currentGPS.latitude, currentGPS.longitude);
      
      // Debug print
      if (millis() - lastGPSUpdate >= GPS_UPDATE_INTERVAL) {
        printGPSData();
        lastGPSUpdate = millis();
      }
    }
  }
}

void printGPSData() {
  Serial.println("--- GPS Data ---");
  Serial.printf("Location: %.6f, %.6f\n", currentGPS.latitude, currentGPS.longitude);
  Serial.printf("Altitude: %.2f m\n", currentGPS.altitude);
  Serial.printf("Speed: %.2f km/h\n", currentGPS.speed);
  Serial.printf("Satellites: %d\n", currentGPS.satellites);
  Serial.printf("Valid: %s\n", currentGPS.isValid ? "Yes" : "No");
  Serial.println("----------------\n");
}

void addToHistory(double lat, double lon) {
  trackHistory[historyIndex].lat = lat;
  trackHistory[historyIndex].lon = lon;
  trackHistory[historyIndex].timestamp = millis();
  
  historyIndex = (historyIndex + 1) % MAX_HISTORY;
  if (historyCount < MAX_HISTORY) {
    historyCount++;
  }
  systemStatus.totalPoints++;
}

// ==========================================
// DISPLAY FUNCTIONS
// ==========================================

void initDisplay() {
  Serial.println("Initializing OLED display...");
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("SSD1306 allocation failed");
    systemStatus.displayAvailable = false;
    return;
  }
  
  systemStatus.displayAvailable = true;
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("GPS Tracker");
  display.println("Initializing...");
  display.display();
  
  Serial.println("Display initialized");
}

void updateDisplay() {
  if (!systemStatus.displayAvailable) return;
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  
  // Title
  display.println("ESP32 GPS Tracker");
  display.println("------------------");
  
  // GPS Status
  if (currentGPS.isValid) {
    display.printf("Lat: %.5f\n", currentGPS.latitude);
    display.printf("Lon: %.5f\n", currentGPS.longitude);
    display.printf("Sats: %d  Spd:%.1fkm/h\n", 
                   currentGPS.satellites, currentGPS.speed);
  } else {
    display.println("GPS: Searching...");
    display.printf("Satellites: %d\n", currentGPS.satellites);
  }
  
  // System Status
  display.printf("WiFi: %s\n", systemStatus.wifiConnected ? "OK" : "NO");
  display.printf("Bat: %d%%  Pts:%d\n", 
                 systemStatus.batteryPercent, systemStatus.totalPoints);
  
  display.display();
}

void displayStatus(String line1, String line2) {
  if (!systemStatus.displayAvailable) return;
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 20);
  display.println(line1);
  display.setCursor(0, 35);
  display.println(line2);
  display.display();
}

// ==========================================
// SD CARD FUNCTIONS
// ==========================================

void initSDCard() {
  Serial.println("Initializing SD card...");
  
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("SD Card initialization failed!");
    systemStatus.sdCardAvailable = false;
    return;
  }
  
  systemStatus.sdCardAvailable = true;
  Serial.println("SD Card initialized");
  
  // Create log file header if new
  if (!SD.exists("/gps_log.csv")) {
    File logFile = SD.open("/gps_log.csv", FILE_WRITE);
    if (logFile) {
      logFile.println("Timestamp,Latitude,Longitude,Altitude,Speed,Satellites");
      logFile.close();
      Serial.println("Created new log file");
    }
  }
}

void logToSDCard() {
  if (!systemStatus.sdCardAvailable || !currentGPS.isValid) {
    return;
  }
  
  File logFile = SD.open("/gps_log.csv", FILE_APPEND);
  if (!logFile) {
    Serial.println("Failed to open log file");
    return;
  }
  
  logFile.printf("%s,%.6f,%.6f,%.2f,%.2f,%d\n",
                 currentGPS.dateTime.c_str(),
                 currentGPS.latitude,
                 currentGPS.longitude,
                 currentGPS.altitude,
                 currentGPS.speed,
                 currentGPS.satellites);
  
  logFile.close();
  Serial.println("Logged to SD card");
}

// ==========================================
// WIFI FUNCTIONS
// ==========================================

void initWiFi() {
  Serial.println("Connecting to WiFi...");
  Serial.printf("SSID: %s\n", WIFI_SSID);
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    systemStatus.wifiConnected = true;
    Serial.println("\nWiFi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nWiFi connection failed. Starting Access Point...");
    startAccessPoint();
  }
}

void startAccessPoint() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);
  
  systemStatus.wifiConnected = true;
}

// ==========================================
// WEB SERVER FUNCTIONS
// ==========================================

void initWebServer() {
  Serial.println("Starting web server...");
  
  // Serve main page
  server.on("/", HTTP_GET, handleRoot);
  
  // API endpoints
  server.on("/api/gps", HTTP_GET, handleAPIGPS);
  server.on("/api/status", HTTP_GET, handleAPIStatus);
  server.on("/api/history", HTTP_GET, handleAPIHistory);
  server.on("/api/download", HTTP_GET, handleDownloadLog);
  
  // Start server
  server.begin();
  Serial.println("Web server started");
}

void handleRoot() {
  String html = getWebPage();
  server.send(200, "text/html", html);
}

void handleAPIGPS() {
  StaticJsonDocument<200> doc;
  
  doc["latitude"] = currentGPS.latitude;
  doc["longitude"] = currentGPS.longitude;
  doc["altitude"] = currentGPS.altitude;
  doc["speed"] = currentGPS.speed;
  doc["satellites"] = currentGPS.satellites;
  doc["dateTime"] = currentGPS.dateTime;
  doc["isValid"] = currentGPS.isValid;
  
  String json;
  serializeJson(doc, json);
  
  server.send(200, "application/json", json);
}

void handleAPIStatus() {
  StaticJsonDocument<300> doc;
  
  doc["wifiConnected"] = systemStatus.wifiConnected;
  doc["gpsFixed"] = systemStatus.gpsFixed;
  doc["sdCardAvailable"] = systemStatus.sdCardAvailable;
  doc["displayAvailable"] = systemStatus.displayAvailable;
  doc["batteryPercent"] = systemStatus.batteryPercent;
  doc["batteryVoltage"] = systemStatus.batteryVoltage;
  doc["uptime"] = systemStatus.uptime;
  doc["totalPoints"] = systemStatus.totalPoints;
  doc["geofenceAlert"] = systemStatus.geofenceAlert;
  
  String json;
  serializeJson(doc, json);
  
  server.send(200, "application/json", json);
}

void handleAPIHistory() {
  DynamicJsonDocument doc(8192);
  JsonArray array = doc.to<JsonArray>();
  
  for (int i = 0; i < historyCount; i++) {
    JsonObject point = array.createNestedObject();
    point["lat"] = trackHistory[i].lat;
    point["lon"] = trackHistory[i].lon;
    point["timestamp"] = trackHistory[i].timestamp;
  }
  
  String json;
  serializeJson(doc, json);
  
  server.send(200, "application/json", json);
}

void handleDownloadLog() {
  if (!systemStatus.sdCardAvailable) {
    server.send(404, "text/plain", "SD card not available");
    return;
  }
  
  File logFile = SD.open("/gps_log.csv", FILE_READ);
  if (!logFile) {
    server.send(404, "text/plain", "Log file not found");
    return;
  }
  
  server.streamFile(logFile, "text/csv");
  logFile.close();
}

// ==========================================
// BATTERY MONITORING
// ==========================================

void updateBattery() {
  long sum = 0;
  for (int i = 0; i < BATTERY_SAMPLES; i++) {
    sum += analogRead(BATTERY_PIN);
    delay(1);
  }
  
  float adcValue = sum / BATTERY_SAMPLES;
  
  // Convert ADC to voltage (assuming 100K+100K divider for ~7.4V battery)
  // ESP32 ADC: 0-4095 for 0-3.3V
  // With divider: battery voltage = (adcValue / 4095) * 3.3 * 2
  systemStatus.batteryVoltage = (adcValue / 4095.0) * 3.3 * 2.0;
  
  // Calculate percentage (for 7.4V LiPo: 8.4V full, 6.0V empty)
  float maxVoltage = 8.4;
  float minVoltage = 6.0;
  systemStatus.batteryPercent = ((systemStatus.batteryVoltage - minVoltage) / (maxVoltage - minVoltage)) * 100;
  systemStatus.batteryPercent = constrain(systemStatus.batteryPercent, 0, 100);
}

// ==========================================
// GEOFENCE FUNCTIONS
// ==========================================

void checkGeofence() {
  double distance = TinyGPSPlus::distanceBetween(
    currentGPS.latitude,
    currentGPS.longitude,
    GEOFENCE_LAT,
    GEOFENCE_LON
  );
  
  if (distance > GEOFENCE_RADIUS) {
    if (!systemStatus.geofenceAlert) {
      systemStatus.geofenceAlert = true;
      Serial.println("⚠️ GEOFENCE ALERT! Device outside boundary!");
      // You can add more alert actions here (email, SMS, etc.)
    }
  } else {
    systemStatus.geofenceAlert = false;
  }
}

// ==========================================
// SPIFFS FUNCTIONS
// ==========================================

void initSPIFFS() {
  if (!SPIFFS.begin(true)) {
    Serial.println("SPIFFS initialization failed");
    return;
  }
  Serial.println("SPIFFS initialized");
}

// ==========================================
// WEB PAGE HTML
// ==========================================

String getWebPage() {
  return R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 GPS Tracker</title>
    <link rel="stylesheet" href="https://unpkg.com/leaflet@1.9.4/dist/leaflet.css" />
    <script src="https://unpkg.com/leaflet@1.9.4/dist/leaflet.js"></script>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: Arial, sans-serif;
            background: #f0f0f0;
        }
        .header {
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: white;
            padding: 20px;
            text-align: center;
            box-shadow: 0 2px 10px rgba(0,0,0,0.1);
        }
        .container {
            max-width: 1200px;
            margin: 20px auto;
            padding: 0 20px;
        }
        .stats-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(250px, 1fr));
            gap: 20px;
            margin-bottom: 20px;
        }
        .stat-card {
            background: white;
            padding: 20px;
            border-radius: 10px;
            box-shadow: 0 2px 10px rgba(0,0,0,0.1);
        }
        .stat-label {
            color: #666;
            font-size: 14px;
            margin-bottom: 5px;
        }
        .stat-value {
            font-size: 24px;
            font-weight: bold;
            color: #333;
        }
        .status-indicator {
            display: inline-block;
            width: 12px;
            height: 12px;
            border-radius: 50%;
            margin-right: 5px;
        }
        .status-ok { background: #4caf50; }
        .status-error { background: #f44336; }
        #map {
            height: 500px;
            border-radius: 10px;
            box-shadow: 0 2px 10px rgba(0,0,0,0.1);
        }
        .controls {
            background: white;
            padding: 20px;
            border-radius: 10px;
            margin-top: 20px;
            box-shadow: 0 2px 10px rgba(0,0,0,0.1);
        }
        button {
            background: #667eea;
            color: white;
            border: none;
            padding: 10px 20px;
            border-radius: 5px;
            cursor: pointer;
            font-size: 16px;
            margin-right: 10px;
        }
        button:hover {
            background: #764ba2;
        }
        .data-table {
            background: white;
            padding: 20px;
            border-radius: 10px;
            margin-top: 20px;
            box-shadow: 0 2px 10px rgba(0,0,0,0.1);
            overflow-x: auto;
        }
        table {
            width: 100%;
            border-collapse: collapse;
        }
        th, td {
            padding: 12px;
            text-align: left;
            border-bottom: 1px solid #ddd;
        }
        th {
            background: #f5f5f5;
            font-weight: bold;
        }
    </style>
</head>
<body>
    <div class="header">
        <h1>🛰️ ESP32 GPS Tracker</h1>
        <p>Real-time Location Monitoring System</p>
    </div>

    <div class="container">
        <div class="stats-grid">
            <div class="stat-card">
                <div class="stat-label">Latitude</div>
                <div class="stat-value" id="latitude">--</div>
            </div>
            <div class="stat-card">
                <div class="stat-label">Longitude</div>
                <div class="stat-value" id="longitude">--</div>
            </div>
            <div class="stat-card">
                <div class="stat-label">Speed</div>
                <div class="stat-value" id="speed">-- km/h</div>
            </div>
            <div class="stat-card">
                <div class="stat-label">Satellites</div>
                <div class="stat-value" id="satellites">--</div>
            </div>
            <div class="stat-card">
                <div class="stat-label">GPS Status</div>
                <div class="stat-value">
                    <span class="status-indicator" id="gps-status"></span>
                    <span id="gps-text">Searching...</span>
                </div>
            </div>
            <div class="stat-card">
                <div class="stat-label">Battery</div>
                <div class="stat-value" id="battery">--%</div>
            </div>
        </div>

        <div id="map"></div>

        <div class="controls">
            <button onclick="centerMap()">📍 Center on Device</button>
            <button onclick="toggleTracking()">🔄 <span id="track-btn">Start Tracking</span></button>
            <button onclick="downloadLog()">💾 Download Log</button>
            <button onclick="clearHistory()">🗑️ Clear History</button>
        </div>

        <div class="data-table">
            <h3>Recent Tracking Data</h3>
            <table>
                <thead>
                    <tr>
                        <th>Time</th>
                        <th>Latitude</th>
                        <th>Longitude</th>
                        <th>Speed</th>
                        <th>Satellites</th>
                    </tr>
                </thead>
                <tbody id="data-table-body">
                </tbody>
            </table>
        </div>
    </div>

    <script>
        let map;
        let currentMarker;
        let trackingLine;
        let isTracking = false;
        let trackPoints = [];

        // Initialize map
        function initMap() {
            map = L.map('map').setView([0, 0], 2);
            
            L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
                attribution: '© OpenStreetMap contributors'
            }).addTo(map);

            trackingLine = L.polyline([], {color: 'blue', weight: 3}).addTo(map);
        }

        // Update GPS data
        async function updateGPS() {
            try {
                const response = await fetch('/api/gps');
                const data = await response.json();

                document.getElementById('latitude').textContent = data.latitude.toFixed(6);
                document.getElementById('longitude').textContent = data.longitude.toFixed(6);
                document.getElementById('speed').textContent = data.speed.toFixed(1) + ' km/h';
                document.getElementById('satellites').textContent = data.satellites;

                const gpsStatus = document.getElementById('gps-status');
                const gpsText = document.getElementById('gps-text');
                
                if (data.isValid) {
                    gpsStatus.className = 'status-indicator status-ok';
                    gpsText.textContent = 'Fixed';

                    // Update marker
                    if (currentMarker) {
                        currentMarker.setLatLng([data.latitude, data.longitude]);
                    } else {
                        currentMarker = L.marker([data.latitude, data.longitude])
                            .addTo(map)
                            .bindPopup('Current Location');
                        map.setView([data.latitude, data.longitude], 15);
                    }

                    // Add to tracking if enabled
                    if (isTracking) {
                        trackPoints.push([data.latitude, data.longitude]);
                        trackingLine.setLatLngs(trackPoints);
                    }

                    // Add to table
                    addToTable(data);
                } else {
                    gpsStatus.className = 'status-indicator status-error';
                    gpsText.textContent = 'Searching...';
                }
            } catch (error) {
                console.error('Error fetching GPS data:', error);
            }
        }

        // Update system status
        async function updateStatus() {
            try {
                const response = await fetch('/api/status');
                const data = await response.json();

                document.getElementById('battery').textContent = 
                    data.batteryPercent + '% (' + data.batteryVoltage.toFixed(2) + 'V)';
            } catch (error) {
                console.error('Error fetching status:', error);
            }
        }

        // Add data to table
        function addToTable(data) {
            const tbody = document.getElementById('data-table-body');
            const row = tbody.insertRow(0);
            
            if (tbody.rows.length > 10) {
                tbody.deleteRow(10);
            }

            const now = new Date();
            row.innerHTML = `
                <td>${now.toLocaleTimeString()}</td>
                <td>${data.latitude.toFixed(6)}</td>
                <td>${data.longitude.toFixed(6)}</td>
                <td>${data.speed.toFixed(1)} km/h</td>
                <td>${data.satellites}</td>
            `;
        }

        // Center map on device
        function centerMap() {
            if (currentMarker) {
                map.setView(currentMarker.getLatLng(), 15);
            }
        }

        // Toggle tracking
        function toggleTracking() {
            isTracking = !isTracking;
            const btn = document.getElementById('track-btn');
            
            if (isTracking) {
                btn.textContent = 'Stop Tracking';
                trackPoints = [];
            } else {
                btn.textContent = 'Start Tracking';
            }
        }

        // Clear history
        function clearHistory() {
            trackPoints = [];
            trackingLine.setLatLngs([]);
            document.getElementById('data-table-body').innerHTML = '';
        }

        // Download log
        function downloadLog() {
            window.location.href = '/api/download';
        }

        // Initialize
        initMap();
        updateGPS();
        updateStatus();

        // Update intervals
        setInterval(updateGPS, 5000);   // Every 5 seconds
        setInterval(updateStatus, 10000); // Every 10 seconds
    </script>
</body>
</html>
)rawliteral";
}
