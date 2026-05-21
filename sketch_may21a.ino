#include <LiquidCrystal.h>

LiquidCrystal lcd(40, 41, 42, 43, 44, 45);

int aPin = 29;
int bPin = 28;
int cPin = 27;
int dPin = 26;
int ePin = 25;
int fPin = 24;
int gPin = 23;

int dpPin = 22;

int gnd1 = 33;
int gnd2 = 34;
int gnd3 = 35;
int gnd4 = 36;

int dig1 = 0;
int dig2 = 0;
int dig3 = 0;
int dig4 = 0;





unsigned long previousTime = 0;
const unsigned long interval = 1000;

void clearSegments() {
  digitalWrite(aPin, HIGH);
  digitalWrite(bPin, HIGH);
  digitalWrite(cPin, HIGH);
  digitalWrite(dPin, HIGH);
  digitalWrite(ePin, HIGH);
  digitalWrite(fPin, HIGH);
  digitalWrite(gPin, HIGH);
  digitalWrite(dpPin, HIGH);
}

void turnOffDigits() {
  digitalWrite(gnd1, LOW);
  digitalWrite(gnd2, LOW);
  digitalWrite(gnd3, LOW);
  digitalWrite(gnd4, LOW);
}

void zero() {

  digitalWrite(dpPin, HIGH);
  digitalWrite(bPin, LOW);
  digitalWrite(cPin, HIGH);
  digitalWrite(dPin, HIGH);
  digitalWrite(ePin, HIGH);
  digitalWrite(fPin, HIGH);
  digitalWrite(gPin, HIGH);
}

void one() {
  digitalWrite(dpPin, LOW);
  digitalWrite(aPin, LOW);
  digitalWrite(bPin, LOW);
  digitalWrite(cPin, LOW);
  digitalWrite(dPin, LOW);
  digitalWrite(ePin, LOW);
  digitalWrite(fPin, HIGH);
  digitalWrite(gPin, HIGH);
  digitalWrite(dpPin, LOW);

}

void two() {
  digitalWrite(bPin, HIGH);
  digitalWrite(cPin, LOW);
  digitalWrite(dPin, HIGH);
  digitalWrite(ePin, HIGH);
  digitalWrite(fPin, LOW);
  digitalWrite(gPin, HIGH);
  digitalWrite(dpPin, HIGH);

}

void three() {
  digitalWrite(dpPin, HIGH);
  digitalWrite(bPin, HIGH);
  digitalWrite(cPin, LOW);
  digitalWrite(dPin, LOW);
  digitalWrite(ePin, HIGH);
  digitalWrite(fPin, HIGH);
  digitalWrite(gPin, HIGH);
  digitalWrite(dpPin, HIGH);

}

void four() {
  digitalWrite(bPin, HIGH);
  digitalWrite(cPin, HIGH);
  digitalWrite(dPin, LOW);
  digitalWrite(ePin, LOW);
  digitalWrite(fPin, HIGH);
  digitalWrite(gPin, HIGH);
  digitalWrite(dpPin, LOW);

}

void five() {
  digitalWrite(aPin, LOW);
  digitalWrite(bPin, HIGH);
  digitalWrite(cPin, HIGH);
  digitalWrite(dPin, LOW);
  digitalWrite(ePin, HIGH);
  digitalWrite(fPin, HIGH);
  digitalWrite(gPin, LOW);
  digitalWrite(dpPin, HIGH);
}

void six() {
  digitalWrite(aPin, LOW);
  digitalWrite(bPin, HIGH);
  digitalWrite(cPin, HIGH);
  digitalWrite(dPin, HIGH);
  digitalWrite(ePin, HIGH);
  digitalWrite(fPin, HIGH);
  digitalWrite(gPin, LOW);
  digitalWrite(dpPin, HIGH);
}

void seven() {
  digitalWrite(aPin, LOW);
  digitalWrite(bPin, LOW);
  digitalWrite(cPin, LOW);
  digitalWrite(dPin, LOW);
  digitalWrite(ePin, LOW);
  digitalWrite(fPin, HIGH);
  digitalWrite(gPin, HIGH);
  digitalWrite(dpPin, HIGH);
}

void eight() {
  digitalWrite(aPin, LOW);
  digitalWrite(bPin, HIGH);
  digitalWrite(cPin, HIGH);
  digitalWrite(dPin, HIGH);
  digitalWrite(ePin, HIGH);
  digitalWrite(fPin, HIGH);
  digitalWrite(gPin, HIGH);
  digitalWrite(dpPin, HIGH);
}

void nine() {
  digitalWrite(aPin, LOW);
  digitalWrite(bPin, HIGH);
  digitalWrite(cPin, HIGH);
  digitalWrite(dPin, LOW);
  digitalWrite(ePin, HIGH);
  digitalWrite(fPin, HIGH);
  digitalWrite(gPin, HIGH);
  digitalWrite(dpPin, HIGH);
}

void showNumber(int num) {
  clearSegments();

  if (num == 0) zero();
  else if (num == 1) one();
  else if (num == 2) two();
  else if (num == 3) three();
  else if (num == 4) four();
  else if (num == 5) five();
  else if (num == 6) six();
  else if (num == 7) seven();
  else if (num == 8) eight();
  else if (num == 9) nine();
}

void displayDigit(int digitPin, int number) {
  turnOffDigits();

  showNumber(number);

  digitalWrite(digitPin, HIGH);

  delay(4);

  digitalWrite(digitPin, LOW);
}

void displayCounter() {
  displayDigit(gnd1, dig1);
  displayDigit(gnd2, dig2);
  displayDigit(gnd3, dig3);
  displayDigit(gnd4, dig4);
}

void incrementCounter() {
  dig1++;

  if (dig1 >= 10) {
    dig1 = 0;
    dig2++;
  }

  if (dig2 >= 10) {
    dig2 = 0;
    dig3++;
  }

  if (dig3 >= 10) {
    dig3 = 0;
    dig4++;
  }

  if (dig4 >= 10) {
    dig4 = 0;
  }
}

void updateLCD() {
  lcd.setCursor(0, 0);
  lcd.print("Counter: ");

  lcd.print(dig4);
  lcd.print(dig3);
  lcd.print(dig2);
  lcd.print(dig1);

  lcd.print("   ");
}

void setup() {
  pinMode(aPin, OUTPUT);
  pinMode(bPin, OUTPUT);
  pinMode(cPin, OUTPUT);
  pinMode(dPin, OUTPUT);
  pinMode(ePin, OUTPUT);
  pinMode(fPin, OUTPUT);
  pinMode(gPin, OUTPUT);
  pinMode(dpPin, OUTPUT);

  pinMode(gnd1, OUTPUT);
  pinMode(gnd2, OUTPUT);
  pinMode(gnd3, OUTPUT);
  pinMode(gnd4, OUTPUT);

  clearSegments();
  turnOffDigits();

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Counter:");
}

void loop() {
  displayCounter();

  if (millis() - previousTime >= interval) {
    previousTime = millis();

    incrementCounter();
    updateLCD();
  }
}