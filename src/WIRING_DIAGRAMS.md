# 🔌 ESP32 GPS Tracker - Wiring Diagrams

## 📐 Complete Wiring Schematic

### Full System Diagram

```
                            ┌─────────────────────────────────────┐
                            │      ESP32 Development Board        │
                            │                                     │
┌──────────────┐            │  ┌───────────────────────────┐     │
│  NEO-6M GPS  │            │  │                           │     │
│              │            │  │       ESP32-WROOM-32      │     │
│   ┌──────┐   │  3.3V ◄────┼──┤ 3.3V                      │     │
│   │ ANT  │   │            │  │                           │     │
│   └──────┘   │  GND  ◄────┼──┤ GND                  GPIO16│◄────┼── GPS TX
│              │            │  │                           │     │
│     ○ VCC    │────────────►  │                      GPIO17│─────┼─► GPS RX
│     ○ TX ────┼────────────┐  │                           │     │
│     ○ RX ────┼─────────┐  └──┤                           │     │
│     ○ GND    │         │     │                           │     │
└──────────────┘         │     │                           │     │
                         │     │                     GPIO21│◄────┼── OLED SDA
┌──────────────┐         │     │                           │     │
│ OLED Display │         │     │                     GPIO22│◄────┼── OLED SCL
│  128x64 I2C  │         │     │                           │     │
│              │         │     │                      GPIO5│─────┼─► SD CS
│   ○ VCC ─────┼─────────┼─────┤                           │     │
│   ○ GND ─────┼─────────┼─────┤                     GPIO23│─────┼─► SD MOSI
│   ○ SCL ─────┼─────────┼─────┤                           │     │
│   ○ SDA ─────┼─────────┼─────┤                     GPIO19│◄────┼── SD MISO
└──────────────┘         │     │                           │     │
                         │     │                     GPIO18│─────┼─► SD SCK
┌──────────────┐         │     │                           │     │
│  SD Card     │         │     │                     GPIO34│◄────┼── Battery ADC
│  Module      │         │     │                           │     │
│              │         │     │                        VIN│◄────┼── Battery +
│   ○ VCC ─────┼─────────┴─────┤                           │     │
│   ○ GND ─────┼───────────────┤ GND                       │     │
│   ○ CS ──────┼───────────────┤                           │     │
│   ○ MOSI ────┼───────────────┤                           │     │
│   ○ MISO ────┼───────────────┤                           │     │
│   ○ SCK ─────┼───────────────┤                           │     │
└──────────────┘               └───────────────────────────┘     │
                               └─────────────────────────────────┘
```

---

## 🔌 Pin-by-Pin Connection Guide

### GPS Module (NEO-6M)

```
GPS Pin    Wire      ESP32 Pin    Notes
─────────────────────────────────────────────
VCC        Red       3.3V         Or 5V if module supports
GND        Black     GND          Common ground
TX         Yellow    GPIO 16      GPS transmits → ESP32 receives
RX         Green     GPIO 17      GPS receives ← ESP32 transmits
```

**Visual Diagram:**
```
      NEO-6M GPS
    ┌─────────────┐
    │  Antenna    │
    │    [===]    │
    ├─────────────┤
    │ ○ VCC  → 3.3V
    │ ○ TX   → GPIO 16
    │ ○ RX   → GPIO 17
    │ ○ GND  → GND
    └─────────────┘
```

---

### OLED Display (I2C)

```
OLED Pin   Wire      ESP32 Pin    Notes
─────────────────────────────────────────────
VCC        Red       3.3V         Display power
GND        Black     GND          Common ground
SCL        White     GPIO 22      I2C clock
SDA        Blue      GPIO 21      I2C data
```

**Visual Diagram:**
```
    OLED 128x64
    ┌─────────────┐
    │ ▓▓▓▓▓▓▓▓▓▓▓ │
    │ ▓ Display ▓ │
    │ ▓▓▓▓▓▓▓▓▓▓▓ │
    ├─────────────┤
    │ ○ VCC → 3.3V
    │ ○ GND → GND
    │ ○ SCL → GPIO 22
    │ ○ SDA → GPIO 21
    └─────────────┘
```

