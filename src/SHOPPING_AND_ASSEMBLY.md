# 🛒 ESP32 GPS Tracker - Shopping List & Assembly Guide

## 📦 Complete Shopping List

### Essential Components (Budget Build: ~$25)

| Item | Quantity | Est. Price | Where to Buy | Notes |
|------|----------|-----------|--------------|-------|
| **ESP32 Dev Board** | 1 | $6-8 | Amazon, AliExpress | ESP32 DevKit V1 or NodeMCU-32S |
| **NEO-6M GPS Module** | 1 | $10-15 | Amazon, AliExpress | Includes ceramic antenna |
| **Micro USB Cable** | 1 | $3-5 | Amazon | For programming/power |
| **Jumper Wires** | 20 | $5 | Amazon | Male-to-Female preferred |
| **Breadboard** | 1 | $3 | Amazon | Optional but helpful |

**Minimum Total: ~$27-36**

### Recommended Additions (~$20 more)

| Item | Quantity | Est. Price | Purpose |
|------|----------|-----------|---------|
| **OLED Display 128x64** | 1 | $6-8 | See status without computer |
| **MicroSD Card Module** | 1 | $3-5 | Data logging |
| **MicroSD Card (4-16GB)** | 1 | $5-8 | Storage |
| **3.7V LiPo Battery** | 1 | $8-12 | Portable power |
| **TP4056 Charger Module** | 1 | $2-3 | Battery charging |

**With Additions Total: ~$50-70**

### Optional Upgrades

| Item | Purpose | Price |
|------|---------|-------|
| **Active GPS Antenna** | Better signal | $10-15 |
| **External WiFi Antenna** | Longer range | $5-8 |
| **18650 Battery Pack** | More capacity | $12-18 |
| **Enclosure/Case** | Protection | $8-15 |
| **Solar Panel 5V** | Continuous power | $15-25 |
| **Step-up Converter** | 3.7V→5V boost | $3-5 |

---

## 🔧 Tools You'll Need

### Essential
- ✅ Soldering iron (if no pre-soldered headers)
- ✅ Solder
- ✅ Wire strippers (or scissors)
- ✅ Computer with USB port
- ✅ Patience! 😊

### Helpful
- Multimeter (testing connections)
- Hot glue gun (securing components)
- Helping hands/PCB holder
- Flux pen

---

## 📋 Component Details & Alternatives

### ESP32 Development Board

**Recommended Models:**
1. **ESP32 DevKit V1** (Most common)
   - 30 GPIO pins
   - Built-in WiFi & Bluetooth
   - USB to serial chip
   - $6-8

2. **NodeMCU-32S**
   - More compact
   - Same features as DevKit
   - $8-10

3. **ESP32-WROOM-32** (Bare module)
   - Requires external programming
   - Cheapest option
   - $3-5 (not recommended for beginners)

**What to Look For:**
- ✅ CP2102 or CH340 USB chip (for programming)
- ✅ 3.3V regulator
- ✅ At least 30 pins exposed
- ✅ Micro USB port

