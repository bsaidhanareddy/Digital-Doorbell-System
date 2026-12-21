// Basic Digital Doorbell - Arduino Uno
const int BUTTON = 2;
const int BUZZER = 8;
const int LED = 13;

bool lastReading = HIGH;
bool buttonState = HIGH;
unsigned long lastChange = 0;
unsigned long visitors = 0;
unsigned long pending = 0;

int ringStep = 0; // 0 = idle, 1 = ding, 2 = dong, 3 = short pause
unsigned long noteTime = 0;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
  Serial.println("Digital Doorbell Ready");
  Serial.println("Visitor count: 0");
}

void loop() {
  unsigned long now = millis();
  bool reading = digitalRead(BUTTON);

  // Wait until the button is stable for 50 ms (debouncing).
  if (reading != lastReading) {
    lastChange = now;
    lastReading = reading;
  }
  if (now - lastChange >= 50 && reading != buttonState) {
    buttonState = reading;
    if (buttonState == LOW) {
      visitors++;
      pending++;
      Serial.print("Doorbell activated | Visitor count: ");
      Serial.println(visitors);
    }
  }

  // Play a two-note ding-dong without blocking button detection.
  if (ringStep == 0 && pending > 0) {
    pending--;
    digitalWrite(LED, HIGH);
    tone(BUZZER, 1047, 800);
    noteTime = now;
    ringStep = 1;
  } else if (ringStep == 1 && now - noteTime >= 900) {
    tone(BUZZER, 784, 1200);
    noteTime = now;
    ringStep = 2;
  } else if (ringStep == 2 && now - noteTime >= 1200) {
    digitalWrite(LED, LOW);
    noTone(BUZZER);
    noteTime = now;
    ringStep = 3;
  } else if (ringStep == 3 && now - noteTime >= 100) {
    ringStep = 0;
  }
}