---

### SD Card Module (SPI)

```
SD Pin     Wire      ESP32 Pin    Notes
─────────────────────────────────────────────
VCC        Red       3.3V/5V      Check module voltage
GND        Black     GND          Common ground
CS         Blue      GPIO 5       Chip select
MOSI       Yellow    GPIO 23      Master out, slave in
MISO       Orange    GPIO 19      Master in, slave out
SCK        Green     GPIO 18      SPI clock
```

**Visual Diagram:**
```
    SD Card Module
    ┌─────────────┐
    │   ┌──────┐  │
    │   │ [SD] │  │  ← Insert microSD
    │   └──────┘  │
    ├─────────────┤
    │ ○ GND  → GND
    │ ○ VCC  → 3.3V (or 5V)
    │ ○ MISO → GPIO 19
    │ ○ MOSI → GPIO 23
    │ ○ SCK  → GPIO 18
    │ ○ CS   → GPIO 5
    └─────────────┘
```

---

### Battery Voltage Monitor

```
Battery Circuit:

         Battery +
            │
            ├─────────────────────► VIN (for power)
            │
         [100KΩ]
            │
            ├─────────────────────► GPIO 34 (ADC)
            │
         [100KΩ]
            │
            └─────────────────────► GND

```

**Component Values:**
- For 7.4V (2S LiPo): 100KΩ + 100KΩ
- For 11.1V (3S LiPo): 150KΩ + 100KΩ
- For 3.7V (1S LiPo): 47KΩ + 100KΩ

**Important:** ESP32 ADC maximum = 3.3V!

---

## 🔋 Power Distribution Diagram

### USB Powered (Development)

```
    ┌─────────────────┐
    │   USB Cable     │
    │   (5V Power)    │
    └────────┬────────┘
             │
        ┌────▼────┐
        │  ESP32  │
        │   USB   │
        │  Port   │
        └────┬────┘
             │
        ┌────▼──────────┐
        │  3.3V         │  ← Internal regulator
        │  Regulator    │
        └────┬──────────┘
             │
    ┌────────┼────────┐
    │        │        │
    ▼        ▼        ▼
  GPS     OLED      SD
 Module  Display  Module
```

---

### Battery Powered (Portable)

**Option 1: 1S LiPo (3.7V) with Boost Converter**

```
    ┌──────────────┐
    │  3.7V LiPo   │
    │   Battery    │
    └──────┬───────┘
           │
    ┌──────▼────────┐
    │   TP4056      │  ← Charging circuit
    │   Charger     │
    └──────┬────────┘
           │
    ┌──────▼────────┐
    │  Boost to 5V  │  ← Step-up converter
    │  Converter    │
    └──────┬────────┘
           │
    ┌──────▼────────┐
    │  ESP32 5V Pin │
    └───────────────┘
```

**Option 2: 2S LiPo (7.4V) Direct**

```
    ┌──────────────┐
    │  7.4V LiPo   │
    │   Battery    │
    │   (2S)       │
    └──────┬───────┘
           │
           ├─────────────► VIN Pin (ESP32)
           │
        [100KΩ]
           │
           ├─────────────► GPIO 34 (Voltage Monitor)
           │
        [100KΩ]
           │
           └─────────────► GND
```

---

## 📏 Breadboard Layout

### Minimal Setup (GPS Only)

```
     ESP32 DevKit                  NEO-6M GPS
     
     [  3.3V  ] ───Red────────► [  VCC  ]
     [  GND   ] ───Black──────► [  GND  ]
     [ GPIO16 ] ◄──Yellow───── [  TX   ]
     [ GPIO17 ] ───Green─────► [  RX   ]
```

### Full Setup (All Components)

