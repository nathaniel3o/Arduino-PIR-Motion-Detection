// PIR Motion Detection with Interrupt
// Arduino Uno

const int pirPin = 2;
const int ledPin = 8;

volatile bool motionDetected = false;

// Interrupt Service Routine
void detectMotion() {
  motionDetected = true;
}

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);

  Serial.begin(9600);

  // Attach interrupt to PIR sensor
  attachInterrupt(
    digitalPinToInterrupt(pirPin),
    detectMotion,
    RISING
  );

  Serial.println("Motion Detection System Ready");
}

void loop() {

  if (motionDetected) {
    motionDetected = false;

    digitalWrite(ledPin, HIGH);

    Serial.println("Motion Detected!");
  }

  // Turn LED off when no motion is detected
  if (digitalRead(pirPin) == LOW) {
    digitalWrite(ledPin, LOW);
  }
}