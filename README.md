# 🔐 Smart Door Lock System

This project implements a smart door lock system using **buttons, a joystick, a motor, OLED display, LEDs, and a buzzer** to control and monitor door operations.

---

## ⚙️ Main Features

### ① Password Setting
- The door lock password consists of **4 numeric digits**.  
- The default password is **`2023`**.

---

### ② Input Devices
#### 🎛 Buttons
| Button | Function |
|--------|-----------|
| **Button 1** | If the entered number matches the password, the door unlocks. Otherwise, it remains locked. |
| **Button 2** | If the door is open, this button closes it. |
| **Button 3** | Reads the current joystick values (x, y) to modify the entered password. |

#### 🕹️ Joystick
- The joystick is used to change the input numbers when **Button 3** is pressed.

---

### ③ Motor Control
- The **motor rotates** to **unlock** the door and **rotates in reverse** to **lock** it.  
- The motor operates for **1 second per action**.  
- If the door is already open, it will not open again; likewise, if it’s locked, it will not lock again.

---

### ④ OLED Display
- The OLED screen shows:
  - Door status (Locked / Unlocked)  
  - Temperature and humidity  
  - Current password input  

---

### ⑤ Buzzer & LED Indicators
- **Red LED** turns on when the door is locked.  
- **Green LED** turns on when the door is unlocked.  
- The **buzzer** emits distinct sounds for:
  1. Unlocking  
  2. Locking  
  3. Incorrect password entry  

---

### ⑥ Auto-Lock Feature
- If the door remains **unlocked** and there is **no activity for 30 seconds**, it will **automatically lock**.
