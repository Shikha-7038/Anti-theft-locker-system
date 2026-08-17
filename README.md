# 🔐 Anti-Theft Locker System

## 📌 Project Overview

The **Anti-Theft Locker System** is an Arduino-based electronic security system designed to provide password-protected access to a locker and respond to repeated unauthorized access attempts.

The system uses a **4×4 matrix keypad** for password entry, a **16×2 LCD** for user feedback, a **servo motor** as the locking mechanism, LEDs for visual status indication, and a buzzer for the security alarm.

The project was developed and tested in the **Wokwi Arduino simulation environment**.

## 🎯 Project Objective

The objective is to build a simple embedded security system demonstrating:
- Password-based authentication
- Electronic lock/unlock control
- Failed-attempt detection
- Security alarm activation
- Temporary system lockout
- Automatic relocking
- Visual and audio security indicators

## 🚀 Features

- 🔢 Password-based locker access
- 🔐 Servo-controlled locking mechanism
- 📺 16×2 LCD status display
- 🟢 Green LED for successful authentication
- 🔴 Red LED for failed authentication and security lockout
- 🔊 Buzzer-based security alarm
- 🚨 Maximum of 3 password attempts
- ⏱️ 10-second security lockout after 3 failed attempts
- 🔄 Automatic relocking after 5 seconds
- `*` key to clear the entered password
- `#` key to submit the password
- 🔄 Recovery after lockout

## 🛠️ Components Used

- Arduino UNO
- 4×4 Matrix Keypad
- 16×2 LCD
- Servo Motor
- Buzzer
- Green LED
- Red LED
- 2 × 220Ω Resistors
- Jumper wires

## 🔌 Pin Configuration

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

## 🔑 Password

Current default password:

```text
1234
```

Entered characters are displayed as `*` on the LCD.

| Key | Function |
|---|---|
| `0–9` | Enter password digits |
| `*` | Clear entered password |
| `#` | Submit password |

## ⚙️ How It Works

### Initial state

```text
Locker       → LOCKED
Servo        → 0°
Green LED    → OFF
Red LED      → OFF
Buzzer       → OFF
```

The LCD displays a password prompt.

### Correct password

Entering `1234#`:
- Grants access
- Turns the green LED ON
- Keeps the red LED OFF
- Moves the servo to 90°
- Displays `ACCESS GRANTED`
- Keeps the locker unlocked for 5 seconds

After 5 seconds, the servo returns to 0° and the locker automatically locks.

### Incorrect password

A wrong password:
- Denies access
- Increases the failed-attempt counter
- Uses the red LED to indicate the failed attempt
- Keeps the locker locked
- Displays the attempt number

### Three failed attempts

After 3 incorrect attempts:
- Buzzer activates
- Red LED remains ON
- Locker remains locked
- LCD displays `SECURITY ALERT / SYSTEM LOCKED`
- System enters a 10-second lockout

### Lockout recovery

After 10 seconds:
- Buzzer turns OFF
- Red LED turns OFF
- Failed-attempt counter resets
- System becomes ready again
- Locker remains locked

## 🔒 Servo Positions

```text
0°  → LOCKED
90° → UNLOCKED
```

## 🔄 Security Flow

```text
System Starts
     ↓
Locker Locked
     ↓
Enter Password
     ↓
Password Correct?
   /          \
 YES           NO
 ↓             ↓
Access       Access
Granted      Denied
 ↓             ↓
Green ON     Attempts +1
 ↓             ↓
Servo 90°    Attempts = 3?
 ↓           /       \
5 seconds  NO         YES
 ↓          ↓          ↓
Servo 0°  Try Again  Alarm
 ↓                    ↓
Locked            10-sec Lockout
                       ↓
                  System Ready
```

## 🧪 Testing and Results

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

## 🖥️ Simulation Environment

The project was developed and tested using the **Wokwi Arduino Simulator**.

The simulation was used to verify the complete circuit behavior, including keypad input, password authentication, LCD output, servo movement, LEDs, buzzer, automatic relocking, and security lockout.

## 📁 Project Structure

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

## 📄 Main Source File

The complete Arduino program is stored at:

```text
src/anti_theft_locker.ino
```

It handles keypad input, password verification, failed attempts, servo control, LCD messages, LED status, buzzer alarm, automatic relocking, lockout, and recovery.

## 🔐 Security Concepts Demonstrated

### Authentication
The correct password is required before access is granted.

### Access Control
Only successful authentication causes the servo to move to the unlocked position.

### Failed-Attempt Limiting
The system limits authentication attempts to reduce repeated guessing.

### Security Response
Repeated failed authentication activates an alarm and temporarily locks the system.

### Automatic Protection
The locker automatically returns to the locked state after the defined unlock period.

## 📚 Learning Outcomes

This project provided practice with:
- Arduino programming
- Embedded-system basics
- Keypad interfacing
- LCD interfacing
- Servo motor control
- Digital input/output
- LED and buzzer control
- Password authentication logic
- Failed-attempt handling
- Timer-based control using `millis()`
- Basic access-control concepts
- Security alarm logic
- Wokwi circuit simulation
- Technical project documentation

## 🔮 Future Improvements

Possible future improvements include:
- RFID authentication
- Fingerprint authentication
- Multiple authorized users
- Password-change functionality
- EEPROM-based password storage
- Mobile notifications
- Remote monitoring
- Real-time security alerts
- Physical locker integration
- Tamper detection
- Battery backup
- Cloud-based event logging

These are future possibilities and are **not part of the current implemented version**.

## ⚠️ Project Limitations

This is a simulated prototype, not a production-grade physical security system.

The current version:
- Uses a fixed password stored in the Arduino program
- Uses a simulated servo as the locker mechanism
- Uses Wokwi instead of physical hardware for testing
- Does not provide remote monitoring or notifications
- Does not include encrypted credential storage

## 🎓 Project Purpose

This project was created as a hands-on learning project combining embedded programming with basic cybersecurity and access-control concepts.

It demonstrates how authentication decisions can control physical access and how repeated failed authentication can trigger a security response.

## 👩‍💻 Author

**Shikha**

## ⭐ Project Status

**Completed and Tested ✅**

All implemented core features and the complete security workflow were successfully tested in the Wokwi simulation environment.
