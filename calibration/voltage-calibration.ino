const int LEM_PIN = 34;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  // Optional: tighten ADC range on ESP32
  // analogSetPinAttenuation(LEM_PIN, ADC_11db);
}

void loop() {
  // Average several samples to reduce noise
  long sum = 0;
  const int N = 100;
  for (int i = 0; i < N; i++) {
    sum += analogRead(LEM_PIN);
    delayMicroseconds(200);
  }
  int avg = sum / N;
  
  float v_adc = (avg * 3.3) / 4095.0;
  
  Serial.print("Raw avg: "); Serial.print(avg);
  Serial.print("  V_adc: "); Serial.println(v_adc, 4);
  
  delay(500);
  
}