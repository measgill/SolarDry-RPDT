# SolarDry — Tinkercad Circuit Build Guide (Verified & Short-Circuit Safe)

> **Important:** Tinkercad Circuits does **not** have a native `NodeMCU ESP8266` or `DHT11` block. We use **Arduino Uno R3** + **TMP36** + **Potentiometer** (humidity simulator) + **NPN Transistor Relay Driver** + **Diode-Protected Solar Cell & 9V Battery** + **Relay SPDT** + **DC Motor (Fan)** + **Red/Green LEDs** + **Slide Switch**.
> **Live Verified Circuit (Viewable by Anyone with Link):** https://www.tinkercad.com/things/erELYRzj54d-solardry-v2-team-10-leonhard-euler
> **Collaborate / Edit Link:** https://www.tinkercad.com/things/erELYRzj54d/editel?returnTo=%2Fdashboard&sharecode=qxsT45aeGhPLCFadhnCuDyy0unPwttlPvLH_lpT83zI

---

## 1. Complete Component List (18 Parts)
1. **Arduino Uno R3** ×1
2. **Breadboard Small** ×1
3. **Temperature Sensor [TMP36]** ×1
4. **Potentiometer (250 kΩ)** ×1 *(simulates 0–100% RH)*
5. **Slideswitch** ×1 *(SPST Manual Fan Boost)*
6. **Relay SPDT (`LU-5-R`)** ×1
7. **NPN Transistor (BJT)** ×1 + **Resistor (`1 kΩ`)** ×1 *(protects Arduino `D5` from >20 mA coil current)*
8. **Diodes (`1N4007`)** ×3 *(1 flyback across relay coil + 2 anti-backflow diodes on Solar Cell & Battery)*
9. **Solar Cell (`5 V, 100 mA`)** ×1
10. **9V Battery** ×1
11. **DC Motor** ×1 *(exhaust fan)*
12. **LED (Red)** ×1 + **LED (Green)** ×1 + **Resistors (`220 Ω`)** ×2

---

## 2. Exact Short-Circuit-Safe Wiring Table

| Component | Pin | Connect To | Wire Color |
|---|---|---|---|
| **Arduino Uno** | `5V` | Breadboard `+` rail | Red |
| **Arduino Uno** | `GND` | Breadboard `-` rail | Black |
| **TMP36** | `Power` / `Vout` / `GND` | `+` rail / `A0` / `-` rail | Red / Blue / Black |
| **Potentiometer** | `Term 1` / `Wiper` / `Term 2` | `-` rail / `A1` / `+` rail | Black / Blue / Red |
| **Slideswitch** | `Common` / `Term 1` | `D2` / `-` rail | Purple / Black |
| **Red LED** | `Anode` / `Cathode` | `D6` → `220 Ω` → `Anode` / `-` rail | Yellow / Black |
| **Green LED** | `Anode` / `Cathode` | `D7` → `220 Ω` → `Anode` / `-` rail | Green / Black |
| **NPN Transistor + Relay Coil** | `D5` → `1 kΩ` → `Base` | `Emitter` → `-` rail; `Relay Term 5` → `+` rail; `Relay Term 8` → `Collector` | Orange / Black / Red |
| **Diode 1 (Flyback)** | `Cathode (band)` / `Anode` | `Relay Term 5` (`+`) / `Relay Term 8` (`Collector`) | Red / Orange |
| **Diode 2 (Solar Anti-Backflow)** | `Anode` / `Cathode (band)` | `Solar Cell +` / `Relay Common (Term 1)` | Red |
| **Diode 3 (Battery Anti-Backflow)** | `Anode` / `Cathode (band)` | `9V Battery +` / `Relay Common (Term 1)` | Red |
| **Load Return & Motor** | `Relay NO (Term 6)` / `DC Motor` | `NO` → `Motor Term 1`; `Solar -` & `Motor Term 2` → `9V Battery -` | Orange / Black |

> **Why NEVER connect Solar Cell directly to `+5V` / Battery `+` without Diodes:** Without anti-backflow diodes, a shaded solar panel pulls current backward from the battery/5V rail, wasting power and risking overheating or supply conflict. And without the NPN transistor + flyback diode, driving a relay coil directly from an MCU pin exceeds its `20 mA` pin limit and sends inductive voltage spikes back into the chip.
