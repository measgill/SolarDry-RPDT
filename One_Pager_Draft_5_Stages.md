# SolarDry — Mandatory One-Pager Draft (All 5 Product Stages)

**Institution:** RNS Institute of Technology (`CSE-D` | Mysore Road Hub)  
**Course:** Rapid Prototyping for Engineers (`BSDL101` / `BFYSL001`)  
**Team 10:** Leonhard Euler  
**Faculty Guide:** Harsha T R  
**Members:** Gurudev V (`1RN26CS133-T`), H V Shreya (`1RN26CS177-T`), Prathyush C (`1RN26CS513-T`), Pruthvi N (`1RN26CS794-T`), Sadeen Qais (`1RN26CS603-T`), Sahil Gill (`1RN26CS598-T`)  
**Required Logos Checklist (Mandatory per Dec 21 Notice):**
- [ ] RNSIT College Logo
- [ ] ComedKares Innovation Hub Logo
- [ ] ERA Foundation Logo
- [ ] Mentor View Access Enabled on Submission

---

## Stage 1: Empathize & Research (User & Problem Context)
Home-based rural women artisans who roll agarbatti (incense) sticks rely on open sun drying on mats and trays in courtyards and rooftops. Sudden rain showers, dust, humidity, and uneven sunlight force artisans to watch trays all day—taking time away from rolling or selling—and damp sticks grow mould, break, or burn poorly, causing wasted powder, binder, and lost income. Existing electric/gas ovens and commercial dryers are too expensive and bulky for small home units, while basic solar dryers lack drying-status indicators.

## Stage 2: Define (Problem Statement)
**How might we help rural women who make agarbatti at home dry their sticks quickly and evenly, so they save time and lose less stock?**

Key design constraints:
- Must protect sticks from rain, dust, and humidity without constant supervision.
- Low-cost, zero-grid-dependency (solar-assisted), easy to move and maintain.
- Clear visual/phone indication of drying progress.

## Stage 3: Ideate (Crazy 8 & Concept Selection)
Through Crazy 8 ideation, Team Leonhard Euler explored 8 concepts: (1) Covered drying rack, (2) Roll-away tray cart, (3) Black solar air collector, (4) Rooftop ventilator, (5) DC fans across trays, (6) Humidity-triggered fan, (7) Phone drying alert, and (8) Compact packaging add-on. We combined the strongest ideas into **SolarDry**: a wheeled, covered solar drying cabinet with raised cross-flow trays, an automated humidity-triggered exhaust fan, LED indicators, and live IoT telemetry.

## Stage 4: Prototype (Architecture & Hardware Build)
- **Thermal & Mechanical:** Matte-black interior absorber bed + angled transparent greenhouse lid heats incoming air; warm air passes over raised mesh trays holding the agarbatti sticks while an upper exhaust fan expels moist air. Four caster wheels allow the entire unit to be rolled under shelter immediately during rain.
- **Electronics & IoT (`CIMS-MXNGIJRW` + Relay/Fan):**
  - **Controller:** NodeMCU `ESP8266`
  - **Sensor:** `DHT11` temperature & humidity sensor (`D2`)
  - **Actuation & Status:** `5V Relay` (`D5`) triggers the DC exhaust fan via humidity hysteresis (`>= 65% RH` ON, `<= 58% RH` OFF); `Red LED` (`D6`) indicates active drying, `Green LED` (`D7`) indicates dry/ready state, and an `SPST Switch` (`D1`) provides manual boost override.
  - **Cloud Monitoring:** Live temperature, humidity, and fan state uploaded every 15s to **ThingSpeak** (Channel `3593664`) for phone viewing.

## Stage 5: Test, Validation & Next Steps
- **Digital Simulation:** Verified threshold hysteresis, LED state transitions, SPST manual override, and relay-fan switching in Tinkercad (Arduino Uno + TMP36 + humidity potentiometer equivalent) and on ESP8266 firmware.
- **Known Limitations & Future Scope:** A single `DHT11` (`±5% RH`) serves as an air-humidity proxy; Phase 2 will add dual-sensor (ambient vs. chamber) differential humidity sensing, a rechargeable solar-battery charge controller, and a side-mounted stick-bundling/compact packaging guide.
