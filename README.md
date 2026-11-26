# Scoops Up: Ice Cream Stacker

**Module 2: Interactive Devices** · Creative Embedded Systems (COMS BC3930), Fall 2026

An ice cream shop game played with a homemade ESP32 controller. Scoops fall from the sky. Move the cone to catch the right flavors and build each customer's order from the bottom up before they run out of patience.

**Play it:** https://kyjuanyacf.github.io/esp32-Scoops-Up/

---

## How to play

- Click the joystick to **open the shop** and start the game.
- The **order ticket** on the right lists the flavors the customer wants, top to bottom, the way they'll stack on the cone.
- **Random scoops fall** from the top of the screen. Catch the ones you need and dodge the rest.
- Caught the wrong flavor? **Toss it** off the top of your cone.
- Every scoop that falls uses up some of the customer's **patience**. Finish the order before the bar runs out!
- Orders start at **3 scoops** and get **one scoop longer** each time you complete one.
- If a customer runs out of patience, they leave and you get a **strike**. **3 strikes** and the shop closes. 

| Ticket symbol | Meaning |
|---|---|
| ♡ | Correct scoop on the cone |
| x | Wrong scoop, toss it! |
| <- | The flavor you need next |

## Controls

| Control | What it does |
|---|---|
| **Joystick** (left/right) | Moves the cone |
| **Potentiometer** (knob) | How fast the scoops fall |
| **Joystick click** (press down) | Start the game / toss the top scoop / restart after game over |

**No controller?** Use the keyboard: **← →** to move, **Space** to click, **− / +** to change the speed.

---

## Hardware

- LILYGO TTGO T-Display (ESP32)
- Joystick (with built-in push switch)
- Potentiometer
- Breadboard
- 14 jumper wires
- USB-C cable (power + data)

### Wiring

| Part | Part pin | ESP32 pin |
|---|---|---|
| Joystick | GND | GND |
| | +5V | **3V** |
| | VRx | G39 |
| | VRy | G32 |
| | SW | G33 |
| Potentiometer | outer legs | 3V and GND |
| | middle leg | G36 |

---

## How it works

1. **The ESP32** (`ice_cream_esp32/ice_cream_esp32.ino`) reads the joystick, switch, and knob and sends them to the laptop as one line of text, about 10 times a second:
   ```
   x,y,z,pot
   1890,1920,1,2300
   ```
   The joystick and knob values range from 0 to 4095. The switch (`z`) is `1` normally and `0` when pressed. The T-Display screen shows the game instructions.
2. **The game** (`sketch.js`) reads those lines in the browser using the **Web Serial API**, then uses the numbers to move the cone, set the speed, and handle clicks.

---

## Running it

### 1. Upload the ESP32 code
1. Open `ice_cream_esp32/ice_cream_esp32.ino` in the Arduino IDE.
2. Install the **TFT_eSPI** library and set it up for the T-Display (in `User_Setup_Select.h`, use `Setup25_TTGO_T_Display.h`).
3. Select the **ESP32 Dev Module** board and your port, then upload.

### 2. Play
1. Open the game in **Chrome or Edge** (Web Serial doesn't work in Safari or Firefox).
2. Click **Connect ESP32** and choose your board's port.
3. Hold the joystick still for a second. The game uses the first reading as the joystick's center.
4. Click the joystick to start.

---

## Files

```
esp32-Scoop-s-Up/
├── index.html               ← web page + styling
├── sketch.js                ← the game
├── ice_cream_esp32/
│   └── ice_cream_esp32.ino  ← ESP32 code
├── shop.png                 ← shop background
├── cone.png                 ← cone
├── scoop1.png … scoop11.png ← 11 ice cream flavors
└── rainyhearts.ttf          ← pixel font
```
