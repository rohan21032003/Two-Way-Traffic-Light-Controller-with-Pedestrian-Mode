Two-Way Traffic Light Controller with Pedestrian Mode (Arduino)

Overview
This project implements a **non-blocking two-way traffic light system** using Arduino.  
It uses `millis()` instead of `delay()` to ensure smooth, real-time operation and integrates a **pedestrian crossing mode** using a push button.

---

Features
- Two-way traffic signal control (Road A & Road B)
- Pedestrian override using push button
- Non-blocking timing using `millis()`
- State machine-based logic
- Efficient and realistic traffic transitions

---

Working Principle
The system operates using a **state machine**:

1. Road A → GREEN → YELLOW → RED  
2. Road B → GREEN → YELLOW → RED  
3. Cycle repeats continuously  

Pedestrian Mode
- Triggered by button press  
- All vehicle lights turn **RED**  
- Pedestrian LEDs turn **ON** for a fixed duration  
- System resumes normal operation after timeout  

---

Hardware Requirements
- Arduino UNO (or compatible)
- LEDs:
  - 2 × Green
  - 2 × Yellow
  - 2 × Red
  - 2 × White (Pedestrian)
- Resistors (220Ω recommended)
- Push Button
- Breadboard & Jumper wires

---

Pin Configuration

| Component        | Pin |
|------------------|-----|
| Green A          | 8   |
| Yellow A         | 9   |
| Red A            | 10  |
| White A          | 11  |
| Green B          | 5   |
| Yellow B         | 6   |
| Red B            | 7   |
| White B          | 4   |
| Button           | 3   |

---

Code Highlights
- Uses `millis()` for non-blocking delays
- Implements traffic logic using `switch-case`
- Edge detection for button press
- Clean and structured timing control

---

Circuit Diagram -

<img width="1678" height="846" alt="image" src="https://github.com/user-attachments/assets/f0dcc339-91c5-4405-9c80-5665d5e5e703" />

---

Future Improvements
- Add countdown timer display (7-segment / TM1637)
- Expand to **4-way traffic system**
- Add vehicle detection sensors
- Smart traffic optimization

---

Author
Rohan Bhardwaj

---

License
This project is open-source and available for learning and educational purposes.