**Avoid:**
- ❌ ESP8266 (different chip, won't work with this code)
- ❌ Boards without USB (need external programmer)

### GPS Module

**Recommended:**
1. **NEO-6M** - Best value
   - 2.5m accuracy
   - Update rate: 1-5Hz
   - Cold start: ~30 seconds
   - $10-15

2. **NEO-7M** - Better performance
   - Faster acquisition
   - Better sensitivity
   - $15-20

3. **NEO-8M** - Best option
   - Best accuracy
   - Concurrent GNSS (GPS+GLONASS)
   - $20-25

**What's Included:**
- GPS module board
- Ceramic patch antenna (attached)
- Sometimes includes battery backup

**Module Features to Check:**
- ✅ 3.3V or 5V compatible
- ✅ UART/Serial output
- ✅ Antenna attached or connector
- ✅ LED indicators

**Alternative GPS Modules:**
- u-blox NEO series (best)
- Beitian BN-180, BN-220
- ATGM336H (cheaper Chinese module)

### OLED Display (Optional but Recommended)

**Specifications:**
- 128x64 resolution
- I2C interface (4 pins)
- SSD1306 driver chip
- 0.96" size typical

**Colors Available:**
- White (most common)
- Blue
- Yellow/Blue (dual color)

**Price:** $5-8

**What to Look For:**
- ✅ I2C interface (not SPI)
- ✅ 0x3C or 0x3D I2C address
- ✅ 3.3V compatible
- ✅ Pre-soldered header pins

### MicroSD Card Module (Optional)

**Specifications:**
- SPI interface
- Supports microSD and microSDHC
- 3.3V or 5V operation

**Price:** $3-5

**MicroSD Card:**
- 4GB-32GB (FAT32)
- Class 10 recommended
- Any brand works

**Important:**
- Format as FAT32 before use
- Some modules need 5V
- Check voltage compatibility

### Battery Options

**1S LiPo (3.7V):**
- Capacity: 500-2000mAh
- Voltage: 3.7V nominal (4.2V full, 3.0V empty)
- Need boost converter to 5V
- Example: 1000mAh = ~3.5 hours runtime
- Price: $6-10

**2S LiPo (7.4V):**
- Capacity: 1000-5000mAh
- Voltage: 7.4V nominal (8.4V full, 6.0V empty)
- Direct connection possible (use voltage regulator)
- Example: 2200mAh = ~8 hours runtime
- Price: $12-20

**18650 Battery Pack:**
- 1-2 cells
- More robust than LiPo
- Easier to find replacements
- Need holder/pack
- Price: $10-15

**USB Power Bank:**
- Easiest option
- 5V USB output
- Any capacity
- Can charge while using
- Price: $8-20

### Wiring Options

**Breadboard Jumpers:**
- Male-to-Male (breadboard to breadboard)
- Male-to-Female (board to breadboard)
- Female-to-Female (board to board)
- Get assorted pack: $5-8

**Dupont Wires:**
- Pre-made with connectors
- Various lengths
- Color-coded
- Reusable

**Solid Core Wire:**
- For breadboard
- 22-24 AWG
- Needs stripping

**Stranded Wire:**
- For permanent connections
- More flexible
- Needs soldering

---

## 🔨 Step-by-Step Assembly

### Phase 1: Basic GPS Tracker (No Display/SD)

**Time Required:** 30 minutes

**Components Needed:**
- ESP32
- GPS Module
- 4 jumper wires
- USB cable

**Steps:**

1. **Identify GPS Pins**
   ```
   GPS Module has 4 pins:
   [VCC] [TX] [RX] [GND]
   ```

2. **Connect Power**
   - GPS VCC → ESP32 3.3V pin
   - GPS GND → ESP32 GND pin

3. **Connect Data**
   - GPS TX → ESP32 GPIO 16 (RX2)
   - GPS RX → ESP32 GPIO 17 (TX2)
   
   **CRITICAL:** GPS TX goes to ESP32 RX!

4. **Double-Check Connections**
   ```
   GPS Pin    Wire Color    ESP32 Pin
   VCC        Red           3.3V
   GND        Black         GND
   TX         Yellow        GPIO 16
   RX         Green         GPIO 17
   ```

5. **Test**
   - Plug USB into ESP32
   - Upload code
   - Open Serial Monitor (115200 baud)
   - Go outside
   - Wait for GPS fix (2-5 minutes)

**Success Indicators:**
- ✅ GPS LED blinking
- ✅ Serial shows NMEA sentences
- ✅ Satellites increasing
- ✅ Valid coordinates appear

---

### Phase 2: Add OLED Display

**Time Required:** 15 minutes

**Additional Components:**
- OLED display
- 4 more jumper wires

**Steps:**

1. **Identify OLED Pins**
   ```
   [VCC] [GND] [SCL] [SDA]
   ```

2. **Connect OLED**
   - OLED VCC → ESP32 3.3V
   - OLED GND → ESP32 GND
   - OLED SCL → ESP32 GPIO 22
   - OLED SDA → ESP32 GPIO 21

3. **Connection Diagram**
   ```
   OLED Pin   Wire Color   ESP32 Pin
   VCC        Red          3.3V
   GND        Black        GND
   SCL        White        GPIO 22
   SDA        Blue         GPIO 21
   ```

4. **Test I2C Address**
   - Upload I2C scanner code (in troubleshooting)
   - Should find device at 0x3C or 0x3D
   - Update code if needed

5. **Upload Main Code**
   - GPS data now shows on display!

**Success Indicators:**
- ✅ Display shows "ESP32 GPS Tracker"
- ✅ Real-time data updating
- ✅ No flickering

---

### Phase 3: Add SD Card Logging

**Time Required:** 20 minutes

**Additional Components:**
- SD card module
- MicroSD card (formatted FAT32)
- 6 more jumper wires

**Steps:**

1. **Format SD Card**
   - Insert into computer
   - Format as FAT32
   - Eject safely

2. **Identify SD Module Pins**
   ```
   [GND] [VCC] [MISO] [MOSI] [SCK] [CS]
   ```

3. **Connect SD Module**
   - SD VCC → ESP32 3.3V (or 5V if module requires)
   - SD GND → ESP32 GND
   - SD MISO → ESP32 GPIO 19
   - SD MOSI → ESP32 GPIO 23
   - SD SCK → ESP32 GPIO 18
   - SD CS → ESP32 GPIO 5

4. **Connection Table**
   ```
   SD Pin    Wire Color   ESP32 Pin
   VCC       Red          3.3V or 5V
   GND       Black        GND
   MISO      Orange       GPIO 19
   MOSI      Yellow       GPIO 23
   SCK       Green        GPIO 18
   CS        Blue         GPIO 5
   ```

5. **Insert SD Card**
   - Push in until click
   - Gold contacts face up (usually)

6. **Test**
   - Upload code
   - Check Serial Monitor
   - Should see "SD Card initialized"
   - Check card for gps_log.csv file

**Success Indicators:**
- ✅ Serial shows "SD Card initialized"
- ✅ gps_log.csv file created
- ✅ Data logging every 10 seconds
- ✅ Can download via web interface

---

### Phase 4: Add Battery Power (Optional)

**Time Required:** 30 minutes

**Components Needed:**
- LiPo battery (1S or 2S)
- TP4056 charging module (for 1S)
- Voltage divider resistors (2x 100KΩ)
- Switch (optional)

**For 1S LiPo (3.7V):**

1. **Battery to Charger**
   - Battery + → TP4056 B+
   - Battery - → TP4056 B-

2. **Charger to ESP32**
   - TP4056 OUT+ → ESP32 5V pin (or VIN)
   - TP4056 OUT- → ESP32 GND

3. **Voltage Divider** (for battery monitoring)
   ```
   Battery + ──[100KΩ]── ADC Pin (GPIO 34) ──[100KΩ]── GND
   ```

4. **USB Charging**
   - Plug USB into TP4056
   - Red LED = charging
   - Blue LED = full

**For 2S LiPo (7.4V):**

1. **Direct Connection** (ESP32 can handle up to 12V on VIN)
   - Battery + → ESP32 VIN pin
   - Battery - → ESP32 GND

2. **Voltage Divider**
   ```
   Battery + ──[100KΩ]── ADC Pin (GPIO 34) ──[100KΩ]── GND
   ```

3. **Charging**
   - Need 2S balance charger
   - Or use 2x TP4056 modules

**Power Switch:**
```
Battery + ──[Switch]── ESP32 VIN
Battery - ────────────ESP32 GND
```

**Testing:**
1. Disconnect USB
2. Turn on switch
3. ESP32 should boot from battery
4. Check battery percentage on display/web

---

### Phase 5: Enclosure Assembly

**Time Required:** 1 hour

**Materials Needed:**
- Enclosure (3D printed or plastic box)
- Hot glue or mounting tape
- Drill (for GPS antenna hole)

**Steps:**

1. **Plan Layout**
   - ESP32 in center
   - GPS near top (antenna needs clear view)
   - Display on front face
   - SD card accessible
   - USB port accessible

2. **Mount Components**
   - Use hot glue or double-sided tape
   - ESP32 first
   - GPS with antenna facing up
   - Display visible through window
   - Battery in bottom

3. **Wire Management**
   - Shorten wires if too long
   - Use zip ties or hot glue
   - Keep organized

4. **Antenna Considerations**
   - GPS antenna must be near top
   - No metal above it
   - Drill hole if needed
   - External antenna even better

5. **Waterproofing** (if outdoor use)
   - Silicone around seams
   - IP65+ rated case
   - Conformal coating on PCBs

---

## ✅ Testing & Validation

### Pre-Flight Checklist

Before taking your tracker outside:

**Hardware Checks:**
- [ ] All connections secure
- [ ] No short circuits (check with multimeter)
- [ ] Battery charged (if using)
- [ ] SD card inserted and formatted
- [ ] GPS antenna has clear path upward
- [ ] No loose wires

**Software Checks:**
- [ ] Code uploads successfully
- [ ] WiFi credentials correct
- [ ] Serial Monitor shows initialization
- [ ] Can access web interface
- [ ] All features compile (display, SD, etc.)

**Power Checks:**
- [ ] ESP32 powers on
- [ ] GPS module LED turns on
- [ ] Display shows information
- [ ] Battery voltage correct
- [ ] No excessive heat

### Initial Testing

**Day 1: Indoor Setup**
1. Connect to WiFi
2. Check web interface loads
3. Verify display works
4. Test SD card logging
5. No GPS fix expected indoors

**Day 2: Outdoor GPS Test**
1. Take device outside
2. Wait 2-5 minutes
3. Watch satellite count increase
4. Wait for first valid fix
5. Verify coordinates make sense
6. Check on web map

**Day 3: Tracking Test**
1. Start tracking on web interface
2. Walk around for 10 minutes
3. Watch path draw on map
4. Download log file
5. Verify data quality

**Day 4: Battery Test**
1. Disconnect USB
2. Run on battery
3. Monitor battery percentage
4. Calculate runtime
5. Check charging works

---

## 🎨 Customization Ideas

### Enclosure Designs

**3D Printed:**
- Download from Thingiverse
- Customize in TinkerCAD
- Print in PLA or PETG
- Add mounting holes

**DIY Plastic Box:**
- Waterproof electrical box
- Drill holes for USB, antenna
- Use foam padding inside
- Paint exterior

**Vehicle Mount:**
- Dash mount using suction cup
- Under-seat installation
- Hidden in trunk
- OBD2 power adapter

### Visual Enhancements

**LED Status Indicators:**
- Green: GPS fix
- Blue: WiFi connected
- Red: Geofence alert
- Yellow: Low battery

**Larger Display:**
- 2.4" TFT display
- Show map on device
- Touch interface
- Color graphics

### Functionality Additions

**Sensors:**
- BME280: Temperature, humidity, pressure
- MPU6050: Accelerometer, gyroscope
- BH1750: Light sensor
- Sound detector

**Communication:**
- LoRa module: Long-range tracking
- GSM module: SMS alerts
- ESP-NOW: Device-to-device
- Bluetooth: Phone pairing

---

## 💡 Pro Tips

### GPS Optimization
1. **First Fix:**
   - Cold start takes longest (30s-2min)
   - Warm start faster (30s)
   - Hot start instant (<5s)
   - Battery backup helps

2. **Signal Quality:**
   - Need 4+ satellites minimum
   - 8+ satellites ideal
   - Clear sky view critical
   - Avoid buildings, trees, metal

3. **Accuracy:**
   - Horizontal: typically 2.5m
   - Vertical: typically 5m
   - Better with more satellites
   - WAAS/EGNOS can improve

### Power Management
1. **Reduce Consumption:**
   - Lower GPS update rate
   - Disable WiFi when not needed
   - Turn off display periodically
   - Use deep sleep

2. **Battery Selection:**
   - Higher mAh = longer runtime
   - Consider weight vs. capacity
   - LiPo better power density
   - 18650 more robust

3. **Solar Charging:**
   - 5-6V solar panel
   - Charge controller (TP4056)
   - Can run indefinitely
   - Need large enough panel (5W+)

### Reliability
1. **Connection Quality:**
   - Solder instead of breadboard
   - Use strain relief
   - Hot glue connectors
   - Check periodically

2. **Weatherproofing:**
   - Silicone sealant
   - IP rated enclosure
   - Conformal coating
   - Keep SD card accessible

3. **Maintenance:**
   - Check battery monthly
   - Clear SD card periodically
   - Update firmware
   - Clean contacts

---

## 📸 Assembly Photos Reference

```
TOP VIEW:
┌─────────────────────┐
│  GPS Antenna        │
│      (Top)          │
├─────────────────────┤
│                     │
│   OLED Display      │
│   ┌──────────┐      │
│   │GPS STATUS│      │
│   │Lat: XX.XX│      │
│   │Lon: YY.YY│      │
│   └──────────┘      │
│                     │
│   ESP32 Module      │
│   [||||||||||]      │
│                     │
│   SD Card →[_]      │
│   Battery (below)   │
└─────────────────────┘

SIDE VIEW:
     GPS Antenna
         ↓
    ┌────┴────┐
    │ Display │
    ├─────────┤
    │  ESP32  │
    ├─────────┤
    │ Battery │
    └─────────┘
```

---

## 🎯 Next Steps After Assembly

1. **Test All Features**
   - GPS tracking
   - Web interface
   - SD logging
   - Battery operation

2. **Calibrate**
   - Battery voltage readings
   - GPS accuracy
   - Update intervals

3. **Optimize**
   - Tune power consumption
   - Adjust logging frequency
   - Configure geofence

4. **Deploy**
   - Install in vehicle
   - Set up monitoring
   - Test in real conditions

5. **Enhance**
   - Add more features
   - Improve enclosure
   - Upgrade components

---

**Happy Building! 🔧**

Your GPS tracker is now complete and ready to use!
