/*
 * SolarDry — Arduino Uno R3 + Real DHT11 Production Sketch
 * Team 10: Leonhard Euler (RNSIT CSE-D | BSDL101 / BFYSL001)
 *
 * Matches the exact components on the table:
 *   - Arduino Uno R3
 *   - DHT11 Sensor (3-pin blue PCB) -> Pin 4  (VCC -> 5V, GND -> GND)
 *   - 10k Potentiometer (optional threshold knob) -> A0 (outer pins: 5V & GND)
 *   - SPST Rocker Switch (to GND)   -> Pin 2  (Closed = Manual Fan Boost)
 *   - Blue 5V Relay Module (IN)     -> Pin 5  (VCC -> 5V, GND -> GND)
 *   - Red LED (+ 220 ohm to GND)    -> Pin 6  (ON = Humid / Drying Active)
 *   - Green LED (+ 220 ohm to GND)  -> Pin 7  (ON = Sticks Dry / Ready)
 *
 * Libraries needed in Arduino IDE:
 *   - "DHT sensor library" by Adafruit (+ "Adafruit Unified Sensor")
 * Board: Arduino Uno
 */

#include <DHT.h>

#define DHTPIN         4      // Digital Pin 4 -> DHT11 DATA
#define DHTTYPE        DHT11
#define POT_PIN        A0     // Optional 10k Potentiometer (sets threshold 45%-85% RH)
#define SWITCH_PIN     2      // SPST Rocker Switch to GND (INPUT_PULLUP)
#define RELAY_PIN      5      // Blue 5V Relay Module IN
#define RED_LED_PIN    6      // Drying / High Humidity LED
#define GREEN_LED_PIN  7      // Dry / Ready LED

// Most blue 5V 1-channel relay boards turn ON when IN = LOW.
// If your fan turns ON when Green LED is lit instead of Red, change true -> false.
#define RELAY_ACTIVE_LOW true

// Set false if you did NOT wire the 10k potentiometer to A0 (uses fixed 65% threshold).
#define USE_POT_THRESHOLD true

DHT dht(DHTPIN, DHTTYPE);
bool fanActive = false;

void setRelay(bool on) {
  if (RELAY_ACTIVE_LOW) {
    digitalWrite(RELAY_PIN, on ? LOW : HIGH);
  } else {
    digitalWrite(RELAY_PIN, on ? HIGH : LOW);
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  setRelay(false);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, HIGH);

  dht.begin();
  Serial.println("=== SolarDry (Arduino Uno + DHT11) Ready ===");
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity    = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11 read failed! Check VCC(5V), GND, DATA(Pin 4).");
    digitalWrite(RED_LED_PIN, !digitalRead(RED_LED_PIN));
    delay(1500);
    return;
  }

  // Compute ON threshold (either from 10k pot 45%..85% or fixed 65%)
  float humOn = 65.0;
  if (USE_POT_THRESHOLD) {
    int rawPot = analogRead(POT_PIN);
    humOn = map(rawPot, 0, 1023, 45, 85);
  }
  float humOff = humOn - 5.0;  // 5% hysteresis prevents relay chatter

  bool manualBoost = (digitalRead(SWITCH_PIN) == LOW);

  if (manualBoost) {
    fanActive = true;
  } else if (!fanActive && humidity >= humOn) {
    fanActive = true;
  } else if (fanActive && humidity <= humOff) {
    fanActive = false;
  }

  setRelay(fanActive);
  digitalWrite(RED_LED_PIN, fanActive ? HIGH : LOW);
  digitalWrite(GREEN_LED_PIN, fanActive ? LOW : HIGH);

  Serial.print("Temp: ");
  Serial.print(temperature, 1);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity, 1);
  Serial.print("% (Trigger >= ");
  Serial.print(humOn, 0);
  Serial.print("%) | Mode: ");
  Serial.print(manualBoost ? "MANUAL BOOST" : "AUTO");
  Serial.print(" | Fan: ");
  Serial.println(fanActive ? "ON (Red LED)" : "OFF (Green LED)");

  delay(1500);
}
