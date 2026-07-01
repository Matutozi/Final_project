const int CURRENT_PIN_1 = 34;
const int CURRENT_PIN_2 = 35;

// === Calibration values ===
// V_ZERO is the ADC voltage when current is zero (the virtual ground)
// It will be measured automatically at startup, but you can hardcode later.
float V_ZERO_1 = 1.0;   // Placeholder, updated at startup
float V_ZERO_2 = 1.0;   // Placeholder, updated at startup

// SENSITIVITY = amps of primary current per volt of ADC reading
// For LA 25-P: 1:1000 ratio, so 1 A primary = 1 mA secondary.
// If your burden resistor Rm = 100 ohm, then 1 mA * 100 ohm = 0.1 V per amp.
// So SENSITIVITY = 1 A / 0.1 V = 10 A/V.
// This is a placeholder, adjust after calibration.
const float SENSITIVITY_1 = 10.0;   // A per volt
const float SENSITIVITY_2 = 10.0;   // A per volt

// Helper: read averaged voltage from a pin
float readVoltage(int pin) {
  long sum = 0;
  const int N = 100;
  for (int i = 0; i < N; i++) {
    sum += analogRead(pin);
    delayMicroseconds(200);
  }
  int avg = sum / N;
  return (avg * 3.3) / 4095.0;
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  delay(2000);  // Let supplies settle
  
  Serial.println("=== CURRENT SENSOR ===");
  Serial.println("Measuring zero-current baseline...");
  Serial.println("(make sure current is OFF or rheostat at max resistance)");
  delay(3000);
  
  // Take multiple readings and average to get a stable zero point
  float zsum1 = 0, zsum2 = 0;
  const int Z = 20;
  for (int i = 0; i < Z; i++) {
    zsum1 += readVoltage(CURRENT_PIN_1);
    zsum2 += readVoltage(CURRENT_PIN_2);
  }
  V_ZERO_1 = zsum1 / Z;
  V_ZERO_2 = zsum2 / Z;
  
  Serial.print("V_ZERO_1 = "); Serial.print(V_ZERO_1, 4); Serial.println(" V");
  Serial.print("V_ZERO_2 = "); Serial.print(V_ZERO_2, 4); Serial.println(" V");
  Serial.println();
  Serial.println("Now measuring current. Turn on load / lower rheostat.");
  Serial.println();
}

void loop() {
  float v1 = readVoltage(CURRENT_PIN_1);
  float v2 = readVoltage(CURRENT_PIN_2);
  
  // Convert to current
  float current_1 = (v1 - V_ZERO_1) * SENSITIVITY_1;
  float current_2 = (v2 - V_ZERO_2) * SENSITIVITY_2;
  
  // Never report negative current (would just be noise below zero)
  if (current_1 < 0) current_1 = -current_1;  // Take absolute value for AC
  if (current_2 < 0) current_2 = -current_2;
  
  Serial.print("S1: V="); Serial.print(v1, 4);
  Serial.print(" I="); Serial.print(current_1, 3); Serial.print(" A");
  Serial.print("   |   ");
  Serial.print("S2: V="); Serial.print(v2, 4);
  Serial.print(" I="); Serial.print(current_2, 3); Serial.println(" A");
  
  delay(500);
}