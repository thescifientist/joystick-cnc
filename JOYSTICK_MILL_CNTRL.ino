// Pin Definitions for CNC Shield V3
const int EN_PIN = 8;
const int X_STEP = 2; const int X_DIR = 5;
const int Y_STEP = 3; const int Y_DIR = 6;
const int Z_STEP = 4; const int Z_DIR = 7;

// Input Pins
const int JOY_X = A0; 
const int JOY_Y = A1;
const int Z_UP_SW = 9;   
const int Z_DOWN_SW = 10; 

// Speed Configuration for 1/16 Microstepping (All Axis)
const int XY_MIN_DELAY = 120;  // Slowest (Variable)
const int XY_MAX_DELAY = 50;   // Fastest (Variable)
const int deadzone = 50;   

const int Z_DELAY = 125;       // Speed for Z (for 1/16 step)

void setup() {
  pinMode(EN_PIN, OUTPUT);
  pinMode(X_STEP, OUTPUT); pinMode(X_DIR, OUTPUT);
  pinMode(Y_STEP, OUTPUT); pinMode(Y_DIR, OUTPUT);
  pinMode(Z_STEP, OUTPUT); pinMode(Z_DIR, OUTPUT);
  
  pinMode(Z_UP_SW, INPUT_PULLUP);
  pinMode(Z_DOWN_SW, INPUT_PULLUP);
  
  digitalWrite(EN_PIN, LOW); // Drivers enabled
}

void loop() {
  int joyXVal = analogRead(JOY_X);
  int joyYVal = analogRead(JOY_Y);

  // --- X-AXIS (1/16 STEP) ---
  int deltaX = abs(joyXVal - 512);
  if (deltaX > deadzone) {
    int dynamicDelayX = map(deltaX, deadzone, 512, XY_MIN_DELAY, XY_MAX_DELAY);
    digitalWrite(Y_DIR, (joyXVal > 512) ? HIGH : LOW);
    moveStepper(Y_STEP, dynamicDelayX);
  }

  // --- Y-AXIS (1/16 STEP) ---
  int deltaY = abs(joyYVal - 512);
  if (deltaY > deadzone) {
    int dynamicDelayY = map(deltaY, deadzone, 512, XY_MIN_DELAY, XY_MAX_DELAY);
    digitalWrite(X_DIR, (joyYVal > 512) ? LOW : HIGH); 
    moveStepper(X_STEP, dynamicDelayY);
  }

  // --- Z-AXIS (1/16 STEP) ---
  if (digitalRead(Z_UP_SW) == LOW) {
    digitalWrite(Z_DIR, HIGH);
    moveStepper(Z_STEP, Z_DELAY);
  } 
  else if (digitalRead(Z_DOWN_SW) == LOW) {
    digitalWrite(Z_DIR, LOW);
    moveStepper(Z_STEP, Z_DELAY);
  }
}

void moveStepper(int stepPin, int waitTime) {
  digitalWrite(stepPin, HIGH);
  delayMicroseconds(waitTime);
  digitalWrite(stepPin, LOW);
  delayMicroseconds(waitTime);
}




