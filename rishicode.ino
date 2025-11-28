// Pin definitions
const int leftMotorForward = 3;
const int leftMotorBackward = 4;
const int rightMotorForward = 5;
const int rightMotorBackward = 6;

const int leftLineSensor = A0; // Analog pin or digital pin based on your sensor
const int rightLineSensor = A1; // Analog pin or digital pin based on your sensor

const int trigPin = 8;
const int echoPin = 9;

// Thresholds and distances
const int lineThreshold = 500; // Adjust based on your sensor
const int obstacleDistance = 15; // Distance in cm

void setup() 
{
  // Motor pins
  pinMode(leftMotorForward, OUTPUT);
  pinMode(leftMotorBackward, OUTPUT);
  pinMode(rightMotorForward, OUTPUT);
  pinMode(rightMotorBackward, OUTPUT);

  // Line sensor pins
  pinMode(leftLineSensor, INPUT);
  pinMode(rightLineSensor, INPUT);

  // Ultrasonic sensor pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);
}

void loop() 
{
  long distance = measureDistance();
  int leftSensorValue = analogRead(leftLineSensor);
  int rightSensorValue = analogRead(rightLineSensor);

  if (distance < obstacleDistance) {
    // Obstacle detected, avoid it
    avoidObstacle();
  } else {
    // Follow line
    followLine(leftSensorValue, rightSensorValue);
  }
}

long measureDistance() 
{
  // Clear the trigger pin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Set the trigger pin HIGH for 10 microseconds
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the echo pin
  long duration = pulseIn(echoPin, HIGH);

  // Calculate the distance in cm
  long distance = duration * 0.0344 / 2;

  return distance;
}

void followLine(int leftValue, int rightValue) 
{
  if (leftValue < lineThreshold && rightValue < lineThreshold) {
    // Both sensors see the line
    moveForward();
  } else if (leftValue < lineThreshold) {
    // Only left sensor sees the line
    turnLeft();
  } else if (rightValue < lineThreshold) {
    // Only right sensor sees the line
    turnRight();
  } else {
    // No line detected (optional: stop or search for the line)
    stop();
  }
}

void moveForward() 
{
  digitalWrite(leftMotorForward, HIGH);
  digitalWrite(leftMotorBackward, LOW);
  digitalWrite(rightMotorForward, HIGH);
  digitalWrite(rightMotorBackward, LOW);
}

void turnLeft() 
{
  digitalWrite(leftMotorForward, LOW);
  digitalWrite(leftMotorBackward, HIGH);
  digitalWrite(rightMotorForward, HIGH);
  digitalWrite(rightMotorBackward, LOW);
}

void turnRight() 
{
  digitalWrite(leftMotorForward, HIGH);
  digitalWrite(leftMotorBackward, LOW);
  digitalWrite(rightMotorForward, LOW);
  digitalWrite(rightMotorBackward, HIGH);
}

void stop() 
{
  digitalWrite(leftMotorForward, LOW);
  digitalWrite(leftMotorBackward, LOW);
  digitalWrite(rightMotorForward, LOW);
  digitalWrite(rightMotorBackward, LOW);
}

void avoidObstacle() 
{

  stop();
  delay(500); // Pause for half a second
  // Turn right (or adjust turning strategy as needed)
  digitalWrite(leftMotorForward, HIGH);
  digitalWrite(leftMotorBackward, LOW);
  digitalWrite(rightMotorForward, LOW);
  digitalWrite(rightMotorBackward, LOW);
  delay(500); // Turn for half a second

  digitalWrite(leftMotorForward, HIGH); //forward
  digitalWrite(leftMotorBackward, LOW);
  digitalWrite(rightMotorForward, HIGH);
  digitalWrite(rightMotorBackward, LOW);
  delay(1000);
  stop();

  digitalWrite(leftMotorForward, LOW); //left
  digitalWrite(leftMotorBackward, HIGH);
  digitalWrite(rightMotorForward, HIGH);
  digitalWrite(rightMotorBackward, LOW);
  delay(500);

  digitalWrite(leftMotorForward, HIGH); //forward
  digitalWrite(leftMotorBackward, LOW);
  digitalWrite(rightMotorForward, HIGH);
  digitalWrite(rightMotorBackward, LOW);
  delay(1000);
  stop();

  digitalWrite(leftMotorForward, LOW); //left
  digitalWrite(leftMotorBackward, HIGH);
  digitalWrite(rightMotorForward, HIGH);
  digitalWrite(rightMotorBackward, LOW);
  delay(500);

  digitalWrite(leftMotorForward, HIGH); //forward
  digitalWrite(leftMotorBackward, LOW);
  digitalWrite(rightMotorForward, HIGH);
  digitalWrite(rightMotorBackward, LOW);
  delay(1000);
  stop();

  // Turn right (or adjust turning strategy as needed)
  digitalWrite(leftMotorForward, HIGH);
  digitalWrite(leftMotorBackward, LOW);
  digitalWrite(rightMotorForward, LOW);
  digitalWrite(rightMotorBackward, LOW);
  delay(500); // Turn for half a second

  // Resume line following
  stop();
  delay(500); // Pause for a moment before resuming
}
