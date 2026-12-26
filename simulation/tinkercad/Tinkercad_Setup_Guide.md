# SolarDry — Tinkercad Circuit Build Guide (10-Minute Setup)

> **Important:** Tinkercad Circuits does **not** have a native `NodeMCU ESP8266` or `DHT11` block. Use **Arduino Uno R3** + **TMP36** + **Potentiometer** (humidity simulator) + **Relay SPDT** + **DC Motor (Fan)** + **Red/Green LEDs** + **Slide Switch**. This simulates 100% of the SolarDry control logic cleanly and lets you click **Start Simulation** live!

---

## 1. Parts to Drag onto Tinkercad Canvas
1. **Arduino Uno R3** ×1
2. **Breadboard Small** ×1
3. **Temperature Sensor [TMP36]** ×1
4. **Potentiometer (250 kΩ)** ×1 *(represents Humidity 0–100% RH)*
5. **Slide Switch** ×1 *(represents SPST Manual Boost switch)*
6. **Relay SPDT** ×1 *(drives the fan)*
7. **DC Motor** ×1 *(represents the 5V exhaust fan)*
8. **LED (Red)** ×1 + **LED (Green)** ×1
9. **Resistor (220 Ω)** ×2
10. **9V Battery** *(only for the motor load side of the Relay in Tinkercad, or connect 5V from a separate power supply)*

---

## 2. Exact Wiring Table (Tinkercad)

| Component | Pin | Connect To |
|---|---|---|
| **Arduino Uno** | `5V` | Breadboard `+` (Red rail) |
| **Arduino Uno** | `GND` | Breadboard `-` (Blue rail) |
| **TMP36** *(flat side facing you)* | Left pin (`Power`) | Breadboard `+` (`5V`) |
| **TMP36** | Middle pin (`Vout`) | Arduino `A0` |
| **TMP36** | Right pin (`GND`) | Breadboard `-` (`GND`) |
| **Potentiometer** *(Humidity Sim)* | Terminal 1 | Breadboard `-` (`GND`) |
| **Potentiometer** | Wiper (middle) | Arduino `A1` |
| **Potentiometer** | Terminal 2 | Breadboard `+` (`5V`) |
| **Slide Switch** *(Manual Boost)* | Common (middle) | Arduino `Pin 2` |
| **Slide Switch** | Terminal 1 | Breadboard `-` (`GND`) |
| **Red LED** | Anode (bent/long leg) | Arduino `Pin 6` → `220Ω` resistor → Anode |
| **Red LED** | Cathode (short leg) | Breadboard `-` (`GND`) |
| **Green LED** | Anode | Arduino `Pin 7` → `220Ω` resistor → Anode |
| **Green LED** | Cathode | Breadboard `-` (`GND`) |
| **Relay SPDT** *(Coil)* | Terminal 5 (Coil 1) | Arduino `Pin 5` |
| **Relay SPDT** *(Coil)* | Terminal 8 (Coil 2) | Breadboard `-` (`GND`) |
| **Relay SPDT + DC Motor** *(Load)* | Common (Term 1 / 6) | `9V Battery +` (or `5V` rail) |
| **Relay SPDT + DC Motor** *(Load)* | Normally Open (`NO`) | `DC Motor Terminal 1` |
| **DC Motor** | `Terminal 2` | `9V Battery -` (or `GND` rail) |

*(Tip: Double-check the Tinkercad `Relay SPDT` pin hover labels—hover over each pin to confirm which two are the **Coil**, **Common**, and **NO (Normally Open)** terminals.)*

---

## 3. Code & Live Demo Test
1. Click **Code** → switch dropdown from `Blocks` to **`Text`**.
2. Paste the entire contents of `SolarDry_Tinkercad_Uno.ino`.
3. Click **Start Simulation** and open **Serial Monitor**:
   - Turn the **Potentiometer** above `65%` → **Relay clicks**, **DC Motor spins**, **Red LED lights up**, **Green LED turns OFF**.
   - Turn the **Potentiometer** below `58%` → **Motor stops**, **Green LED lights up** (*Dry / Ready*).
   - Flip the **Slide Switch** → **Manual Boost forces the fan ON** immediately.
4. Export/Share the Tinkercad link + screenshot into Gurudev's GitHub repo!
