# Anti-Theft Locker System — Project Documentation

## 1. Project Overview

The **Anti-Theft Locker System** is an Arduino-based electronic security prototype that provides password-protected locker access and responds to repeated incorrect password attempts.

The system uses a **4×4 matrix keypad** for password entry, a **16×2 LCD** for user feedback, a **servo motor** as the locking mechanism, green and red LEDs for status indication, and a buzzer for the security alarm.

The project was developed and tested using the **Wokwi Arduino simulation environment**.

## 2. Project Objective

The objective is to demonstrate a simple embedded access-control system with:
- Password-based authentication
- Electronic lock and unlock control
- Failed-attempt detection
- Security alarm activation
- Temporary lockout after repeated failures
- Automatic relocking
- Visual and audio status indicators

## 3. Components

### Hardware / Simulated Components
- Arduino UNO
- 4×4 Matrix Keypad
- 16×2 LCD
- Servo Motor
- Buzzer
- Green LED
- Red LED
- 2 × 220Ω Resistors
- Jumper wires

### Software / Tools
- Arduino-compatible C/C++ code
- Wokwi Arduino Simulator
- VS Code
- Git/GitHub

## 4. System Architecture

```text
                  ┌─────────────────┐
                  │   4×4 Keypad    │
                  │ Password Input  │
                  └────────┬────────┘
                           │
                           ↓
                  ┌─────────────────┐
                  │   Arduino UNO   │
                  │ Authentication  │
                  │ Security Logic  │
                  └───┬────┬────┬────┘
                      │    │    │
          ┌───────────┘    │    └────────────┐
          ↓                ↓                 ↓
   ┌────────────┐   ┌────────────┐    ┌────────────┐
   │    LCD     │   │    LEDs    │    │   Buzzer   │
   │  Messages  │   │   Status   │    │   Alarm    │
   └────────────┘   └────────────┘    └────────────┘
                           │
                           ↓
                    ┌────────────┐
                    │   Servo    │
                    │ Lock/Unlock│
                    └────────────┘
```

## 5. Pin Configuration

| Component | Arduino Pin |
|---|---|
| Keypad Row 1 | D9 |
| Keypad Row 2 | D8 |
| Keypad Row 3 | D7 |
| Keypad Row 4 | D6 |
| Keypad Column 1 | D5 |
| Keypad Column 2 | D4 |
| Keypad Column 3 | D3 |
| Keypad Column 4 | D2 |
| Buzzer | D10 |
| Servo Motor | D11 |
| LCD RS | D12 |
| LCD E | D13 |
| LCD D4 | A0 |
| LCD D5 | A1 |
| LCD D6 | A2 |
| LCD D7 | A3 |
| Red LED | A4 |
| Green LED | A5 |

### LED Connections

```text
Green: A5 → 220Ω resistor → LED A → LED C → GND
Red:   A4 → 220Ω resistor → LED A → LED C → GND
```

## 6. Password Configuration

Current password:

```text
1234
```

Entered password characters are displayed as `*`.

| Key | Function |
|---|---|
| `0–9` | Enter password digits |
| `*` | Clear password |
| `#` | Submit password |

## 7. Locking Mechanism

The servo represents the locker lock.

```text
0°  → LOCKED
90° → UNLOCKED
```

The servo starts at 0°. After successful authentication it moves to 90°, remains unlocked for 5 seconds, and then returns to 0°.

## 8. System Operation

### Initial State

```text
Servo      → 0° / LOCKED
Green LED  → OFF
Red LED    → OFF
Buzzer     → OFF
```

### Correct Password

Entering:

```text
1234#
```

causes:
1. Access to be granted.
2. Green LED to turn ON.
3. Red LED to remain OFF.
4. Servo to move to 90°.
5. LCD to display access-granted information.
6. A 5-second unlock timer to start.

After 5 seconds, the servo returns to 0° and the locker automatically locks.

### Incorrect Password

A wrong password:
1. Denies access.
2. Increases the failed-attempt counter.
3. Turns the red LED ON to indicate the failed attempt.
4. Keeps the locker locked.
5. Displays the attempt number on the LCD.

### Three Failed Attempts

After 3 incorrect attempts:
- Buzzer activates.
- Red LED remains ON.
- Locker remains locked.
- LCD displays the security-alert/lockout message.
- A 10-second lockout begins.

### Lockout Recovery

After 10 seconds:
- Buzzer turns OFF.
- Red LED turns OFF.
- Failed-attempt counter resets.
- System becomes ready again.
- Locker remains locked.

## 9. Timing Behavior

```text
Automatic unlock duration: 5 seconds
Security lockout duration: 10 seconds
Maximum failed attempts: 3
```

The program uses `millis()` for timing.

## 10. Complete Security Workflow

```text
System Starts
     ↓
Locker Locked
     ↓
Enter Password
     ↓
Password Correct?
   /           YES           NO
 ↓             ↓
Access       Access
Granted      Denied
 ↓             ↓
Green ON     Attempts +1
 ↓             ↓
Servo 90°    Attempts = 3?
 ↓           /       5 seconds  NO         YES
 ↓          ↓          ↓
Servo 0°  Try Again  Alarm
 ↓                    ↓
Locked            Lockout 10 sec
                       ↓
                  System Ready
```

## 11. Security Logic

### Authentication
The system compares the entered password with the configured password. Only a correct password allows the locker to unlock.

### Attempt Limiting
The system allows a maximum of 3 failed attempts before activating the security lockout.

