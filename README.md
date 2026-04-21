#  Smart Notice Board (Arduino + Bluetooth)

A smart Arduino-based notice board that receives messages via Bluetooth and displays them on a 16x2 I2C LCD. It allows users to store, view, prioritize, and clear messages wirelessly using a mobile device.

---

##  Features

*  Receive messages via Bluetooth
*  Store up to 5 messages
*  Smooth scrolling display for long messages
*  View priority message (first stored)
*  Display all stored messages
*  Clear all messages instantly

---

##  Components Used

* Arduino (Uno/Nano/etc.)
* HC-05 / HC-06 Bluetooth Module
* 16x2 I2C LCD Display
* Jumper Wires

---

##  Circuit Connections

###  Bluetooth Module

* TX → Pin 10 (Arduino RX via SoftwareSerial)
* RX → Pin 11 (Arduino TX via SoftwareSerial)

###  LCD (I2C)

* SDA → A4
* SCL → A5
* VCC → 5V
* GND → GND

---

##  How It Works

* Send messages from your phone using any Bluetooth terminal app
* Each message must end with `#`
* The system reads input until `#` and then processes it


##  Commands

| Command     | Description                   |
| ----------- | ----------------------------- |
| `CLEAR#`    | Clears all stored messages    |
| `SHOW#`     | Displays all messages         |
| `PRIORITY#` | Shows the first saved message |
| `Any Text#` | Stores the message            |

---

##  Example Usage

```
Meeting at 5#
Lunch time#
SHOW#
PRIORITY#
CLEAR#
```

---

##  Code Overview

* Uses `SoftwareSerial` for Bluetooth communication
* Uses `LiquidCrystal_I2C` for LCD control
* Stores messages using arrays
* Implements a scrolling effect for long messages

---

##  Limitations

* Can store only up to 5 messages
* Messages are not saved permanently (lost on power off)
* Fixed LCD size (16 characters per line)

---

##  Future Improvements

* Add EEPROM for permanent storage
* Increase message capacity
* Build a mobile app interface
* Add timestamps for messages
* Add delete/edit individual messages

---


This project is open-source and free to use for educational purposes.
