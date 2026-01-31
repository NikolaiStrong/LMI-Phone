#include <Arduino.h>
#include <iostream>
//const int dialHangPin = 13;
//const int handsetPin = 14;
//const int dialPulsePin = 12;
//const int RELAY_PIN = 15;



long lastDebounceTime = 0;  // the last time the output pin was toggled
long debounceDelay = 10000; // milliseconds

// put function declarations here:
int myFunction(int, int);

class Button {
  private:
    int last;
    int lastPressed;
    int state;
    int _pin;
    unsigned long press_start;
    bool long_press_fired;
  public:
    bool pressed;
    int dly;
    bool pressed_long;
    int long_press_time;
    Button(int debounceTime = 50, int pin = 2, int longPressMs = 1000) {
      _pin = pin;
      dly = debounceTime;
      long_press_time = longPressMs;
      last = HIGH;
      state = HIGH;
      lastPressed = 0;
      pressed = false;
      pressed_long = false;
    }
    void update() {
      int cur = digitalRead(_pin);
      pressed = false;
      long_press_fired = false;
      pressed_long = false;

      if (cur != last) {
        lastPressed = millis();
      }

      if ((millis() - lastPressed) > dly && cur != state) {
        if (cur == LOW) {
          pressed = true;
          press_start = millis();
          long_press_fired = false;
        }
        state = cur;
      }

      // long press detection (while held)
      if (state == LOW && !long_press_fired) {
        if (millis() - press_start >= long_press_time) {
          pressed_long = true;
          long_press_fired = true;
        }
      }

      last = cur;
    }
};


//Button dialHangPin()

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  pinMode(handsetPin, INPUT_PULLUP);
  pinMode(dialHangPin, INPUT_PULLUP);
  pinMode(dialPulsePin, INPUT_PULLUP);
  pinMode(RELAY_PIN, OUTPUT);


}

void loop() {
  // put your main code here, to run repeatedly:
  //int pin14Value = digitalRead(14);
  //if((millis() - lastDebounceTime) > debounceDelay && pin14Value == HIGH) {
    //digitalWrite(15, HIGH);
    //Serial.println("Relay OFF due to timeout");
    //delay(50);
  //} else if(pin14Value == LOW){
    //delay(1000);
    //digitalWrite(15, LOW);
    //Serial.println("Relay ON");
    //lastDebounceTime = millis();
  //}
  //digitalWrite(RELAY_PIN, HIGH);
  //Serial.println("Relay ON");
  //delay(2000);
  //digitalWrite(RELAY_PIN, LOW);
  //Serial.println("Relay OFF");
  //delay(2000);
  if (digitalRead(handsetPin) == LOW) {
    Serial.println("Dial Hangup Detected");
  }
  if (digitalRead(dialHangPin) == LOW) {
    Serial.println("Dial Use Detected");
  }
  if (digitalRead(dialPulsePin) == HIGH) {
    Serial.println("Dial Pulse Detected");
  }



}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}