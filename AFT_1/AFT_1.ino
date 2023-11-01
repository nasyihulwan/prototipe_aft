#define ledRed 3
#define vibration 5

void setup() {
  Serial.begin(9600);
  Serial.print("test");
  pinMode(ledRed, OUTPUT);
  pinMode(vibration, OUTPUT);
}

void loop() {
  if (Serial.available() > 0) {
    char data = Serial.read();

    if (!data) Serial.end();

    if (data == '1') {
      digitalWrite(ledRed, HIGH);
      digitalWrite(vibration, HIGH);
      Serial.println("ON🔛");
    }

    if (data == '2') {
      digitalWrite(ledRed, LOW);
      digitalWrite(vibration, LOW);
      Serial.println("OFF📴");
    }
  }
}
