# 🛰️ ESP32 GPS Tracker - Complete Guide

## 📋 Table of Contents
1. [Overview](#overview)
2. [Features](#features)
3. [Hardware Requirements](#hardware-requirements)
4. [Wiring Diagram](#wiring-diagram)
5. [Software Requirements](#software-requirements)
6. [Installation Steps](#installation-steps)
7. [Configuration](#configuration)
8. [Usage Guide](#usage-guide)
9. [Troubleshooting](#troubleshooting)
10. [Advanced Features](#advanced-features)

---

## 🎯 Overview

This project turns your ESP32 into a complete GPS tracking system with:
- **Real-time web interface** - View location on a map
- **Data logging** - Save tracking data to SD card
- **OLED display** - See status without a computer
- **Battery monitoring** - Track power levels
- **WiFi connectivity** - Remote access from anywhere
- **Geofencing** - Alerts when device leaves designated area

Perfect for:
- Vehicle tracking
- Asset monitoring
- Personal GPS logger
- Learning GPS and ESP32
- DIY security projects

---

## ✨ Features

### Core Features
- ✅ Real-time GPS tracking (1Hz update rate)
- ✅ WiFi web interface with live map
- ✅ Data logging to microSD card (CSV format)
- ✅ OLED display for standalone operation
- ✅ Battery voltage monitoring
- ✅ RESTful API for custom applications
- ✅ Tracking history (last 100 points in memory)
- ✅ Geofence alerts (configurable radius)

### Web Interface Features
- 📍 Live location on OpenStreetMap
- 📊 Real-time statistics (speed, altitude, satellites)
- 🗺️ Track history visualization
- 💾 Download tracking logs
- 📱 Mobile-responsive design
- 🔄 Auto-refresh updates

---

## 🛠️ Hardware Requirements

### Essential Components

1. **ESP32 Development Board**
   - Any ESP32 board will work
   - Recommended: ESP32 DevKit V1 or NodeMCU-32S
   - Price: ~$5-10
   - [Buy on Amazon](https://www.amazon.com/s?k=esp32)

2. **GPS Module**
   - NEO-6M GPS Module (most common)
   - NEO-7M or NEO-8M (better performance)
   - Includes ceramic antenna
   - Price: ~$10-20
   - [Buy on Amazon](https://www.amazon.com/s?k=neo-6m+gps)

3. **Power Supply**
   - USB cable for development
   - 3.7V LiPo battery (1000mAh+) for portable use
   - Battery charger module (TP4056)

### Optional Components

4. **OLED Display** (Recommended)
   - 128x64 SSD1306 I2C OLED
   - Price: ~$5-8
   - [Buy on Amazon](https://www.amazon.com/s?k=ssd1306+oled)

5. **MicroSD Card Module** (Recommended)
   - SPI microSD card adapter
   - Any microSD card (4GB+)
   - Price: ~$3-5
   - [Buy on Amazon](https://www.amazon.com/s?k=microsd+module)

6. **Battery Monitor Circuit**
   - 2x 100KΩ resistors (voltage divider)
   - For battery voltage monitoring

### Additional Supplies
- Breadboard or PCB
- Jumper wires (male-to-female)
- Enclosure (3D printed or plastic box)
- Optional: Active GPS antenna for better signal

**Total Cost:** ~$25-50 depending on options

---

## 🔌 Wiring Diagram

### GPS Module to ESP32

```
NEO-6M GPS Module      ESP32
------------------     ------
VCC                →   3.3V (or 5V if module supports)
GND                →   GND
TX (Transmit)      →   GPIO 16 (RX2)
RX (Receive)       →   GPIO 17 (TX2)
```

**Important Notes:**
- GPS TX connects to ESP32 RX (data flows GPS → ESP32)
- GPS RX connects to ESP32 TX (data flows ESP32 → GPS)
- Some modules work with 5V, check your module's specs
- The antenna must have clear view of the sky

### OLED Display to ESP32 (I2C)

```
OLED Display       ESP32
-------------      ------
VCC            →   3.3V
GND            →   GND
SDA            →   GPIO 21
SCL            →   GPIO 22
```

### MicroSD Card Module to ESP32 (SPI)

```
SD Card Module     ESP32
--------------     ------
VCC            →   3.3V (some modules need 5V)
GND            →   GND
CS             →   GPIO 5
MOSI           →   GPIO 23
MISO           →   GPIO 19
SCK            →   GPIO 18
```

### Battery Voltage Monitor

```
Battery Circuit           ESP32
---------------           ------
Battery +              →  100KΩ resistor → GPIO 34 (ADC)
                          100KΩ resistor → GND
Battery -              →  GND
```

**Voltage Divider Calculation:**
- For 7.4V battery: Use 100KΩ + 100KΩ (divides by 2)
- For 11.1V battery: Use 150KΩ + 100KΩ (divides by 2.5)
- ESP32 ADC max: 3.3V (don't exceed this!)

### Complete Wiring Table

| Component | Pin | ESP32 GPIO |
|-----------|-----|------------|
| GPS TX | → | GPIO 16 |
| GPS RX | → | GPIO 17 |
| OLED SDA | → | GPIO 21 |
| OLED SCL | → | GPIO 22 |
| SD CS | → | GPIO 5 |
| SD MOSI | → | GPIO 23 |
| SD MISO | → | GPIO 19 |
| SD SCK | → | GPIO 18 |
| Battery Monitor | → | GPIO 34 |

### Power Distribution

```
Power Source (USB or Battery)
        ↓
    ESP32 Board
        ↓
    3.3V Output
        ↓
    ├─→ GPS Module
    ├─→ OLED Display
    └─→ SD Card Module
```

**Power Consumption:**
- ESP32: ~160mA (WiFi active)
- GPS: ~50mA
- OLED: ~20mA
- SD Card: ~50mA (writing)
- **Total: ~280mA**

**Battery Life Estimates:**
- 1000mAh battery: ~3.5 hours
- 2000mAh battery: ~7 hours
- 5000mAh battery: ~17 hours

---

## 💻 Software Requirements

### Arduino IDE Setup

1. **Install Arduino IDE**
   - Download from [arduino.cc](https://www.arduino.cc/en/software)
   - Version 1.8.x or 2.x works

2. **Install ESP32 Board Support**
   - Open Arduino IDE
   - Go to File → Preferences
   - Add to "Additional Board Manager URLs":
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - Go to Tools → Board → Boards Manager
   - Search "ESP32"
   - Install "esp32 by Espressif Systems"

3. **Install Required Libraries**

   Go to Tools → Manage Libraries and install:

   | Library Name | Version | Purpose |
   |-------------|---------|---------|
   | TinyGPSPlus | latest | GPS parsing |
   | Adafruit GFX Library | latest | Graphics |
   | Adafruit SSD1306 | latest | OLED display |
   | ArduinoJson | 6.x | JSON handling |

   **Already Included with ESP32:**
   - WiFi (built-in)
   - WebServer (built-in)
   - SD (built-in)
   - SPI (built-in)
   - Wire (built-in)
   - SPIFFS (built-in)

---

## 📥 Installation Steps

### Step 1: Hardware Assembly

1. **Mount Components**
   - Secure ESP32 to breadboard or PCB
   - Connect GPS module
   - Add OLED display (if using)
   - Connect SD card module (if using)

2. **Wire Connections**
   - Follow wiring diagram exactly
   - Double-check power connections (3.3V/GND)
   - Use short wires to reduce noise

3. **GPS Antenna**
   - Ensure antenna has clear view of sky
   - Metal or concrete blocks GPS signals
   - For initial testing, go outside

### Step 2: Software Setup

1. **Download Code**
   - Get `ESP32_GPS_Tracker.ino` file
   - Open in Arduino IDE

2. **Configure WiFi**
   - Find these lines in the code:
     ```cpp
     const char* WIFI_SSID = "YourWiFiSSID";
     const char* WIFI_PASSWORD = "YourWiFiPassword";
     ```
   - Replace with your WiFi credentials

3. **Adjust Pin Configurations (if needed)**
   - If using different pins, update these:
     ```cpp
     #define GPS_RX_PIN 16
     #define GPS_TX_PIN 17
     #define SD_CS_PIN 5
     #define BATTERY_PIN 34
     ```

4. **Select Board and Port**
   - Tools → Board → ESP32 Arduino → ESP32 Dev Module
   - Tools → Port → (select your COM port)

5. **Upload Code**
   - Click Upload button (→)
   - Wait for "Done uploading"
   - Open Serial Monitor (115200 baud)

### Step 3: First Boot

1. **Check Serial Monitor**
   - Should see initialization messages
   - Look for "System Ready"
   - Note the IP address shown

2. **Wait for GPS Fix**
   - Takes 30-120 seconds outdoors
   - OLED will show "Searching..."
   - LED on GPS module will blink when locked

3. **Access Web Interface**
   - Open browser
   - Go to the IP address shown
   - Should see GPS tracker interface

---

## ⚙️ Configuration

### WiFi Configuration

```cpp
// Station Mode (connect to existing WiFi)
const char* WIFI_SSID = "YourNetwork";
const char* WIFI_PASSWORD = "YourPassword";

// Access Point Mode (if WiFi fails)
const char* AP_SSID = "ESP32-GPS-Tracker";
const char* AP_PASSWORD = "gps123456";
```

### GPS Configuration

```cpp
#define GPS_BAUD 9600        // NEO-6M default
#define GPS_RX_PIN 16        // ESP32 RX pin
#define GPS_TX_PIN 17        // ESP32 TX pin
```

### Update Intervals

```cpp
#define GPS_UPDATE_INTERVAL 1000      // 1 second
#define DISPLAY_UPDATE_INTERVAL 2000  // 2 seconds
#define LOG_INTERVAL 10000            // 10 seconds
#define WEB_UPDATE_INTERVAL 5000      // 5 seconds
```

**Recommendations:**
- Faster updates = more battery drain
- For vehicle tracking: 1-5 seconds
- For hiking tracker: 10-30 seconds
- For stationary monitoring: 60+ seconds

### Geofence Configuration

```cpp
#define GEOFENCE_ENABLED true         // Enable/disable
#define GEOFENCE_LAT 37.7749         // Center latitude
#define GEOFENCE_LON -122.4194       // Center longitude
#define GEOFENCE_RADIUS 1000         // Radius in meters
```

**How to Set Your Geofence:**
1. Go to [Google Maps](https://maps.google.com)
2. Right-click your location
3. Copy latitude and longitude
4. Update the values in code
5. Set radius in meters

### Battery Configuration

```cpp
#define BATTERY_PIN 34               // ADC pin
#define BATTERY_SAMPLES 10           // Averaging samples

// Adjust these for your battery:
float maxVoltage = 8.4;  // Fully charged (2S LiPo)
float minVoltage = 6.0;  // Empty (2S LiPo)
```

**Battery Types:**
- 1S LiPo (3.7V): max=4.2V, min=3.0V
- 2S LiPo (7.4V): max=8.4V, min=6.0V
- 3S LiPo (11.1V): max=12.6V, min=9.0V

---

## 📱 Usage Guide

### Web Interface

1. **Access the Interface**
   - Connect to same WiFi as ESP32
   - Enter IP address in browser
   - Bookmark for quick access

2. **Main Dashboard**
   - **Map View**: Real-time location
   - **Statistics Cards**: Current GPS data
   - **Status Indicators**: System health

3. **Map Controls**
   - Drag to pan
   - Scroll to zoom
   - Click marker for details
   - Blue line shows tracking history

4. **Buttons**
   - **📍 Center on Device**: Focus map on current location
   - **🔄 Start/Stop Tracking**: Record movement path
   - **💾 Download Log**: Get CSV file of all data
   - **🗑️ Clear History**: Reset tracking path

### OLED Display

Shows real-time information:
```
ESP32 GPS Tracker
------------------
Lat: 37.77491
Lon: -122.41940
Sats: 8  Spd:0.0km/h
WiFi: OK
Bat: 85%  Pts:42
```

**Display Lines:**
1. Title
2. Separator
3. Latitude (degrees)
4. Longitude (degrees)
5. Satellites & Speed
6. WiFi status & Battery
7. Total points logged

### SD Card Logging

**File Format:** CSV (gps_log.csv)

```csv
Timestamp,Latitude,Longitude,Altitude,Speed,Satellites
2024-01-15 10:30:15,37.774910,-122.419400,25.5,45.2,8
2024-01-15 10:30:25,37.774920,-122.419380,26.1,47.8,9
```

**Fields:**
- Timestamp: Date and time
- Latitude: Decimal degrees
- Longitude: Decimal degrees
- Altitude: Meters above sea level
- Speed: Kilometers per hour
- Satellites: Number in use

### API Endpoints

Access data programmatically:

**GET /api/gps** - Current GPS data
```json
{
  "latitude": 37.774910,
  "longitude": -122.419400,
  "altitude": 25.5,
  "speed": 45.2,
  "satellites": 8,
  "dateTime": "2024-01-15 10:30:15",
  "isValid": true
}
```

**GET /api/status** - System status
```json
{
  "wifiConnected": true,
  "gpsFixed": true,
  "sdCardAvailable": true,
  "displayAvailable": true,
  "batteryPercent": 85,
  "batteryVoltage": 7.8,
  "uptime": 3600000,
  "totalPoints": 360,
  "geofenceAlert": false
}
```

**GET /api/history** - Tracking history
```json
[
  {
    "lat": 37.774910,
    "lon": -122.419400,
    "timestamp": 1705315815000
  },
  ...
]
```

**GET /api/download** - Download CSV log

---

## 🐛 Troubleshooting

### GPS Not Getting Fix

**Problem:** GPS shows 0 satellites or no fix

**Solutions:**
1. ✅ Go outside with clear sky view
2. ✅ Wait 2-5 minutes (cold start)
3. ✅ Check antenna connection
4. ✅ Verify wiring (TX→RX, RX→TX)
5. ✅ Check baud rate (9600 for NEO-6M)
6. ✅ Try different GPS module
7. ✅ Ensure GPS module has power LED on

**Test GPS Separately:**
```cpp
void setup() {
  Serial.begin(115200);
  GPS_Serial.begin(9600, SERIAL_8N1, 16, 17);
}

void loop() {
  while (GPS_Serial.available()) {
    Serial.write(GPS_Serial.read());
  }
}
```
You should see NMEA sentences like "$GPGGA..."

### WiFi Connection Failed

**Problem:** Can't connect to WiFi

**Solutions:**
1. ✅ Check SSID and password spelling
2. ✅ Verify 2.4GHz network (ESP32 doesn't support 5GHz)
3. ✅ Move closer to router
4. ✅ Check router settings (WPA2 recommended)
5. ✅ Use Access Point mode:
   - Connect to "ESP32-GPS-Tracker"
   - Password: "gps123456"
   - Access via 192.168.4.1

### OLED Display Not Working

**Problem:** Display blank or not detected

**Solutions:**
1. ✅ Check I2C address (0x3C or 0x3D)
2. ✅ Verify SDA/SCL connections
3. ✅ Run I2C scanner to find address:
   ```cpp
   #include <Wire.h>
   
   void setup() {
     Wire.begin();
     Serial.begin(115200);
     
     for(byte addr = 1; addr < 127; addr++) {
       Wire.beginTransmission(addr);
       if(Wire.endTransmission() == 0) {
         Serial.printf("I2C device found at 0x%02X\n", addr);
       }
     }
   }
   ```
4. ✅ Try different I2C pins
5. ✅ Check power supply (3.3V)

### SD Card Not Detected

**Problem:** "SD Card initialization failed"

**Solutions:**
1. ✅ Check CS pin connection (GPIO 5)
2. ✅ Format card as FAT32
3. ✅ Use smaller card (<32GB works best)
4. ✅ Check SPI wiring (MOSI, MISO, SCK)
5. ✅ Try different CS pin in code
6. ✅ Ensure card is fully inserted
7. ✅ Some modules need 5V power

### Upload Failed

**Problem:** Can't upload code to ESP32

**Solutions:**
1. ✅ Hold BOOT button while uploading
2. ✅ Check USB cable (must be data cable)
3. ✅ Install CH340 or CP2102 drivers
4. ✅ Select correct COM port
5. ✅ Select correct board (ESP32 Dev Module)
6. ✅ Lower upload speed (115200)
7. ✅ Try different USB port

### High Power Consumption

**Problem:** Battery drains too fast

**Solutions:**
1. ✅ Increase update intervals
2. ✅ Disable WiFi when not needed
3. ✅ Turn off OLED when not viewing
4. ✅ Use deep sleep mode between readings
5. ✅ Lower GPS update rate
6. ✅ Use larger battery

**Add Power Saving:**
```cpp
// Turn off WiFi
WiFi.disconnect(true);
WiFi.mode(WIFI_OFF);

// Turn off Bluetooth
btStop();

// Deep sleep for 60 seconds
esp_sleep_enable_timer_wakeup(60 * 1000000);
esp_deep_sleep_start();
```

---

## 🚀 Advanced Features

### Custom Geofence Actions

Add email or SMS alerts:
```cpp
void checkGeofence() {
  double distance = TinyGPSPlus::distanceBetween(
    currentGPS.latitude, currentGPS.longitude,
    GEOFENCE_LAT, GEOFENCE_LON
  );
  
  if (distance > GEOFENCE_RADIUS) {
    if (!systemStatus.geofenceAlert) {
      systemStatus.geofenceAlert = true;
      
      // Add your alert code here:
      // sendEmail();
      // sendSMS();
      // triggerAlarm();
    }
  }
}
```

### Data Upload to Cloud

Send data to ThingSpeak, Firebase, or your server:
```cpp
void uploadToCloud() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    
    String url = "http://yourserver.com/api/location";
    url += "?lat=" + String(currentGPS.latitude, 6);
    url += "&lon=" + String(currentGPS.longitude, 6);
    url += "&speed=" + String(currentGPS.speed);
    
    http.begin(url);
    int httpCode = http.GET();
    http.end();
  }
}
```

### OTA (Over-The-Air) Updates

Add wireless code updates:
```cpp
#include <ArduinoOTA.h>

void setup() {
  // ... existing setup code
  
  ArduinoOTA.setHostname("esp32-gps-tracker");
  ArduinoOTA.setPassword("admin");
  
  ArduinoOTA.begin();
}

void loop() {
  ArduinoOTA.handle();
  
  // ... existing loop code
}
```

### Power Management

Add battery-saving modes:
```cpp
void enterSleepMode() {
  // Turn off GPS
  digitalWrite(GPS_POWER_PIN, LOW);
  
  // Turn off display
  display.ssd1306_command(SSD1306_DISPLAYOFF);
  
  // Sleep for 5 minutes
  esp_sleep_enable_timer_wakeup(300 * 1000000ULL);
  esp_deep_sleep_start();
}
```

### Multiple Device Tracking

Create a fleet tracking system by modifying the web interface to handle multiple devices.

---

## 📊 Performance Tips

### GPS Accuracy
- Use external active antenna for better signal
- Allow 5+ minutes for first fix
- More satellites = better accuracy
- Clear sky view is essential
- Avoid buildings and trees

### WiFi Range
- Use external antenna on ESP32
- Position away from metal
- Use WiFi repeater if needed
- Consider using ESP32 with U.FL connector

### Battery Life Optimization
```cpp
// Reduce GPS update rate
#define GPS_UPDATE_INTERVAL 5000  // 5 seconds

// Disable features when on battery
if (batteryPercent < 20) {
  display.ssd1306_command(SSD1306_DISPLAYOFF);
  LOG_INTERVAL = 60000;  // Log every 60 seconds
}
```

---

## 🎯 Next Steps

### Beginner Projects
1. Basic GPS logger (no display/SD)
2. Add OLED for standalone operation
3. Implement SD card logging
4. Create simple web interface

### Intermediate Projects
1. Add geofencing with alerts
2. Implement battery monitoring
3. Create mobile app interface
4. Add temperature/humidity sensors

### Advanced Projects
1. Multi-device fleet tracking
2. Cloud integration (AWS/Firebase)
3. Machine learning for route prediction
4. Solar-powered version
5. LoRa long-range tracking

---

## 📚 Additional Resources

### Documentation
- [ESP32 Datasheet](https://www.espressif.com/en/products/socs/esp32)
- [NEO-6M GPS Manual](https://www.u-blox.com/en/product/neo-6-series)
- [TinyGPS++ Library](http://arduiniana.org/libraries/tinygpsplus/)

### Tools
- [GPS Visualizer](https://www.gpsvisualizer.com/) - Plot GPS tracks
- [U-Center](https://www.u-blox.com/en/product/u-center) - GPS configuration
- [Serial Monitor](https://www.arduino.cc) - Debug GPS data

### Community
- [ESP32 Forum](https://www.esp32.com/)
- [Arduino Forum](https://forum.arduino.cc/)
- [Reddit r/esp32](https://reddit.com/r/esp32)

---

## ⚡ Quick Reference

### Pin Quick Reference
- GPS: RX→16, TX→17
- Display: SDA→21, SCL→22
- SD: CS→5, MOSI→23, MISO→19, SCK→18
- Battery: ADC→34

### Common Issues Quick Fix
- No GPS fix → Go outside, wait 5 minutes
- WiFi failed → Check credentials, use AP mode
- Display blank → Check I2C address (0x3C/0x3D)
- SD failed → Format FAT32, check wiring

### Emergency Recovery
1. Re-upload code with minimal features
2. Check serial monitor for errors
3. Use I2C/SPI scanners to find devices
4. Test each module separately

---

**Happy Tracking! 🛰️**
