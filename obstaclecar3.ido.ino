#include <Servo.h>

#define trigPin 12 //sends an ultrasonic pulse
#define echoPin 7  //receives ultrasonic pulse
#define IN1 9
#define IN2 10
#define IN3 3
#define IN4 4
#define ENA 5   // Enable pin for left motor
#define ENB 6   // Enable pin for right motor
#define servoPin 11  // Servo motor pin

Servo myServo;  // Create servo object
int distance;
long duration;
int k;
void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
myServo.attach(servoPin);
  
  Serial.begin(9600);
}
  


void loop() {
  myServo.write(90);
  //initial position is servo straight with tires straight  
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;  // Convert time to distance

  Serial.print("Distance: ");
  Serial.println(distance);
if(distance>7){
  moveForward();
}
else{
  scanForPath();
}
}

//Function for Ultrasonic sensor to measure distance 
void measureDist(){digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;  // Convert time to distance

  Serial.print("Distance: ");
  Serial.println(distance);
}

// Function to move forward
void moveForward() {
  analogWrite(ENA,
  180);  
  analogWrite(ENB, 180);
  
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Function to move backward
void moveBackward() {
  analogWrite(ENA, 180);
  analogWrite(ENB, 180);
  
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Function to turn right
void turnRight() {
  analogWrite(ENA, 100);
  analogWrite(ENB, 100);
  
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Function to turn left
void turnLeft() {
  analogWrite(ENA, 100);
  analogWrite(ENB, 100);
  
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Function to stop the vehicle
void stopVehicle() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// Function to scan surroundings using the servo motor
void scanForPath() {
for(k=0;k<90;k++){
  myServo.write(k);
delay(5);
if(distance<=7){
stopVehicle();
delay(100);
turnLeft();
delay(15);
moveForward();
}
else{
  moveForward();
}
}
for(k=90;k<180;k++){

  myServo.write(k);
delay(5);
if(distance<=7){
stopVehicle();
delay(100);
turnRight();
delay(15);
moveForward();
}
else{
  moveForward();
}
}
}