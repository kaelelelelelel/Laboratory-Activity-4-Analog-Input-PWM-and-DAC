const uint8_t POT_PIN = 35; 

void setup() {
Serial.begin(115200);
} 

void loop() {
int rawValue = analogRead(POT_PIN);
Serial.print("ADC Raw: ");
Serial.println(rawValue);
delay(500);
}