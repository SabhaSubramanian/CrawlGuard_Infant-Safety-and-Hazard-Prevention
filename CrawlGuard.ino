#include <Servo.h>

//Pins for Door1 Setup
#define L1_TRIG 2
#define L1_ECHO 3
#define U1_TRIG 4
#define U1_ECHO 5
#define PIR1 6
#define SCAN1 7
#define BARRIER1 8
#define LED1 9
#define BUZZER1 10

//Pins for Door2 Setup
#define L2_TRIG 11
#define L2_ECHO 12
#define U2_TRIG A0
#define U2_ECHO A1
#define PIR2 A2
#define SCAN2 A3
#define BARRIER2 A4
#define LED2 A5
#define BUZZER2 13

#define RESET 0

Servo scanServo1,     barrierServo1;
Servo scanServo2,     barrierServo2;
int angle1 = 30;      int angle2 = 30;
int direction1 = 1;   int direction2 = 1;
bool alarm1 = false;  bool alarm2 = false;
const int threshold = 100;

//Ultrasonic Sensor Distance Function
float distance(int trig, int echo)
{
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 25000);
  if (duration == 0)
    return 999;
  return duration * 0.0343 / 2;
}

//Setup Function
void setup()
{
  pinMode(L1_TRIG, OUTPUT);
  pinMode(L1_ECHO, INPUT);
  pinMode(U1_TRIG, OUTPUT);
  pinMode(U1_ECHO, INPUT);
  pinMode(PIR1, INPUT);
  pinMode(LED1, OUTPUT);
  pinMode(BUZZER1, OUTPUT);

  pinMode(L2_TRIG, OUTPUT);
  pinMode(L2_ECHO, INPUT);
  pinMode(U2_TRIG, OUTPUT);
  pinMode(U2_ECHO, INPUT);
  pinMode(PIR2, INPUT);
  pinMode(LED2, OUTPUT);
  pinMode(BUZZER2, OUTPUT);

  pinMode(RESET, INPUT_PULLUP);

  scanServo1.attach(SCAN1);
  barrierServo1.attach(BARRIER1);
  scanServo2.attach(SCAN2);
  barrierServo2.attach(BARRIER2);
  scanServo1.write(30);
  scanServo2.write(30);
  barrierServo1.write(0);
  barrierServo2.write(0);
}

//Main Loop
void loop()
{
  //Reset
  if (digitalRead(RESET) == LOW)
  {
    alarm1 = false;
    alarm2 = false;
    barrierServo1.write(0);   barrierServo2.write(0);
    digitalWrite(LED1, LOW);  digitalWrite(LED2, LOW);
    noTone(BUZZER1);          noTone(BUZZER2);
    delay(300);
  }

  //Door1
  float lower1 = distance(L1_TRIG, L1_ECHO);
  float upper1 = distance(U1_TRIG, U1_ECHO);
  int pirStatus1 = digitalRead(PIR1);
  bool infant1 = (lower1 < threshold);
  bool adult1 = (upper1 < threshold);

  // Infant alone
  if (infant1 && !adult1)
  {
    alarm1 = true;
    barrierServo1.write(90);
  }

  // Alarm indication
  if (alarm1)
  {
    digitalWrite(LED1, HIGH);
    if (pirStatus1 == HIGH)
      tone(BUZZER1, 2000);
    else
      tone(BUZZER1, 1200);
  }
  else
  {
    digitalWrite(LED1, LOW);
    noTone(BUZZER1);
  }

  // Scanning servo 1
  scanServo1.write(angle1);
  angle1 += direction1 * 10;
  if (angle1 >= 150)
    direction1 = -1;
  if (angle1 <= 30)
    direction1 = 1;

  //Door2
  float lower2 = distance(L2_TRIG, L2_ECHO);
  float upper2 = distance(U2_TRIG, U2_ECHO);
  int pirStatus2 = digitalRead(PIR2);
  bool infant2 = (lower2 < threshold);
  bool adult2 = (upper2 < threshold);

  // Infant alone
  if (infant2 && !adult2)
  {
    alarm2 = true;
    barrierServo2.write(90);
  }

  // Alarm indication
  if (alarm2)
  {
    digitalWrite(LED2, HIGH);
    if (pirStatus2 == HIGH)
      tone(BUZZER2, 2000);
    else
      tone(BUZZER2, 1200);
  }
  else
  {
    digitalWrite(LED2, LOW);
    noTone(BUZZER2);
  }

  // Scanning servo 2
  scanServo2.write(angle2);
  angle2 += direction2 * 10;
  if (angle2 >= 150)
    direction2 = -1;
  if (angle2 <= 30)
    direction2 = 1;
  delay(50);
}
