const uint8_t DAC_PIN = 25;
const uint8_t dacCodes[5] = {0, 64, 128, 192, 255}; 

void setup() {
Serial.begin(115200);
} 

void loop() {
for (int i = 0; i < 5; i++) {
uint8_t code = dacCodes[i];
dacWrite(DAC_PIN, code); 

Serial.print("DAC Code: ");
Serial.print(code);
Serial.print(" | Expected Voltage: ");
Serial.print((code / 255.0) * 3.3, 2);
Serial.println(" V"); 

delay(5000);
}
}