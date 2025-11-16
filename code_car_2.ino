// Pin definitions for motors
int ENA = 9;  
// Enable pin for Motor A
int IN1 = 8;  
// Input 1 for Motor A
int IN2 = 7; 
// Input 2 for Motor A
int ENB = 10; 
// Enable pin for Motor B
int IN3 = 6;  
// Input 1 for Motor B
int IN4 = 5;  
// Input 2 for Motor B

// Pin definitions for IR sensors
int IR_LEFT = A0;  
// Left infrared sensor
int IR_RIGHT = A1; 
// Right infrared sensor

// Pin definitions for LEDs
int LED_BACK = 2;
int LED_FORWARD = 3;
int LED_RIGHT = 4;
int LED_LEFT = 12;

// Bluetooth data
char data;

void setup() {
  // Motor pins setup
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // IR sensor pins setup
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);

  // LED pins setup
  pinMode(LED_BACK, OUTPUT);
  pinMode(LED_FORWARD, OUTPUT);
  pinMode(LED_RIGHT, OUTPUT);
  pinMode(LED_LEFT, OUTPUT);

  // Start serial communication for Bluetooth
  Serial.begin(9600);
}

void loop() {
  // Read Bluetooth input
  if (Serial.available() > 0) {
    data = Serial.read();
  }

  // Read IR sensors
  int leftIR = digitalRead(IR_LEFT);
  int rightIR = digitalRead(IR_RIGHT);

  // Bluetooth command-based movements
  if (data == 'F') { // Move forward
    forward();
    digitalWrite(LED_FORWARD, HIGH);
  } else if (data == 'B') { // Move backward
    backward();
    digitalWrite(LED_BACK, HIGH);
  } else if (data == 'L') { // Turn left
    left();
    digitalWrite(LED_LEFT, HIGH);
  } else if (data == 'R') { // Turn right
    right();
    digitalWrite(LED_RIGHT, HIGH);
  } else if (data == 'S') { // Stop
    stopCar();
    resetLEDs();
  }

  // Obstacle avoidance using IR sensors
  if (leftIR == LOW) {  // Obstacle on the left
    stopCar();
    left();
  } else if (rightIR == LOW) {  // Obstacle on the right
    stopCar();
    right();
  }

  // Reset LEDs
  resetLEDs();
}

// Function to move forward
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

// Function to move backward
void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

// Function to turn left
void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

// Function to turn right
void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

// Function to stop the car
void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// Function to reset all LEDs
void resetLEDs() {
  digitalWrite(LED_BACK, LOW);
  digitalWrite(LED_FORWARD, LOW);
  digitalWrite(LED_RIGHT, LOW);
  digitalWrite(LED_LEFT, LOW);
}
