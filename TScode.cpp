const int PIN_CS_RTH = 10;   // CS_Rth -> J15
const int PIN_MISO   = 12;   // MISO   -> J15 (from RN2 Pin 7 / U9 Pin 5 SDO)
const int PIN_SCLK   = 13;   // SCLK   -> J15

const float VREF_VOLTS = 5.000; // VDD / reference voltage scale

uint16_t readADS7883Raw14() {
  uint16_t raw14 = 0;

  digitalWrite(PIN_CS_RTH, LOW);
  delayMicroseconds(5);

  for (int i = 0; i < 14; i++) {
    digitalWrite(PIN_SCLK, LOW);
    delayMicroseconds(5);

    digitalWrite(PIN_SCLK, HIGH);
    delayMicroseconds(5);

    int bitVal = digitalRead(PIN_MISO) ? 1 : 0;
    raw14 = (raw14 << 1) | bitVal;
  }

  digitalWrite(PIN_SCLK, LOW);
  delayMicroseconds(5);
  digitalWrite(PIN_CS_RTH, HIGH);
  delayMicroseconds(10);

  return raw14;
}

void printBits14(uint16_t val) {
  for (int b = 13; b >= 0; b--) {
    Serial.print((val >> b) & 0x01);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_CS_RTH, OUTPUT);
  pinMode(PIN_SCLK, OUTPUT);
  pinMode(PIN_MISO, INPUT);

  digitalWrite(PIN_CS_RTH, HIGH);
  digitalWrite(PIN_SCLK, LOW);

  delay(200);
  Serial.println("ADS7883 Test Ready");
}

void loop() {
  uint16_t raw14 = readADS7883Raw14();

  // Direct 12-bit mask when bit alignment already matches 2.466 V scale
  uint16_t adc12 = raw14 & 0x0FFF;
  float voltage  = (adc12 / 4095.0f) * VREF_VOLTS;

  Serial.print("Raw14: ");
  printBits14(raw14);
  Serial.print(" (");
  Serial.print(raw14);
  Serial.print(") | ADC12: ");
  Serial.print(adc12);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 3);
  Serial.println(" V");

  delay(500);
}
