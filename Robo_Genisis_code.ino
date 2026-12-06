#include <IRremote.hpp>
#include <Adafruit_NeoPixel.h>

#define IR_RECEIVE_PIN 5
#define LED_PIN     2
#define LED_COUNT   12
const int PH_R = A5;
int BRI = 0;
int T_BRI = 0;
int D_THRES = 350
Adafruit_NeoPixel ring(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

// Direction Pins
const int IN1 = 7;  // Motor A
const int IN2 = 44;
const int IN3 = 4;  // Motor B
const int IN4 = 1;

// Speed / Enable Pins (PWM)
const int ENA = 8;  
const int ENB = 9;

// --- BUTTON HEX CODES ---
// Replace these HEX values with the ones printed in your Serial Monitor for your remote!
#define HEX_UP    0x18  // Forward
#define HEX_DOWN  0x4A  // Backward
#define HEX_LEFT  0x5A  // Turn Left
#define HEX_RIGHT 0x10  // Turn Right
#define HEX_STOP  0x0  // Stop

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Set motor speed to max (255)
  analogWrite(ENA, 255);
  analogWrite(ENB, 255);

  Serial.begin(9600);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
  Serial.println(F("IR Remote Motor Control Ready."));
  ring.begin();
  ring.clear();
  ring.show();
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, LOW);   // Motor A Reverse / Stop
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);  // Motor B Forward
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH);  // Motor A Forward
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);   // Motor B Reverse / Stop
  digitalWrite(IN4, HIGH);
}

void loop() {
  if (IrReceiver.decode()) {
    // Ignore repeat codes (0x0) sent when holding down a button
    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {
      uint16_t command = IrReceiver.decodedIRData.command;

      Serial.print(F("Received Command: 0x"));
      Serial.println(command, HEX);

      switch (command) {
        case HEX_UP:
          moveForward();
          Serial.println(F("Action: Forward"));
          break;

        case HEX_DOWN:
          moveBackward();
          Serial.println(F("Action: Backward"));
          break;

        case HEX_LEFT:
          turnLeft();
          Serial.println(F("Action: Turn Left"));
          break;

        case HEX_RIGHT:
          turnRight();
          Serial.println(F("Action: Turn Right"));
          break;

        case HEX_STOP:
          stopMotors();
          Serial.println(F("Action: Stop"));
          break;

        default:
          Serial.println(F("Unassigned button pressed"));
          break;
      }
    }
    IrReceiver.resume(); // Receive the next signal
  }
  int a = analogRead(PH_R);
  if (a <= D_THRES) {
    T_BRI = 50;}
  else {
    T_BRI = 0;}
  
  if (BRI < T_BRI){
    BRI++;}
    
  else if (BRI > T_BRI){
    BRI--;}
  
  ring.setBrightness(BRI);
  for (int i = 0; i < LED_COUNT; i++){
    ring.setPixelColor(i, ring.Color(255, 2, 255));
  }
  ring.show();

  Serial.println(a);
  delay(20);
}

dont fix, but the ph r isnt working, the serial just prtint 2048