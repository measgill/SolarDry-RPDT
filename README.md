# SolarDry — Smart Solar Agarbatti Drying & Monitoring System

**Course:** Rapid Prototyping for Engineers (`BSDL101` / `BFYSL001`) — RNSIT & ComedKares Innovation Hub  
**Team 10:** Leonhard Euler (`CSE-D`)  
**Faculty Guide:** Harsha T R  

![SolarDry Concept|700](SolarDry_Slide1_AI_Concept.jpg)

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

## Files in This Project
* **`SolarDry_3D_Interactive_Simulator.html`** — Interactive 3D simulator of the exact `3 mm` acrylic kit (`A1–D3`) + `Arduino Uno R3` + live humidity/pot/SPST simulation & exploded view
* **`SolarDry_Arduino_Uno_DHT11.ino`** — Arduino Uno R3 + real `DHT11` + `10kΩ` pot + `5V Relay` + `Red/Green LEDs` + `SPST` firmware
* **`SolarDry_Assembly_and_Uno_Wiring_Guide.pdf`** — Printable 2-page step-by-step acrylic gluing & Uno wiring guide
* **`SolarDry_ESP8266.ino`** — NodeMCU (`ESP8266`) + `DHT11` + `5V Relay` + `Red/Green LEDs` + `SPST Switch` + ThingSpeak (`3593664`) firmware
* **`SolarDry_Tinkercad_Uno.ino`** — Tinkercad Arduino Uno simulation sketch (`TMP36` + Potentiometer humidity sim)
* **`Tinkercad_Setup_Guide.md`** — Step-by-step Tinkercad wiring guide
* **`SolarDry_Tinkercad_Screenshot.png`** — Verified live Tinkercad circuit simulation screenshot
* **`SolarDry_LaserCut_3mm_Acrylic.dxf`** — Kerf-compensated AutoCAD `R2000` DXF for `3 mm` cast acrylic (`CUT` + `ENGRAVE` layers)
* **`SolarDry_LaserCut_Layout_Preview.png`** — Visual laser-cut sheet layout preview (`688 × 484 mm`)
* **`LASERCUT_README.md`** — Parts list, adhesive/ventilation safety, and step-by-step laser-cut assembly guide
* **`SolarDry_3D_CAD_Viewer.html`** — Interactive 3D CAD viewer (open in Chrome/Safari to orbit & explode all parts)
* **`SolarDry_3D_CAD_Dimensions_Sheet.png`** — Exact millimeter blueprint for 3D printing (`220×220 mm` bed)
* **`SolarDry_3D_Enclosure_Box.stl`**, **`SolarDry_3D_Top_Lid.stl`**, **`SolarDry_3D_Stick_Rack.stl`**, **`SolarDry_3D_Compact_Packer.stl`** — Watertight 3D-printable STL files
* **`SolarDry_Wiring_Diagram.png`** — NodeMCU & Tinkercad pin reference diagram
* **`SolarDry_Cabinet_Assembly_Diagram.png`** — Physical box cutout & mechanical assembly figure
* **`SolarDry_Physical_Wiring_Figure.png`** — Bench wiring figure (ESP8266 + Relay Module + Diode-safe Solar/Battery)
* **`SolarDry_Cardboard_Prototype_Reference.jpg`** — Target cardboard prototype build reference photo
* **`SolarDry_Build_Walkthrough.mp4`** — 10-minute narrated full-HD build walkthrough video
* **`SolarDry_Slide1_AI_Concept.jpg`** — Slide 1 hero product illustration
* **`One_Pager_Draft_5_Stages.md`** — 5-stage One-Pager writeup & logo checklist

### Live Tinkercad Simulation
* **Tinkercad Share Link (Anyone with link can view):** [Open SolarDry v2 in Tinkercad](https://www.tinkercad.com/things/erELYRzj54d-solardry-v2-team-10-leonhard-euler)
* **Tinkercad Collaborate Link (Edit):** [Edit SolarDry v2 in Tinkercad](https://www.tinkercad.com/things/erELYRzj54d/editel?returnTo=%2Fdashboard&sharecode=qxsT45aeGhPLCFadhnCuDyy0unPwttlPvLH_lpT83zI)

![SolarDry Tinkercad Circuit](SolarDry_Tinkercad_Screenshot.png)

---

## Wiring & Architecture

![SolarDry Wiring Diagram](SolarDry_Wiring_Diagram.png)

| Component | ESP8266 (NodeMCU) Pin | Tinkercad Uno Equivalent | Purpose |
|---|---|---|---|
| **DHT11 Sensor** | `D2` (`GPIO4`) | `TMP36` (`A0`) + Pot (`A1`) | Temp & humidity sensing |
| **5V Relay Module (IN)** | `D5` (`GPIO14`) | `Pin 5` | Switches DC exhaust fan (`>= 65% RH` ON, `<= 58% RH` OFF) |
| **Red LED** (`220Ω`) | `D6` (`GPIO12`) | `Pin 6` | ON when chamber humidity is high / drying active |
| **Green LED** (`220Ω`) | `D7` (`GPIO13`) | `Pin 7` | ON when target dryness is reached |
| **SPST Switch** (to GND) | `D1` (`GPIO5`) | `Pin 2` | Closed = Manual Fan Boost override |

### Reserved CIMS Components (`CIMS-MXNGIJRW`)
- `ESP8266 WiFi Module` ×1, `Micro USB B Cable` ×1, `DHT11` ×1, `Breadboard Big` ×1, `Jumper Wires (M-F, M-M)`, `Red LED` ×1, `Green LED` ×1, `Resistors 220Ω` ×4, `SPST Switch` ×1.
- **Hardware Demo Additions (Short-Circuit Safe):** `5V DC Brushless Fan` ×1, `5V 1-Channel Optocoupler Relay Module` ×1 (or bare relay + `BC547/2N2222` NPN + `1 kΩ` + `1N4007` flyback diode), `USB Power Bank` (ESP8266 5V USB power) + `5V–6V Solar Panel` + `9V/6V Fan Battery` + **2× `1N4007` anti-backflow diodes**, `4× Caster Wheels`, black absorber base & transparent top lid.

---

## Flashing Production Firmware
1. Open [SolarDry_ESP8266.ino](./SolarDry_ESP8266.ino) in Arduino IDE.
2. Install libraries: **DHT sensor library** (Adafruit) and **ThingSpeak** (MathWorks).
3. Select **Board:** `NodeMCU 1.0 (ESP-12E Module)`.
4. Update `WIFI_SSID` / `WIFI_PASSWORD` if demonstrating outside ComedKares Hub (`learning center-1_2.4g`) — e.g., switch to your phone's 2.4 GHz hotspot for RNSIT Demo-Day.
5. Upload and view live telemetry on **ThingSpeak Channel `3593664`** (`Field 1`: Temp °C, `Field 2`: Humidity %, `Field 3`: Fan State).
