const int TRIG_PIN = 16;
const int ECHO_PIN = 17;
const int MOTOR_PIN = 5;   // Vibration motor IN pin

float getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) return -1;

  return duration * 0.0343 / 2;
}

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(MOTOR_PIN, OUTPUT);
  digitalWrite(MOTOR_PIN, LOW); // Motor OFF at start
}

void loop() {

  float distance = getDistance();

  if (distance < 0) {

    Serial.println("No object detected");

    digitalWrite(MOTOR_PIN, LOW);

    delay(100);
    return;
  }

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // SAFE
  if (distance > 150) {

    Serial.println("SAFE");

    digitalWrite(MOTOR_PIN, LOW); // No vibration
    delay(100);
  }

  // WARNING
  else if (distance > 100) {

    Serial.println("WARNING");

    // Slow vibration
    digitalWrite(MOTOR_PIN, HIGH);
    delay(100);
    digitalWrite(MOTOR_PIN, LOW);
    delay(500);
  }

  // CLOSE
  else if (distance > 50) {

    Serial.println("CLOSE");

    // Faster vibration
    digitalWrite(MOTOR_PIN, HIGH);
    delay(150);
    digitalWrite(MOTOR_PIN, LOW);
    delay(150);
  }

  // DANGER
  else {

    Serial.println("DANGER");

    // Constant vibration
    digitalWrite(MOTOR_PIN, HIGH);
    delay(100);
  }
}
