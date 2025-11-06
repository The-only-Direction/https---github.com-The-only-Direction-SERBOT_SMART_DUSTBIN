 #include <Servo.h>

// Pin configuration
const int rightSensor = 9;      // IR sensor
const int trigPin1 = 2;          // First Ultrasonic trigger (obstacle)
const int echoPin1 = 3;          // First Ultrasonic echo
const int trigPin2 = 12;         // Second Ultrasonic trigger (level)
const int echoPin2 = 13;         // Second Ultrasonic echo
const int gasSensor = A0;       // Gas sensor
const int servoPinGas = 10;     // Servo for gas
const int servoPinLevel = 11;   // Servo for level

// Motor pins
const int leftMotorForward = 7;
const int leftMotorBackward = 6;
const int rightMotorForward = 5;
const int rightMotorBackward = 4;

Servo servoGas;
Servo servoLevel;

void setup() {
// Motor pins
pinMode(leftMotorForward, OUTPUT);
pinMode(leftMotorBackward, OUTPUT);
pinMode(rightMotorForward, OUTPUT);
pinMode(rightMotorBackward, OUTPUT);

// Sensor pins
pinMode(rightSensor, INPUT);
pinMode(trigPin1, OUTPUT);
pinMode(echoPin1, INPUT);
pinMode(trigPin2, OUTPUT);
pinMode(echoPin2, INPUT);

// Servos
servoGas.attach(servoPinGas);
servoGas.write(0);  // initial closed
servoLevel.attach(servoPinLevel);
servoLevel.write(0);  // initial closed

Serial.begin(9600);
}

void loop() {
int irValue = digitalRead(rightSensor);
long distanceObstacle = getDistance(trigPin1, echoPin1);
long distanceLevel = getDistance(trigPin2, echoPin2);
int gasValue = analogRead(gasSensor);
int servoGasPos, servoLevelPos;

// Gas detection → control servo
if (gasValue > 400  || distanceObstacle<20) {
servoGas.write(90);
servoGasPos = 90;
} else {
servoGas.write(0);
servoGasPos = 0;
}

// Level detection → control servo
if (distanceLevel < 5) {  // example threshold for full level
servoLevel.write(90);
servoLevelPos = 90;servoGas.write(90);
} else {
servoLevel.write(0);
servoLevelPos = 0;
}

// Stop robot if obstacle too close
if (distanceObstacle < 20) {
stopMotors();
} else {
// Line following
if (irValue == HIGH) {
moveForward();
} else {
stopMotors();
}
}

// Serial print all sensor and servo values
Serial.print("IR Sensor: "); Serial.print(irValue);
Serial.print(" | Obstacle Distance: "); Serial.print(distanceObstacle); Serial.print(" cm");
Serial.print(" | Level Distance: "); Serial.print(distanceLevel); Serial.print(" cm");
Serial.print(" | Gas: "); Serial.print(gasValue);
Serial.print(" | Servo Gas: "); Serial.print(servoGasPos);
Serial.print(" | Servo Level: "); Serial.println(servoLevelPos);

delay(200);
}

// Function to read distance from ultrasonic sensor
long getDistance(int trigPin, int echoPin) {
digitalWrite(trigPin, LOW);
delayMicroseconds(2);
digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);
long duration = pulseIn(echoPin, HIGH);
long distance = duration * 0.034 / 2;  // cm
return distance;
}

// Motor control functions
void moveForward() {
digitalWrite(leftMotorForward, HIGH);
digitalWrite(leftMotorBackward, LOW);
digitalWrite(rightMotorForward, HIGH);
digitalWrite(rightMotorBackward, LOW);
}

void stopMotors() {
digitalWrite(leftMotorForward, LOW);
digitalWrite(leftMotorBackward, LOW);
digitalWrite(rightMotorForward, LOW);
digitalWrite(rightMotorBackward, LOW);
}
