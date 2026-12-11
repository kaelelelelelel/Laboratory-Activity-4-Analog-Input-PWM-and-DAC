const uint8_t POT_PIN = 35;
const uint8_t LED_PIN = 19; 

void setup() {
Serial.begin(115200);
pinMode(LED_PIN, OUTPUT);
} 

void loop() {
int rawValue = analogRead(POT_PIN);
int pwmDuty = map(rawValue, 0, 4095, 0, 255); 

analogWrite(LED_PIN, pwmDuty); 

Serial.print("ADC Raw: ");
Serial.print(rawValue);
Serial.print(" | PWM Duty (0-255): ");
Serial.println(pwmDuty); 

delay(400);
}