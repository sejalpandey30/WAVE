// Motor control pins
#define IN1 2  // Motor 1 forward
#define IN2 3  // Motor 1 backward
#define IN3 4  // Motor 2 forward
#define IN4 5  // Motor 2 backward

void setup() {
  Serial.begin(9600);         // Start serial communication
  pinMode(IN1, OUTPUT);       // Set motor pins as outputs
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

void loop() {
  if (Serial.available() > 0) {
    char value = Serial.read();   // Read incoming character
    Serial.println(value);        // Echo received character

    switch (value) {
      case 'U': Forward(); break;   // Move forward
      case 'D': Backward(); break;  // Move backward
      case 'L': Left(); break;      // Turn left
      case 'R': Right(); break;     // Turn right
      case 'S': Stop(); break;      // Stop
    }
  }
}

// Movement functions
void Forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void Backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void Left() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void Right() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void Stop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

