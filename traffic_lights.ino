/* Keep servo active using millis()
Every 20 ms:
Servo pin goes HIGH,
Wait pulse length,
Servo pin goes LOW.
*/

#define SERVO 11
#define GRIPPER_OPEN 1700

void setup() {
  // put your setup code here, to run once:
  pinMode(SERVO, OUTPUT);

}

void loop() {
  // put your main code here, to run repeatedly:
  gripper(GRIPPER_OPEN);
}

void gripper(int newPulse) {
  static unsigned long timer = 0;
  static int pulse = 1500;

  if (millis() >= timer) {
    
    pulse = newPulse;

    digitalWrite(SERVO, HIGH);
    delayMicroseconds(pulse);
    digitalWrite(SERVO, LOW);

    timer = millis() + 20;
  }
}