#define INTERRUPT 2
#define IR_SENSOR A0
#define SERVO1 7
#define SERVO2 8
#define INITIAL_SERVO1_POS 180
#define INITIAL_SERVO2_POS 170
#include <Servo.h>

Servo servo1;
Servo servo2;

float pos_servo1 = INITIAL_SERVO1_POS;
float pos_servo2 = INITIAL_SERVO2_POS;
int mode = 0;
bool servo_scan_complete = false;

void setup() {
  Serial.begin(9600);
  pinMode(INTERRUPT, INPUT);
  attachInterrupt(digitalPinToInterrupt(INTERRUPT), changeMode, FALLING);
  pinMode(IR_SENSOR, INPUT);
  servo1.attach(SERVO1);
  servo1.write(INITIAL_SERVO1_POS);
  servo2.attach(SERVO2);
  servo2.write(INITIAL_SERVO2_POS);
}

void loop() {
  // needs to sweep fully on one axis and then move one direction more the other way and then fully sweep again and repeat
  if (mode == 1 && servo_scan_complete == false) {
    for (pos_servo2 = INITIAL_SERVO1_POS; pos_servo2 >100; pos_servo2 -= 10) {
      servo2.write(pos_servo2);
      delay(50);
      for (pos_servo1 = INITIAL_SERVO2_POS; pos_servo1 >145; pos_servo1 -= 0.5) {
          servo1.write(pos_servo1);
          Serial.println(analogRead(IR_SENSOR));
          delay(30);
        }
    }
    servo_scan_complete = true;
  } else if (mode == 2 && servo_scan_complete == true) {
    pos_servo1 = INITIAL_SERVO1_POS;
    servo1.write(INITIAL_SERVO1_POS);
    pos_servo2 = INITIAL_SERVO2_POS;
    servo2.write(INITIAL_SERVO2_POS);
    servo_scan_complete = false;
    mode = 0;
  }
  Serial.println("idle");
}

void changeMode() {
  static unsigned long last_interrupt = 0;
  unsigned long interrupt_time = millis();
  
  if (interrupt_time - last_interrupt > 200) {
    if (mode < 2) {
      mode += 1;
      delay(50);
    } else {
      mode = 0;
      delay(50);
    }
    last_interrupt = interrupt_time;
  }
}
