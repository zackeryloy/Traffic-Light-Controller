



/**
---The Logic---
There are 4 sets of lights, set 1 and 3 are connected while set 2 and 4 are connected. Connected means that both connected light sets will be green at the same time like a 
highway. There are 3 lights per set, green, red, and yellow. Yellow comes on for 2 seconds and then red and the lights flip. Each time when lights flip, a boolean
variable flag checks if the pedestrian button has been pressed, if so all the lights turn red and the buzzer comes on.

---The Code---
To begin all pins are setup as int variables to make things more modular later on
In setup all pins are setup as OUTPUT and for loop is utilized to assign all the LED quicker
Inside of the main loop body the algorithm is, check if someone wants to cross the road, let direction 1 and 3 go, while 2 and 4 are red, then yellow and flip lights
while keeping sure no one wants to cross road, and if they do change all lights to red and play buzzer.

**/



// Project by Zackery Loy



// Traffic Light Controller
// Four traffic lights, 12 LEDs

// Set 1 (connected with 3)
int green1 = 2;
int yellow1 = 3;
int red1 = 4;

// Set 2 (connected with 4)
int green2 = 5;
int yellow2 = 6;
int red2 = 7;

// Set 3 (connected with 1)
int green3 = 8;
int yellow3 = 9;
int red3 = 10;

// Set 4 (connected with 2)
int green4 = 11;
int yellow4 = 12;
int red4 = 13;

// Pedestrian button -- allowed someone to push and safely cross the road for 10 seconds
int buttonPin = A0;

int buzzerPin = A1; // pin location of buzzer for crosswalk

bool pedestrianRequest = false;

void setup() {
  for (int pin = 2; pin <= 13; pin++) { // use for loop to assign all LED pins as OUTPUT
    pinMode(pin, OUTPUT);
  }

  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin,OUTPUT);

  // Start with all lights red
  allRed();
}

void loop() {

  // Check pedestrian button
  checkButton();

  // Direction 1 and 3 green
  direction13Green();
  waitAndCheckButton(5000);

  direction13Yellow();
  waitAndCheckButton(2000);

  allRed();
  waitAndCheckButton(1000);

  // Direction 2 and 4 green
  direction24Green();
  waitAndCheckButton(5000);

  direction24Yellow();
  waitAndCheckButton(2000);

  allRed();
  waitAndCheckButton(1000);

  // Handle pedestrian request
  if (pedestrianRequest) {
    pedestrianCrossing();
    pedestrianRequest = false;
  }
}

void checkButton() {
  if (digitalRead(buttonPin) == LOW) {
    pedestrianRequest = true;
  }
}

void waitAndCheckButton(int duration) {
  unsigned long startTime = millis();

  while (millis() - startTime < duration) {
    checkButton();
  }
}

void allRed() {
  digitalWrite(green1, LOW);
  digitalWrite(yellow1, LOW);
  digitalWrite(red1, HIGH);

  digitalWrite(green2, LOW);
  digitalWrite(yellow2, LOW);
  digitalWrite(red2, HIGH);

  digitalWrite(green3, LOW);
  digitalWrite(yellow3, LOW);
  digitalWrite(red3, HIGH);

  digitalWrite(green4, LOW);
  digitalWrite(yellow4, LOW);
  digitalWrite(red4, HIGH);
}

void direction13Green() {
  allRed();

  digitalWrite(red1, LOW);
  digitalWrite(green1, HIGH);

  digitalWrite(red3, LOW);
  digitalWrite(green3, HIGH);
}

void direction13Yellow() {
  digitalWrite(green1, LOW);
  digitalWrite(yellow1, HIGH);

  digitalWrite(green3, LOW);
  digitalWrite(yellow3, HIGH);
}

void direction24Green() {
  allRed();

  digitalWrite(red2, LOW);
  digitalWrite(green2, HIGH);

  digitalWrite(red4, LOW);
  digitalWrite(green4, HIGH);
}

void direction24Yellow() {
  digitalWrite(green2, LOW);
  digitalWrite(yellow2, HIGH);

  digitalWrite(green4, LOW);
  digitalWrite(yellow4, HIGH);
}

void pedestrianCrossing() {
  allRed();
  tone(buzzerPin,880);
  delay(5000); // give people 5 seconds to walk across road
  noTone(buzzerPin);
 
}

