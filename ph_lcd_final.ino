#include <LiquidCrystal.h>

// Initialize LCD
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int phPin = A0;
const int samples = 20;

// Adjust these values based on your module
float neutralVoltage = 1.12;  // voltage when pH = 7
float sensitivity = 0.18;     // 0.18 V per pH unit

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.clear();
  lcd.print("W.A.V.E. pH Monitor");
  delay(1500);
  lcd.clear();
}

void loop() {
  float voltage = getAverageVoltage();
  float phValue = 7 + ((neutralVoltage - voltage) / sensitivity);

  // Limit range to 0–14
  if (phValue < 0) phValue = 0;
  if (phValue > 14) phValue = 14;

  // LCD output
  lcd.setCursor(0, 0);
  lcd.print("pH Value: ");
  lcd.print(phValue, 2);
  lcd.print("   ");  // clear residue

  // Serial Monitor output
  Serial.print("Voltage: ");
  Serial.print(voltage, 3);
  Serial.print(" V\tpH: ");
  Serial.println(phValue, 2);

  // --- Serial Plotter output (only pH value) ---
  Serial.print("pH:");
  Serial.println(phValue);

  delay(1000);
}

float getAverageVoltage() {
  unsigned long total = 0;
  for (int i = 0; i < samples; i++) {
    total += analogRead(phPin);
    delay(10);
  }
  float avg = total / (float)samples;
  float voltage = avg * (5.0 / 1023.0);
  return voltage;
}

