#include <SoftwareSerial.h>

// HC-05 TX -> 10, HC-05 RX -> 11 via voltage divider
SoftwareSerial bt(10, 11);

const int RELAY_PIN = 13;
const int BUZZ_PIN  = 7;

const bool RELAY_ACTIVE_LOW = true;
const int RELAY_ON  = RELAY_ACTIVE_LOW ? LOW  : HIGH;
const int RELAY_OFF = RELAY_ACTIVE_LOW ? HIGH : LOW;

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZ_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, RELAY_OFF);
  digitalWrite(BUZZ_PIN, LOW);

  Serial.begin(115200);
  bt.begin(38400);

  Serial.println("BT tolerant control ready @38400. Send '1'/'0' or 'x'/'y'.");
}

void loop() {

  if (bt.available()) {
    char c = bt.read();

    Serial.print("BT recv: ");
    Serial.print(c);
    Serial.print("  ASCII:");
    Serial.println((int)c);

    // Echo back so phone sees what arrived
    bt.print("ECHO: ");
    bt.print(c);
    bt.print("  ASCII:");
    bt.println((int)c);

    // Accept either 1/0 or x/y (and uppercase)
    if (c == '1' || c == 'x' || c == 'X') {
      Serial.println("LOCK -> ON 3s");
      digitalWrite(RELAY_PIN, RELAY_ON);
      tone(BUZZ_PIN, 1000);
      delay(3000);
      digitalWrite(RELAY_PIN, RELAY_OFF);
      noTone(BUZZ_PIN);
      Serial.println("LOCK done");
    }
    else if (c == '0' || c == 'y' || c == 'Y') {
      Serial.println("UNLOCK -> short beep");
      digitalWrite(RELAY_PIN, RELAY_OFF);
      tone(BUZZ_PIN, 1500);
      delay(800);
      noTone(BUZZ_PIN);
      Serial.println("UNLOCK done");
    }
    else {
      Serial.println("Unknown cmd. (accepted: 1/0 or x/y)");
    }
  }

  // optional: forward PC -> phone
  if (Serial.available()) {
    bt.write(Serial.read());
  }
}
