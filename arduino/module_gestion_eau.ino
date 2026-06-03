// Define the pin numbers for the ultrasonic sensor
const int triggerPin = 9;
const int echoPin = 10;
const int buzzerPin = 7;  // Buzzer pin

// Define variables
long duration;
int distance;
bool buzzerActive = false;
void setup() {
// Initialize serial communication
Serial.begin(9600);

// Set the trigger pin as an output and the echo pin as an input
pinMode(triggerPin, OUTPUT);
pinMode(echoPin, INPUT);
}

void loop() {
// Clear the trigger pin before sending a pulse
digitalWrite(triggerPin, LOW);
delayMicroseconds(2);

// Set the trigger pin high for 10 microseconds to send a pulse
digitalWrite(triggerPin, HIGH);
delayMicroseconds(10);
digitalWrite(triggerPin, LOW);

// Measure the duration of the echo pulse
duration = pulseIn(echoPin, HIGH, 30000); // timeout 30ms

if (duration == 0) {
  return;  // ❌ ignore invalid reading
}

// Calculate the distance in centimeters
distance = duration * 0.034 / 2;

// Print the distance to the serial monitor
Serial.print("Distance: ");
Serial.print(distance);
Serial.println(" cm");
  // If water level is 500 turn on the buzzer (using tone for passive buzzer)
if (Serial.available()) {
    char command = Serial.read();

    if (command == '1') {
        tone(buzzerPin, 1000);
    }
    else if (command == '0') {
        noTone(buzzerPin);
         pinMode(buzzerPin, INPUT); 
    }
}
 


}
