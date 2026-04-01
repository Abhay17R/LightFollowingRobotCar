# 🚗 Light Following Robot Car with Melody Modes  
### Arduino-Based Smart Robot | IR Sensors | Motor Driver | Mode Switch | Buzzer Tunes

## 📸 Project Preview  
[![Screenshot-2025-11-29-223743.png](https://i.postimg.cc/4dHcBcQf/Screenshot-2025-11-29-223743.png)](https://postimg.cc/9RVzfrkK)

This project is a **Light-Following Robot Car** that moves towards a light source using two photo sensors.  
It also includes a **three-mode button system**:

- 🔊 Mode 0 → Song 1  
- 🎵 Mode 1 → Song 2  
- 🤫 Mode 2 → Silent  

Songs only play when the robot stops (no light detected).

---

## ⭐ Features

- 🚕 Autonomous **light-following behaviour**  
- 🎚 **3-mode button system** for song switching  
- 🎶 Non-blocking **melody playback**  
- ⚙ Responsive delay system (no freezing)  
- 🔄 Real-time movement based on sensor readings  

---

## 🔧 Hardware Requirements

- Arduino Uno
- Motor driver  
- 4 × DC Motors  
- 2 × LDR Sensor modules  
- Buzzer  
- Push Button (Mode switch)  
- Battery Pack  
- Jumper wires  

---

## 🛠 Working Principle

### 1️⃣ Light Detection  
The robot compares light on **left (S1)** and **right (S2)** sensors.

### 2️⃣ Movement Logic

| S1 | S2 | Robot Action |
|----|----|--------------|
| LOW | LOW | Move Forward |
| HIGH | LOW | Turn Right |
| LOW | HIGH | Turn Left |
| HIGH | HIGH | Stop |

### 3️⃣ Melody Logic  
When both sensors detect darkness:

- Mode 0 → Play *Song 1*  
- Mode 1 → Play *Song 2*  
- Mode 2 → Stay silent  

---


## 🔌 Circuit / Wiring Diagram  
[![Screenshot-2025-11-29-224002.png](https://i.postimg.cc/x8YdMNsv/Screenshot-2025-11-29-224002.png)](https://postimg.cc/9R8Vj0H0)

**Key Wiring Summary**  
- Motors → Pins **2, 3, 4, 5**  
- Sensors → Pins **A0, A1**  
- Buzzer → Pin **11**  
- Mode Switch → Pin **9 (active HIGH)**  

---

## 🔮 Future Improvements

- Obstacle avoidance using Ultrasonic  
- PID-based smooth turning  
- Bluetooth control via Android app  
- OLED screen for mode display  
- Rechargeable lithium pack  

---