```
           ESP32 DEVKIT V1
    ┌─────────────────────────┐
    │                         │
    │  3V3 ─────●─────────────┼─► GPS VCC
    │           │             │
    │           ●─────────────┼─► OLED VCC
    │           │             │
    │           ●─────────────┼─► SD VCC
    │                         │
    │  GND ─────●─────────────┼─► GPS GND
    │           │             │
    │           ●─────────────┼─► OLED GND
    │           │             │
    │           ●─────────────┼─► SD GND
    │                         │
    │ GPIO16 ◄─────────────── │   GPS TX
    │ GPIO17 ────────────────►│   GPS RX
    │                         │
    │ GPIO21 ◄───────────────►│   OLED SDA
    │ GPIO22 ─────────────────►  OLED SCL
    │                         │
    │ GPIO5  ─────────────────►  SD CS
    │ GPIO23 ─────────────────►  SD MOSI
    │ GPIO19 ◄─────────────── │   SD MISO
    │ GPIO18 ─────────────────►  SD SCK
    │                         │
    │ GPIO34 ◄─────────────── │   Battery Monitor
    │ VIN    ◄─────────────── │   Battery +
    │                         │
    └─────────────────────────┘
```

---

## 🎨 Color-Coded Wiring Guide

### Recommended Wire Colors

```
Function        Color       Why
────────────────────────────────────
Power (+)       Red         Universal standard
Ground (-)      Black       Universal standard
TX/MOSI        Yellow      Transmit/Output
RX/MISO        Green       Receive/Input
Clock (SCL/SCK) White      Clock signals
Data (SDA)      Blue       Data signals
Chip Select     Purple     Control signals
```

### Example: Complete GPS Wiring

```
GPS Module Side:
┌─────────┐
│ ○ Red   │ ← VCC
│ ○ Yel   │ ← TX
│ ○ Grn   │ ← RX
│ ○ Blk   │ ← GND
└─────────┘

ESP32 Side:
┌─────────┐
│ 3.3V ○  │ ← Red
│ G16  ○  │ ← Yellow
│ G17  ○  │ ← Green
│ GND  ○  │ ← Black
└─────────┘
```

---

## ⚡ Power Requirements

### Component Power Consumption

```
Component          Voltage    Current    Power
──────────────────────────────────────────────
ESP32 (WiFi ON)    3.3V       ~160mA    ~530mW
ESP32 (WiFi OFF)   3.3V       ~80mA     ~264mW
NEO-6M GPS         3.3-5V     ~50mA     ~165mW
OLED Display       3.3V       ~20mA     ~66mW
SD Card (idle)     3.3V       ~5mA      ~17mW
SD Card (write)    3.3V       ~50mA     ~165mW
──────────────────────────────────────────────
TOTAL (typical)    3.3-5V     ~285mA    ~940mW
TOTAL (peak)       3.3-5V     ~380mA    ~1250mW
```

### Battery Life Calculations

```
Battery Capacity vs Runtime (typical 285mA draw):

1000mAh → ~3.5 hours
2000mAh → ~7 hours
5000mAh → ~17.5 hours
10000mAh → ~35 hours

Note: Add 20% margin for battery aging
```

---

## 🔧 Testing Connections

### Continuity Test Points

```
Test These Connections with Multimeter:

1. Power Rails:
   ESP32 3.3V pin → GPS VCC pin → OLED VCC pin
   ESP32 GND pin → GPS GND pin → OLED GND pin → SD GND pin

2. Data Lines (no continuity when powered off):
   ESP32 GPIO16 → GPS TX
   ESP32 GPIO17 → GPS RX
   ESP32 GPIO21 → OLED SDA
   ESP32 GPIO22 → OLED SCL

3. Voltage Levels (when powered):
   3.3V rail: 3.2-3.4V
   5V rail: 4.8-5.2V
   Battery: depends on battery type
```

### LED Indicators

