/*
 * SolarDry — Tinkercad Simulation Version (Arduino Uno R3)
 * Team 10: Leonhard Euler (RNSIT CSE-D | BSDL101 / BFYSL001)
 *
 * Why this file exists:
 *   Tinkercad Circuits does not include NodeMCU ESP8266 or DHT11 natively.
 *   Use this sketch in Tinkercad to simulate the exact SolarDry logic:
 *     - TMP36 Temperature Sensor -> A0
 *     - Potentiometer (Humidity Simulator 0-100%) -> A1
 *     - Slide/SPST Switch (to GND) -> Pin 2 (Manual Fan Boost)
 *     - Relay IN (controls DC Motor / Fan) -> Pin 5
 *     - Red LED (+ 220 ohm) -> Pin 6 (Drying / Humid)
 *     - Green LED (+ 220 ohm) -> Pin 7 (Dry / Ready)
 */

const int TEMP_PIN      = A0;
const int HUMIDITY_PIN  = A1;
const int SWITCH_PIN    = 2;
const int RELAY_PIN     = 5;
const int RED_LED_PIN   = 6;
const int GREEN_LED_PIN = 7;

const float HUMIDITY_ON  = 65.0;
const float HUMIDITY_OFF = 58.0;

bool fanActive = false;

void setup() {
  Serial.begin(9600);
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, HIGH);
  Serial.println("=== SolarDry Tinkercad Simulation Ready ===");
}

void loop() {
  // Read TMP36 -> Temperature in C
  int rawTemp = analogRead(TEMP_PIN);
  float voltage = rawTemp * (5.0 / 1023.0);
  float tempC = (voltage - 0.5) * 100.0;

  // Read Potentiometer -> Simulated Humidity (0% to 100%)
  int rawHum = analogRead(HUMIDITY_PIN);
  float humidity = map(rawHum, 0, 1023, 0, 100);

  // SPST / Slide Switch closed to GND = Manual Boost
  bool manualBoost = (digitalRead(SWITCH_PIN) == LOW);

  if (manualBoost) {
    fanActive = true;
  } else if (!fanActive && humidity >= HUMIDITY_ON) {
    fanActive = true;
  } else if (fanActive && humidity <= HUMIDITY_OFF) {
    fanActive = false;
  }

  digitalWrite(RELAY_PIN, fanActive ? HIGH : LOW);
  digitalWrite(RED_LED_PIN, fanActive ? HIGH : LOW);
  digitalWrite(GREEN_LED_PIN, fanActive ? LOW : HIGH);

  Serial.print("Temp: ");
  Serial.print(tempC, 1);
  Serial.print(" C | Sim Humidity: ");
  Serial.print(humidity, 0);
  Serial.print("% | Mode: ");
  Serial.print(manualBoost ? "MANUAL" : "AUTO");
  Serial.print(" | Fan: ");
  Serial.println(fanActive ? "ON (Drying)" : "OFF (Ready)");

  delay(500);
}
