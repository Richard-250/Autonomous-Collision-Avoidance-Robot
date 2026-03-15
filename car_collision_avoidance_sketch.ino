#include <Servo.h>


#define TRIG_PIN 8
#define ECHO_PIN 9
#define SERVO_PIN 10

#define ENA 5
#define IN1 2
#define IN2 3
#define ENB 6
#define IN3 4
#define IN4 7

#define LED_FRONT_L A0
#define LED_FRONT_R A1
#define LED_REAR    A2


#define SAFE_DISTANCE 25
#define SPEED 180

#define REVERSE_TIME 400
#define TURN_TIME 450

#define RUN_TIME 120000UL   
#define PAUSE_TIME 60000UL  

Servo scanServo;
unsigned long cycleStart;


long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  if (duration == 0) return 300;
  return duration / 58;
}


void ledForward() {
  digitalWrite(LED_FRONT_L, HIGH);
  digitalWrite(LED_FRONT_R, HIGH);
  digitalWrite(LED_REAR, LOW);
}

void ledStop() {
  digitalWrite(LED_FRONT_L, LOW);
  digitalWrite(LED_FRONT_R, LOW);
  digitalWrite(LED_REAR, HIGH);
}

void blinkReverse() {
  for (int i = 0; i < 2; i++) {
    digitalWrite(LED_FRONT_L, HIGH);
    digitalWrite(LED_FRONT_R, HIGH);
    delay(200);
    digitalWrite(LED_FRONT_L, LOW);
    digitalWrite(LED_FRONT_R, LOW);
    delay(200);
  }
}

void blinkLeft() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_FRONT_L, HIGH);
    delay(150);
    digitalWrite(LED_FRONT_L, LOW);
    delay(150);
  }
}

void blinkRight() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_FRONT_R, HIGH);
    delay(150);
    digitalWrite(LED_FRONT_R, LOW);
    delay(150);
  }
}


void stopCar() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(ENA, 0); analogWrite(ENB, 0);
}

void moveForward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, SPEED); analogWrite(ENB, SPEED);
}

void moveBackward() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, SPEED); analogWrite(ENB, SPEED);
}

void turnLeft() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, SPEED); analogWrite(ENB, SPEED);
}

void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, SPEED); analogWrite(ENB, SPEED);
}


void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);

  pinMode(LED_FRONT_L, OUTPUT);
  pinMode(LED_FRONT_R, OUTPUT);
  pinMode(LED_REAR, OUTPUT);

  scanServo.attach(SERVO_PIN);
  scanServo.write(90);

  ledStop();
  cycleStart = millis();
}


void loop() {

  if (millis() - cycleStart > RUN_TIME) {
    stopCar();
    ledStop();
    delay(PAUSE_TIME);
    cycleStart = millis();
  }

  long frontDist = getDistance();

  if (frontDist > SAFE_DISTANCE) {
    moveForward();
    ledForward();
  } 
  else {
    stopCar();
    ledStop();

    blinkReverse();
    moveBackward();
    delay(REVERSE_TIME);
    stopCar();
    ledStop();

  
    scanServo.write(150);
    delay(350);
    long leftDist = getDistance();

 
    scanServo.write(30);
    delay(350);
    long rightDist = getDistance();

    scanServo.write(90);

    if (leftDist > SAFE_DISTANCE || rightDist > SAFE_DISTANCE) {
      if (leftDist > rightDist) {
        blinkLeft();
        turnLeft();
      } else {
        blinkRight();
        turnRight();
      }
      delay(TURN_TIME);
      stopCar();
      ledStop();
    } 
    else {

      ledStop();
      for (int angle = 0; angle <= 180; angle += 15) {
        scanServo.write(angle);
        delay(150);
      }
      delay(PAUSE_TIME);
    }
  }
}
