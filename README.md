# SolarDry — Smart Solar Agarbatti Drying & Monitoring System

**Course:** Rapid Prototyping for Engineers (`BSDL101` / `BFYSL001`) — RNSIT & ComedKares Innovation Hub  
**Team 10:** Leonhard Euler (`CSE-D`)  
**Faculty Guide:** Harsha T R  

![SolarDry Concept](assets/SolarDry_Slide1_AI_Concept.jpg)

---

## Team Members
| Name | USN |
|---|---|
| Gurudev V | `1RN26CS133-T` |
| H V Shreya | `1RN26CS177-T` |
| Prathyush C | `1RN26CS513-T` |
| Pruthvi N | `1RN26CS794-T` |
| Sadeen Qais | `1RN26CS603-T` |
| Sahil Gill | `1RN26CS598-T` |

---

## Problem Statement
> *How might we help rural women who make agarbatti at home dry their sticks quickly and evenly, so they save time and lose less stock?*

Home-based agarbatti artisans dry freshly rolled sticks outdoors on mats/trays. Sudden rain, dust, and uneven sunlight ruin batches (causing mould, breakage, and poor burn quality) while forcing artisans to watch trays all day instead of rolling or selling. Electric and gas dryers are too expensive to buy and run.

---

## Repository Structure

```text
SolarDry_Project/
├── README.md
├── .gitignore
├── assets/
│   ├── SolarDry_Slide1_AI_Concept.jpg        # Slide 1 hero product illustration
│   └── SolarDry_Wiring_Diagram.png           # NodeMCU + Tinkercad pin reference
├── docs/
│   └── One_Pager_Draft_5_Stages.md           # 5-stage One-Pager text & logo checklist
├── firmware/
│   └── SolarDry_ESP8266/
│       └── SolarDry_ESP8266.ino              # Production NodeMCU + DHT11 + Relay + ThingSpeak
└── simulation/
    └── tinkercad/
        ├── SolarDry_Tinkercad_Uno/
        │   └── SolarDry_Tinkercad_Uno.ino    # Tinkercad Arduino Uno simulation sketch
        └── Tinkercad_Setup_Guide.md          # Step-by-step Tinkercad wiring guide
```

---

## Wiring & Architecture

![SolarDry Wiring Diagram](assets/SolarDry_Wiring_Diagram.png)

| Component | ESP8266 (NodeMCU) Pin | Tinkercad Uno Equivalent | Purpose |
|---|---|---|---|
| **DHT11 Sensor** | `D2` (`GPIO4`) | `TMP36` (`A0`) + Pot (`A1`) | Temp & humidity sensing |
| **5V Relay Module (IN)** | `D5` (`GPIO14`) | `Pin 5` | Switches DC exhaust fan (`>= 65% RH` ON, `<= 58% RH` OFF) |
| **Red LED** (`220Ω`) | `D6` (`GPIO12`) | `Pin 6` | ON when chamber humidity is high / drying active |
| **Green LED** (`220Ω`) | `D7` (`GPIO13`) | `Pin 7` | ON when target dryness is reached |
| **SPST Switch** (to GND) | `D1` (`GPIO5`) | `Pin 2` | Closed = Manual Fan Boost override |

### Reserved CIMS Components (`CIMS-MXNGIJRW`)
- `ESP8266 WiFi Module` ×1, `Micro USB B Cable` ×1, `DHT11` ×1, `Breadboard Big` ×1, `Jumper Wires (M-F, M-M)`, `Red LED` ×1, `Green LED` ×1, `Resistors 220Ω` ×4, `SPST Switch` ×1.
- **Hardware Demo Additions:** `5V DC Exhaust Fan` ×1, `5V 1-Channel Relay Module` ×1, `USB Power Bank` (reliable indoor power at Demo-Day) + `5V–6V Solar Panel`, `4× Caster Wheels`, black absorber base & transparent top lid.

---

## Flashing Production Firmware
1. Open [firmware/SolarDry_ESP8266/SolarDry_ESP8266.ino](firmware/SolarDry_ESP8266/SolarDry_ESP8266.ino) in Arduino IDE.
2. Install libraries: **DHT sensor library** (Adafruit) and **ThingSpeak** (MathWorks).
3. Select **Board:** `NodeMCU 1.0 (ESP-12E Module)`.
4. Update `WIFI_SSID` / `WIFI_PASSWORD` if demonstrating outside ComedKares Hub (`learning center-1_2.4g`) — e.g., switch to your phone's 2.4 GHz hotspot for RNSIT Demo-Day.
5. Upload and view live telemetry on **ThingSpeak Channel `3593664`** (`Field 1`: Temp °C, `Field 2`: Humidity %, `Field 3`: Fan State).