### Security Response
After the third failed attempt, the red LED and buzzer are activated and the system is locked for 10 seconds.

### Automatic Protection
After successful authentication, the locker automatically returns to the locked state after 5 seconds.

## 12. User Feedback

### LCD
Displays startup, password-entry, access-granted, access-denied, attempt, security-alert, lockout, and ready-state messages.

### Green LED
Indicates successful authentication and the unlocked state.

### Red LED
Indicates an incorrect authentication attempt and remains active during the security lockout.

### Buzzer
Provides the audible security alert during the lockout.

### Servo
Represents the physical lock:

```text
0°  → Locked
90° → Unlocked
```

## 13. Testing and Results

The completed system was tested in Wokwi.

| Test | Result |
|---|---|
| Correct password authentication | ✅ Passed |
| Servo unlock | ✅ Passed |
| Automatic relocking after 5 seconds | ✅ Passed |
| Incorrect password detection | ✅ Passed |
| Failed-attempt counting | ✅ Passed |
| Three failed attempts | ✅ Passed |
| Buzzer security alarm | ✅ Passed |
| 10-second lockout | ✅ Passed |
| Recovery after lockout | ✅ Passed |
| Password clearing with `*` | ✅ Passed |
| Green LED verification | ✅ Passed |
| Red LED verification | ✅ Passed |
| LCD messages | ✅ Passed |

### Test 1 — Correct Password

Input:

```text
1234#
```

Observed:
- Access granted
- Green LED turns ON
- Servo moves to 90°
- LCD displays access-granted information
- Locker automatically locks after 5 seconds

**Result: Passed**

### Test 2 — Incorrect Password

A wrong password was entered.

Observed:
- Access denied
- Red LED turns ON
- Servo remains locked
- LCD displays the failed-attempt number

**Result: Passed**

### Test 3 — Three Failed Attempts

Three incorrect password attempts were entered.

Observed:
- Security alarm activates
- Buzzer turns ON
- Red LED remains ON
- Locker remains locked
- LCD displays the security-alert/lockout message
- System enters a 10-second lockout

**Result: Passed**

### Test 4 — Recovery After Lockout

After the 10-second lockout, the correct password was entered.

Observed:
- System returns to ready state
- Buzzer turns OFF
- Red LED turns OFF
- Correct password is accepted
- Green LED turns ON
- Servo unlocks

**Result: Passed**

### Test 5 — Password Clear

Password digits were entered and then `*` was pressed.

Observed:
- Entered password was cleared
- System returned to password-entry mode
- Correct password could subsequently be entered successfully

**Result: Passed**

### LED Verification

Both LEDs were verified during their intended states:

```text
Green LED → Successful authentication
Red LED   → Failed authentication / security lockout
```

**Result: Passed**

## 14. Simulation

The complete circuit was developed and tested in the Wokwi Arduino Simulator.

The simulation verifies keypad input, password authentication, LCD output, servo movement, green LED operation, red LED operation, buzzer operation, automatic relocking, failed-attempt handling, security lockout, and lockout recovery.

The Wokwi simulation link is stored in:

```text
simulation/wokwi_simulation_link.txt
```

## 15. Project Structure

```text
Anti-Theft-Locker/
│
├── src/
│   └── anti_theft_locker.ino
│
├── circuit_diagram/
│   └── anti_theft_locker_circuit.png
│
├── docs/
│   └── project_documentation.md
│
├── simulation/
│   └── wokwi_simulation_link.txt
│
├── screenshots/
│   ├── 01_wokwi_complete_circuit.png
│   ├── 02_access_granted.png
│   ├── 03_access_denied.png
│   ├── 04_security_alert.png
│   └── 05_lcd_security_alert.png
│
└── README.md
```

## 16. Limitations

This project is a simulated prototype, not a production-grade physical security system.

Current limitations:
- Password is fixed in the Arduino program.
- Servo represents the locker mechanism.
- Testing was performed in Wokwi.
- No remote monitoring or notification system is implemented.
- Credentials are not stored using encrypted storage.
- No physical tamper-detection mechanism is implemented.

## 17. Future Improvements

Possible future improvements:
- RFID authentication
- Fingerprint authentication
- Password-change functionality
- Multiple authorized users
- EEPROM-based password storage
- Mobile notifications
- Remote monitoring
- Real-time security alerts
- Physical locker integration
- Tamper detection
- Battery backup
- Cloud-based event logging

These are future possibilities and are not part of the current implemented version.

## 18. Learning Outcomes

This project provided hands-on practice with:
- Arduino programming
- Embedded-system concepts
- Keypad interfacing
- LCD interfacing
- Servo motor control
- Digital input/output
- LED and buzzer control
- Password authentication
- Failed-attempt handling
- Timer-based control using `millis()`
- Basic access-control concepts
- Security alarm logic
- Wokwi circuit simulation
- Technical project documentation

## 19. Conclusion

The Anti-Theft Locker System successfully demonstrates a password-protected electronic access-control system.

The completed prototype can distinguish between correct and incorrect authentication attempts, provide visual and audio feedback, unlock the simulated locker using a servo, automatically relock after a defined period, and activate a temporary security lockout after repeated failed attempts.

All implemented core functions were tested successfully in the Wokwi simulation environment.

## 20. Project Status

**Completed and Tested ✅**

The final implementation contains the tested source code, circuit diagram, simulation reference, screenshots, and project documentation.

## 21. Author

**Shikha**