```
Normal Operation:
┌────────────────────────────────────┐
│ ESP32: Blue LED ON (power)         │
│ GPS: Red LED ON, blinking when fix │
│ OLED: Display showing data         │
│ SD: No specific LED usually        │
└────────────────────────────────────┘
```

---

## 🚨 Common Wiring Mistakes

### ❌ Wrong: TX to TX

```
GPS TX ─────────► ESP32 TX  ✗ WRONG!
GPS RX ◄───────── ESP32 RX  ✗ WRONG!
```

### ✅ Correct: TX to RX

```
GPS TX ─────────► ESP32 RX  ✓ CORRECT
GPS RX ◄───────── ESP32 TX  ✓ CORRECT
```

### ❌ Wrong: 5V to 3.3V-only device

```
5V ─────────► 3.3V device  ✗ DANGER!
```

### ✅ Correct: Voltage levels

```
3.3V ───────► 3.3V device  ✓ SAFE
5V ─────────► 5V device    ✓ SAFE (if supported)
```

---

## 📦 Enclosure Wiring Tips

### Cable Management

```
Inside Enclosure:

    Top (GPS Antenna Position)
    ┌─────────────────────────┐
    │      GPS Module          │
    │         ↓ short wires    │
    │      ESP32 Board         │
    │         ↓ short wires    │
    │    OLED + SD Module      │
    │         ↓                │
    │      Battery Pack        │
    └─────────────────────────┘
    Bottom
```

### Wire Length Guidelines

```
Component Connection    Length    Notes
──────────────────────────────────────────
GPS to ESP32           10-15cm    Keep short
OLED to ESP32          5-10cm     I2C sensitive
SD to ESP32            10-15cm    SPI tolerant
Battery to ESP32       15-20cm    Flexible
```

---

## 🛡️ Protection Circuits

### Optional: Reverse Polarity Protection

```
Battery + ──►|──┐
         Diode │
               ├───► VIN
Battery - ─────┴───► GND
```

### Optional: Over-voltage Protection

```
Battery + ──[Fuse]──[Zener]──► VIN
Battery - ────────────────────► GND
                    ↓
                   GND
```

---

## 📊 Pin Allocation Summary

### ESP32 GPIO Usage

```
GPIO    Function         Component    Direction
──────────────────────────────────────────────────
0       Boot/Flash       -            Special
1       UART TX          -            Reserved
2       LED              Internal     Output
3       UART RX          -            Reserved
4       Free             -            Available
5       SD CS            SD Module    Output
12      Free             -            Available
13      Free             -            Available
14      Free             -            Available
15      Free             -            Available
16      GPS RX           GPS Module   Input
17      GPS TX           GPS Module   Output
18      SD SCK           SD Module    Output
19      SD MISO          SD Module    Input
21      OLED SDA         OLED         I/O
22      OLED SCL         OLED         Output
23      SD MOSI          SD Module    Output
25      Free             -            Available
26      Free             -            Available
27      Free             -            Available
32      Free             -            Available
33      Free             -            Available
34      Battery ADC      Voltage Div. Input
35      Free ADC         -            Available
36      Free ADC         -            Available
39      Free ADC         -            Available
```

### Available Pins for Expansion

```
Free GPIO Pins: 4, 12, 13, 14, 15, 25, 26, 27, 32, 33, 35, 36, 39

Can be used for:
- Additional sensors (temp, humidity, etc.)
- LED indicators
- Buttons
- Buzzer
- LoRa module
- GSM module
```

---

## ✅ Pre-Power Checklist

Before connecting power:

```
[ ] All connections match wiring diagram
[ ] No short circuits between VCC and GND
[ ] Correct voltage levels (3.3V vs 5V)
[ ] TX/RX connections are swapped
[ ] Battery polarity correct (+ to +, - to -)
[ ] Antenna connected to GPS module
[ ] SD card inserted and formatted
[ ] No loose wires or connections
[ ] Voltmeter readings correct
```

---

**Wiring Complete! Ready to Upload Code! 🚀**
