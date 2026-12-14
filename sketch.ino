
/*
  AUTOMATIC ROOM LIGHTING SYSTEM
  Arduino Uno + HC-SR04 + 3 LEDs

  Detection distance: 100 cm
  Lights OFF: Immediately when object moves
  beyond 100 cm or no echo is received.
*/

const int trigPin = 2;
const int echoPin = 3;

const int redLED = 8;
const int greenLED = 9;
const int blueLED = 10;

const int detectionDistance = 100;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(blueLED, OUTPUT);

  Serial.println("Automatic Room Lighting Started");
}

void loop() {

  // Send ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read sensor response
  unsigned long duration = pulseIn(echoPin, HIGH, 30000);

  float distance = duration * 0.0343 / 2;

  // Check detection
  bool personDetected =
      (duration > 0 && distance <= detectionDistance);

  // Control all three LEDs
  if (personDetected) {

    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, HIGH);
    digitalWrite(blueLED, HIGH);

    Serial.println("Object detected - LIGHTS ON");

  } else {

    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, LOW);
    digitalWrite(blueLED, LOW);

    Serial.println("No object nearby - LIGHTS OFF");
  }

  // Display distance
  Serial.print("Distance: ");

  if (duration == 0) {
    Serial.println("No echo");
  } else {
    Serial.print(distance);
    Serial.println(" cm");
  }

  delay(100);
}
