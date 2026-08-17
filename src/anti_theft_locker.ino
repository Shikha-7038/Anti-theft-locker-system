#include <Keypad.h>
#include <Servo.h>
#include <LiquidCrystal.h>

// ==========================================
// ANTI-THEFT LOCKER SYSTEM
// FINAL WORKING VERSION
// ==========================================


// ------------------------------------------
// KEYPAD CONFIGURATION
// ------------------------------------------

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);


// ------------------------------------------
// PASSWORD CONFIGURATION
// ------------------------------------------

String enteredPassword = "";

const String correctPassword = "1234";


// ------------------------------------------
// FAILED ATTEMPTS
// ------------------------------------------

int failedAttempts = 0;

const int maxAttempts = 3;


// ------------------------------------------
// BUZZER
// ------------------------------------------

const int buzzerPin = 10;


// ------------------------------------------
// SERVO
// ------------------------------------------

Servo lockServo;

const int servoPin = 11;

const int lockedPosition = 0;
const int unlockedPosition = 90;


// ------------------------------------------
// LCD
// ------------------------------------------

// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 13, A0, A1, A2, A3);


// ------------------------------------------
// LEDS
// ------------------------------------------

const int greenLedPin = A5;
const int redLedPin = A4;


// ------------------------------------------
// UNLOCK TIMER
// ------------------------------------------

bool lockerUnlocked = false;

const unsigned long unlockDuration = 5000;

unsigned long unlockStartTime = 0;


// ------------------------------------------
// LOCKOUT TIMER
// ------------------------------------------

bool systemLocked = false;

const unsigned long lockoutDuration = 10000;

unsigned long lockoutStartTime = 0;


// ------------------------------------------
// PASSWORD SCREEN
// ------------------------------------------

void showPasswordPrompt() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Enter Password:");

  lcd.setCursor(0, 1);
}


// ------------------------------------------
// SETUP
// ------------------------------------------

void setup() {

  Serial.begin(9600);

  // Buzzer
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  // LEDs
  pinMode(greenLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);

  digitalWrite(greenLedPin, LOW);
  digitalWrite(redLedPin, LOW);

  // Servo
  lockServo.attach(servoPin);
  lockServo.write(lockedPosition);

  // LCD
  lcd.begin(16, 2);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ANTI-THEFT");
  lcd.setCursor(0, 1);
  lcd.print("LOCKER SYSTEM");

  delay(2000);

  showPasswordPrompt();
}


// ------------------------------------------
// MAIN LOOP
// ------------------------------------------

void loop() {

  // ========================================
  // UNLOCKED STATE
  // ========================================

  if (lockerUnlocked) {

    unsigned long elapsedTime =
      millis() - unlockStartTime;

    if (elapsedTime < unlockDuration) {
      return;
    }

    // Automatically lock again
    lockerUnlocked = false;

    lockServo.write(lockedPosition);

    digitalWrite(greenLedPin, LOW);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Locker LOCKED");
    lcd.setCursor(0, 1);
    lcd.print("Enter Password");

    delay(1000);

    showPasswordPrompt();

    return;
  }


  // ========================================
  // LOCKOUT STATE
  // ========================================

  if (systemLocked) {

    unsigned long elapsedTime =
      millis() - lockoutStartTime;

    if (elapsedTime < lockoutDuration) {

      digitalWrite(buzzerPin, HIGH);
      digitalWrite(redLedPin, HIGH);

      return;
    }

    // Lockout finished
    systemLocked = false;

    digitalWrite(buzzerPin, LOW);
    digitalWrite(redLedPin, LOW);

    failedAttempts = 0;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("System Ready");
    lcd.setCursor(0, 1);
    lcd.print("Enter Password");

    delay(1000);

    showPasswordPrompt();

    return;
  }


  // ========================================
  // READ KEYPAD
  // ========================================

  char key = keypad.getKey();

  if (key) {

    // ======================================
    // SUBMIT PASSWORD
    // ======================================

    if (key == '#') {

      // ------------------------------------
      // CORRECT PASSWORD
      // ------------------------------------

      if (enteredPassword == correctPassword) {

        failedAttempts = 0;

        // Green LED ON
        digitalWrite(greenLedPin, HIGH);

        // Red LED OFF
        digitalWrite(redLedPin, LOW);

        // Unlock servo
        lockServo.write(unlockedPosition);

        lockerUnlocked = true;

        unlockStartTime = millis();

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("ACCESS GRANTED");
        lcd.setCursor(0, 1);
        lcd.print("UNLOCKING...");
      }


      // ------------------------------------
      // WRONG PASSWORD
      // ------------------------------------

      else {

        failedAttempts++;

        // Red LED ON
        digitalWrite(redLedPin, HIGH);

        // Green LED OFF
        digitalWrite(greenLedPin, LOW);

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("ACCESS DENIED");
        lcd.setCursor(0, 1);
        lcd.print("Attempt: ");
        lcd.print(failedAttempts);

        delay(1500);


        // ----------------------------------
        // THREE FAILED ATTEMPTS
        // ----------------------------------

        if (failedAttempts >= maxAttempts) {

          systemLocked = true;

          lockoutStartTime = millis();

          digitalWrite(buzzerPin, HIGH);
          digitalWrite(redLedPin, HIGH);

          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("SECURITY ALERT");
          lcd.setCursor(0, 1);
          lcd.print("SYSTEM LOCKED");
        }

        else {

          digitalWrite(redLedPin, LOW);

          showPasswordPrompt();
        }
      }

      // Clear entered password
      enteredPassword = "";
    }


    // ======================================
    // CLEAR PASSWORD
    // ======================================

    else if (key == '*') {

      enteredPassword = "";

      digitalWrite(redLedPin, LOW);
      digitalWrite(greenLedPin, LOW);

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Password Clear");
      lcd.setCursor(0, 1);
      lcd.print("Enter Again");

      delay(1000);

      showPasswordPrompt();
    }


    // ======================================
    // NORMAL KEY
    // ======================================

    else {

      enteredPassword += key;

      // Display * instead of actual password
      lcd.print("*");
    }
  }
}