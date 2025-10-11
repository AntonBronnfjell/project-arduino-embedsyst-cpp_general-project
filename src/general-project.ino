bool isGameStart = false;
int timerVelocity, selectedRandomLed = 0, delayBeforeStart = 500,  soundBeforeStart = 900;  // The higher the number, the slower the timing.
const int pulserPin = 13, buzzerPin = 12, potentiometerPin = 0;
const int ledPins[] = {
  9, 8, 7, 6, 5, 4, 3, 2
};       // an array of pin numbers to which LEDs are attached
int pinCount = 8;           // the number of pins (i.e. the length of the array)

void setup() {
  Serial.begin(9600);
  pinMode(pulserPin, INPUT);
  for (int thisPin = 0; thisPin < pinCount; thisPin++) {
    pinMode(ledPins[thisPin], OUTPUT);
  }
}

void loop() {
  if (isGameStart == false) {
    for (int thisPin = 0; thisPin < pinCount; thisPin++) {
      digitalWrite(ledPins[thisPin], HIGH);
    }
    noTone(buzzerPin);
    tone(buzzerPin, 380, 3000);
    selectedRandomLed = random(0, 8);
    for (int thisPin = pinCount - 1; thisPin >= 0; thisPin--) {
      // turn the pin on:
      tone(buzzerPin, soundBeforeStart - (100 * thisPin));
      delay(delayBeforeStart);
      // turn the pin off:
      digitalWrite(ledPins[thisPin], LOW);
      noTone(buzzerPin);
    }
    digitalWrite(ledPins[selectedRandomLed], HIGH);
    delay(1000);
    isGameStart = true;
  }
  else {
    for (int thisPin = 0; (thisPin < pinCount) && isGameStart != false; thisPin++) {
      // turn the pin on:
      digitalWrite(ledPins[thisPin], HIGH);
      tone(buzzerPin, 432);
      if (digitalRead(pulserPin) == LOW) {
        if (thisPin == selectedRandomLed) {
          Serial.println("Gano en pin:" + thisPin);
          digitalWrite(ledPins[selectedRandomLed], LOW);
          for(int time = 0; time < 5; time++) {
            digitalWrite(ledPins[1], HIGH);
            digitalWrite(ledPins[3], HIGH);
            digitalWrite(ledPins[5], HIGH);
            digitalWrite(ledPins[7], HIGH);
            tone(buzzerPin, 500);
            delay(100);
            digitalWrite(ledPins[1], LOW);
            digitalWrite(ledPins[3], LOW);
            digitalWrite(ledPins[5], LOW);
            digitalWrite(ledPins[7], LOW);
            noTone(buzzerPin);
            delay(100);
          }
          isGameStart = false;
        } else {
          Serial.println("Perdio en pin:" + thisPin);
          digitalWrite(ledPins[selectedRandomLed], LOW);
          for(int time = 0; time < 5; time++) {
            digitalWrite(ledPins[0], HIGH);
            digitalWrite(ledPins[2], HIGH);
            digitalWrite(ledPins[4], HIGH);
            digitalWrite(ledPins[6], HIGH);
            tone(buzzerPin, 100);
            delay(100);
            digitalWrite(ledPins[0], LOW);
            digitalWrite(ledPins[2], LOW);
            digitalWrite(ledPins[4], LOW);
            digitalWrite(ledPins[6], LOW);
            noTone(buzzerPin);
            delay(100);
          }
          isGameStart = false;
        }
      }
      else {
        delay(timerVelocity);
      }
      //turn the pin off:
      if (thisPin != selectedRandomLed) {
        digitalWrite(ledPins[thisPin], LOW);
      }
      timerVelocity = analogRead(potentiometerPin);
      noTone(buzzerPin);
    }
  }
}
// Performance optimizations
