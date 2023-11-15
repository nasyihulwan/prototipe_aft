#define vibration 14
#define led 27

void setup() {
  Serial.begin(9600);
  Serial.print("test");
  pinMode(vibration, OUTPUT);
  pinMode(led, OUTPUT);
}

void loop() {
  if (Serial.available() > 0) {
    char data = Serial.read();
    
    if (!data) Serial.end();

    if (data == '1') {
      digitalWrite(vibration, HIGH);
      digitalWrite(led, HIGH);
      Serial.println("ON🔛");
    }

    if (data == '2') {
      digitalWrite(vibration, LOW);
      digitalWrite(led, LOW);
      Serial.println("OFF📴");
    }

    delay(100);
  }
}

