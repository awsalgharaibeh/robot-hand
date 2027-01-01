// Tendon-driven robot hand: 5 micro servos, one per finger.
// Reference code written afterwards for the redesigned hand. Not the original competition or build code.
//
// Serial Monitor (115200 baud, newline):
//   o              open the hand
//   f              make a fist
//   p              point with the index finger
//   c              count from 1 to 5
//   s <0-4> <0-100>  curl one finger (0=thumb, 1=index, 2=middle, 3=ring, 4=little)

#include <Servo.h>

const int FINGERS = 5;
const int PINS[FINGERS] = {3, 5, 6, 9, 10};

// Tune these on the real hand so the tendons are tight but the servo never stalls.
const int OPEN_DEG[FINGERS]   = {20, 20, 20, 20, 20};
const int CLOSED_DEG[FINGERS] = {150, 160, 160, 160, 150};

const int STEP_DEG = 2;               // largest move per update
const unsigned long STEP_MS = 15;     // time between updates

Servo servos[FINGERS];
int current[FINGERS];
int target[FINGERS];
unsigned long lastStep = 0;

void setFinger(int finger, int curlPercent) {
  if (finger < 0 || finger >= FINGERS) return;
  curlPercent = constrain(curlPercent, 0, 100);
  target[finger] = map(curlPercent, 0, 100, OPEN_DEG[finger], CLOSED_DEG[finger]);
}

void setHand(int thumb, int index, int middle, int ring, int little) {
  const int curl[FINGERS] = {thumb, index, middle, ring, little};
  for (int i = 0; i < FINGERS; i++) setFinger(i, curl[i]);
}

// Move every servo one small step toward its target. Never blocks.
void updateServos() {
  if (millis() - lastStep < STEP_MS) return;
  lastStep = millis();
  for (int i = 0; i < FINGERS; i++) {
    int diff = target[i] - current[i];
    if (diff == 0) continue;
    current[i] += constrain(diff, -STEP_DEG, STEP_DEG);
    servos[i].write(current[i]);
  }
}

void waitMoving(unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) updateServos();
}

void countToFive() {
  setHand(100, 100, 100, 100, 100); waitMoving(1200);
  const int order[FINGERS] = {1, 2, 3, 4, 0};
  for (int i = 0; i < FINGERS; i++) { setFinger(order[i], 0); waitMoving(900); }
}

void handle(String line) {
  line.trim();
  if (line == "o") setHand(0, 0, 0, 0, 0);
  else if (line == "f") setHand(100, 100, 100, 100, 100);
  else if (line == "p") setHand(100, 0, 100, 100, 100);
  else if (line == "c") countToFive();
  else if (line.startsWith("s ")) {
    int space = line.indexOf(' ', 2);
    if (space > 0) setFinger(line.substring(2, space).toInt(), line.substring(space + 1).toInt());
  }
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < FINGERS; i++) {
    current[i] = target[i] = OPEN_DEG[i];
    servos[i].write(current[i]);
    servos[i].attach(PINS[i]);
  }
}

void loop() {
  if (Serial.available()) handle(Serial.readStringUntil('\n'));
  updateServos();
}
