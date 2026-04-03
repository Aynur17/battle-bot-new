// left turn: fire right motor 54 clicks
// right turn fire left motor 17 clicks

// LEFT MOTOR:
const int MOTOR_A1 = 5;
const int MOTOR_A2 = 6;
// RIGHT MOTOR:
const int MOTOR_B1 = 9;
const int MOTOR_B2 = 10;

// rotation sensors: every hole passing = 1 click
const int ROTATION_SENSOR_R1 = 2; // LEFT MOTOR
const int ROTATION_SENSOR_R2 = 3; // RIGHT MOTOR

void setup() {
  pinMode(MOTOR_A1, OUTPUT);
  pinMode(MOTOR_A2, OUTPUT);
  pinMode(MOTOR_B1, OUTPUT);
  pinMode(MOTOR_B2, OUTPUT);
  pinMode(ROTATION_SENSOR_R1, INPUT);
  pinMode(ROTATION_SENSOR_R2, INPUT);
  Serial.begin(9600);
}

void loop() {
  forwardClicks(100); // move forward until 100 encoder clicks appprox 1m
  delay(1000);
  
  backwardClicks(100);
  delay(1000);
  leftClicks(17); // turn left by rotating left wheel 17 clicks approx 90 degrees
  delay(1000);
  rightClicks(17); // turn right by rotating right wheel 54 clicks

  delay(10000);
}

void stopMotors() {
  digitalWrite(MOTOR_A1, HIGH);
  digitalWrite(MOTOR_A2, HIGH);

  digitalWrite(MOTOR_B1, HIGH);
  digitalWrite(MOTOR_B2, HIGH);
}

void leftMotorForward() {
  digitalWrite(MOTOR_A1, LOW); // left wheel moves forward
  digitalWrite(MOTOR_A2, HIGH);
  digitalWrite(MOTOR_B1, HIGH); // right wheel stopped
  digitalWrite(MOTOR_B2, HIGH); // right wheel stopped
}

void rightMotorForward() {
  digitalWrite(MOTOR_A1, HIGH); // stopped
  digitalWrite(MOTOR_A2, HIGH); // stopped. left wheel is completely stopped.
  digitalWrite(MOTOR_B1, HIGH); 
  digitalWrite(MOTOR_B2, LOW); // right wheel moves foreward
}


void rightClicks(int clickAmount) {
  rightMotorForward();
  int rotationSensorRight = 0; // How many clicks the wheel has moved
  bool rightHasRotated = false;

  while (rotationSensorRight < clickAmount) {
    if (digitalRead(ROTATION_SENSOR_R2) == 1 && !rightHasRotated) {
      rotationSensorRight += 1;
      rightHasRotated = true;
    } else if (digitalRead(ROTATION_SENSOR_R2) == 0) {
      rightHasRotated = false;
    }
  }
  Serial.print("right motor fired!");
  stopMotors();
}

void leftClicks(int clickAmount) {
  leftMotorForward();

  int rotationSensorLeft = 0;
  bool leftHasRotated = false;
  while (rotationSensorLeft < clickAmount) {
    if (digitalRead(ROTATION_SENSOR_R1) == 1 && !leftHasRotated) {
      rotationSensorLeft += 1;
      leftHasRotated = true;
    } else if (digitalRead(ROTATION_SENSOR_R1) == 0) {
      leftHasRotated = false;
    }
  }
  Serial.print("left motor fired!");
  stopMotors();
}

// start forward backward

void motorAForward() {
  digitalWrite(MOTOR_A1, LOW);
  digitalWrite(MOTOR_A2, HIGH);
}

void motorBForward() {
  digitalWrite(MOTOR_B1, HIGH);
  digitalWrite(MOTOR_B2, LOW);
}

void motorsForward() {
  motorAForward();
  motorBForward();
}

void motorABackward() {
  digitalWrite(MOTOR_A1, HIGH);
  digitalWrite(MOTOR_A2, LOW);
}

void motorBBackward() {
  digitalWrite(MOTOR_B1, LOW);
  digitalWrite(MOTOR_B2, HIGH);
}

void motorsBackward() {
  motorABackward();
  motorBBackward();
}

// forward CLICKS

void forwardClicks(int clickAmount) {
  motorsForward(); // set both wheels to move forward

  int rotationSensorLeft = 0; // count how many clicks passed the sensor
  bool leftHasRotated = false; //remembers previous sensor state

  while (rotationSensorLeft < clickAmount) { // loop until enough clicks
    if(digitalRead(ROTATION_SENSOR_R1) == 1 && !leftHasRotated) {
      rotationSensorLeft +=1; // count 1 click when hole is 1st detected
      leftHasRotated = true; // prevent double counting same hole
    } else if (digitalRead(ROTATION_SENSOR_R1) == 0) {
      leftHasRotated = false; // reset memory when hole passes away
    }
    Serial.print(rotationSensorLeft);
  }
  stopMotors();
}

// backward clicks

void backwardClicks(int clickAmount) {
  motorsBackward(); // set both wheels backward

  int rotationSensorLeft = 0;
  bool leftHasRotated = false;

  while(rotationSensorLeft < clickAmount) { // loop until enough clicks
    if(digitalRead(ROTATION_SENSOR_R1) == 1 && !leftHasRotated) {
      rotationSensorLeft +=1;
      leftHasRotated = true; // prevent double counting same hole
    } else if (digitalRead(ROTATION_SENSOR_R1) == 0) {
      leftHasRotated = false;
    }
    Serial.print(rotationSensorLeft);
  }
  stopMotors();
}