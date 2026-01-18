## Lab Act 1

The logic of this sketch is divided into three main parts: the variable definition, the initialization, and the looping sequence.

### 1. Pin Configuration
The LEDs are stored in an **integer array**:
`int ledPins[5] = {12, 11, 10, 9, 8};`
This allows the code to reference all five LEDs by their index (0 to 4) rather than calling each pin individually, making the code much shorter and easier to manage.

### 2. The Setup Function
Inside `void setup()`, we use a `for` loop to initialize the pins:
* The loop runs 5 times.
* `pinMode(ledPins[i], OUTPUT)` sets each pin in the array as an output.
* This is more efficient than writing `pinMode` five separate times.

### 3. The Loop Function (The Animation)
The `void loop()` creates the "chasing" visual effect using two distinct phases:

* **Phase A (Turning ON):** A `for` loop cycles through the array from index 0 to 4. It sets each pin to `HIGH` (ON) with a **200ms delay** between each. This creates the appearance of a light bar "filling up."
* **Phase B (Turning OFF):** A second `for` loop cycles through the array again. It sets each pin to `LOW` (OFF) with a **200ms delay**. This makes the LEDs turn off one by one in the same order they turned on.



---

**Technical Summary:**
- **Total Cycle Time:** 2 seconds (10 steps × 200ms).
- **Pattern:** Sequential "Wipe On" followed by "Wipe Off."

## Lab Act 2: Sequential LED Fading with PWM

This project demonstrates the use of **Pulse Width Modulation (PWM)** and **nested while-loops** to create a smooth, sequential fading effect across five LEDs. Unlike simple digital switching, this project controls the power delivered to each LED to transition brightness levels.

## 1. Circuit Schematic & Hardware
The circuit uses an Arduino Uno to control five LEDs via a breadboard.

* **LED Connections:** The LEDs are connected to Digital Pins **8, 9, 10, 11, and 12**.
* **PWM Functionality:** Pins 9, 10, and 11 on the Arduino Uno are hardware PWM-capable. The code uses `analogWrite` to simulate a fading effect across the entire sequence.
* **Protection:** Each LED is paired with a current-limiting resistor to ensure the components operate within safe voltage and current limits.
* **Common Rail:** The cathodes of all LEDs are connected to the ground (GND) rail of the breadboard.



## 2. Code Explanation

The logic is built using `while` loops to manage both the LED sequence and the individual brightness increments.

### A. Initialization
In the `setup()` function, a `while` loop iterates through the `ledPins` array:

```cpp
int i = 0;
while (i < numLeds) {
  pinMode(ledPins[i], OUTPUT);
  i++;
}

```

## Lab Act 3: Multi-Sensor Fire Alarm System

This project involves creating an intelligent fire detection system using an Arduino Uno, a thermistor (temperature sensor), and a photoresistor (light sensor). The system uses dual-condition logic to minimize false alarms, triggering only when both high heat and intense light are detected.

## 1. Hardware & Circuit Configuration
The circuit integrates multiple analog and digital components to monitor environmental changes.

* **Inputs:**
    * **Thermistor (Analog Pin A0):** Measures ambient temperature using a voltage divider circuit with a 10kΩ resistor.
    * **Photoresistor (Analog Pin A2):** Monitors light intensity to detect the presence of flames or sudden brightness.
* **Outputs:**
    * **Buzzer (Digital Pin 11):** Provides an audible alarm using specific frequencies.
    * **LED (Digital Pin 12):** Provides a visual flashing alert during an alarm state.


## 2. Code Logic & Functionality

The code is designed to be "dynamic," meaning it calibrates itself based on the environment when it first starts.

### A. Dynamic Calibration (The Setup)
During `setup()`, the system performs a one-time "ambient" light reading.
* It calculates a `LIGHT_THRESHOLD` by multiplying the room's current brightness by a **Safety Factor (1.5)**. 
* This prevents the alarm from going off just because the room lights are on; it requires a light source significantly brighter than the initial ambient level to trigger.

### B. Mathematical Temperature Conversion
The `readTemperature()` function uses the **Steinhart-Hart equation** to convert raw analog data into Celsius:
1.  **Voltage Calculation:** Converts the 0-1023 analog value into a voltage.
2.  **Resistance Calculation:** Determines the thermistor's current resistance based on the voltage divider.
3.  **Logarithmic Conversion:** Uses the B-coefficient formula to derive the temperature in Kelvin, then subtracts 273.15 for Celsius.

### C. The Alarm Condition (Dual-Logic)
The `setAlarm()` function is the "brain" of the system. It uses a **Boolean AND operator (`&&`)**:
```cpp
bool fireDetected = (temperature >= TEMP_THRESHOLD) && (brightness >= LIGHT_THRESHOLD);
```
# Lab Act 4: Serial-Controlled Latching Alarm

This project demonstrates the implementation of a **latching alarm system** using an Arduino Uno and a photoresistor. The system is unique because once a light threshold is triggered, the alarm stays active (latches) even if the light level drops, until a specific manual override command is sent via the Serial Monitor.

## 1. Hardware Configuration
The circuit setup focuses on light sensing and visual alerting:

* **Photoresistor (Input - Pin A2):** Monitors ambient light levels.
* **LED (Output - Pin 8):** Serves as the visual alarm indicator.
* **Current Limiting:** A resistor is placed in series with the LED to protect it from overcurrent.


## 2. Code Logic & Key Features

The sketch introduces two advanced programming concepts: **State Persistence (Latching)** and **Serial Communication Handling**.

### A. Latching State Variable
Unlike previous labs where an LED might turn off immediately when a condition is no longer met, this code uses a `bool alarm_active` variable.
* Once `currentBrightness` hits **220**, `alarm_active` becomes `true`.
* The LED will continue to blink indefinitely even if the room goes dark, because nothing in the standard loop resets this variable to `false`.

### B. Serial Input Processing (`checkSerialInput`)# Lab Act 5: Cross-Platform Arduino Control via Python

This project, developed for the midterm examination, demonstrates a **full-stack hardware control system**. It integrates a C++ modular Arduino header, an Arduino sketch for logic handling, and a Python-based GUI terminal for remote serial communication.

## 1. Modular System Architecture
The project is split into three distinct files to demonstrate professional coding practices like **encapsulation** and **modularization**.

### A. The Header File (`ledheader.h`)
Instead of putting all the code in one file, custom functions were created to handle LED states.
* **Initialization:** `initLEDPins()` sets Pins 8, 9, and 10 as outputs and ensures they start in a `LOW` (OFF) state.
* **Toggling Logic:** `toggleLED()` reads the current state of a pin and writes the opposite value, allowing a single keypress to act as both an ON and OFF switch.
* **Global Commands:** `turnAllOn()` and `turnAllOff()` provide batch control for the entire LED array.


### B. The Arduino Sketch (.ino)
The Arduino acts as the "Server" in this setup. It listens to the Serial buffer and executes commands based on specific characters:
* **`toupper()` Integration:** The code converts all inputs to uppercase, making it user-friendly regardless of whether the user types 'r' or 'R'.
* **Switch-Case Logic:** A clean switch-case block maps characters (R, G, B, A, O) to the functions defined in the header file.

### C. The Python Controller (.py)
The Python script acts as the "Client" or remote interface.
* **Serial Library:** It uses `pyserial` to connect to `COM6` at a baud rate of **9600**.
* **Input Cleaning:** It uses `.encode()` to send data over the serial port and `.decode().strip()` to read the Arduino's feedback.
* **Dynamic Menu:** The script uses `os.system('cls')` to provide a clean, refreshing command-line interface for the user.


## 2. Hardware Setup
The circuit utilizes an Arduino Uno and three LEDs representing different color channels:
* **Red LED:** Connected to **Digital Pin 8**.
* **Green LED:** Connected to **Digital Pin 9**.
* **Blue LED:** Connected to **Digital Pin 10**.
* **Wiring:** Each LED is protected by a 220Ω resistor and shares a common ground (GND) connection.

## 3. Command Protocol Table

| Key | Action | Response from Arduino |
| :--- | :--- | :--- |
| **R** | Toggles Red LED | "Red LED Toggled" |
| **G** | Toggles Green LED | "Green LED Toggled" |
| **B** | Toggles Blue LED | "Blue LED Toggled" |
| **A** | All LEDs ON | "All LEDs ON" |
| **O** | All LEDs OFF | "All LEDs OFF" |
| **X** | Exit Python App | (Application Closes) |

## 4. How to Run
1.  Upload the `.ino` file and the `ledheader.h` to your Arduino.
2.  Ensure the Arduino is connected to the port defined in the Python script (e.g., `COM6`).
3.  Run the Python script.
4.  Enter commands in the terminal to control the hardware in real-time.
The system listens for user commands through the Arduino Serial Monitor.
* **String Manipulation:** The code uses `input.toLowerCase()` and `input.trim()` to ensure the command is "case insensitive." This means "STOP", "Stop", and "stop" will all work equally well.
* **Manual Reset:** When the word **"stop"** is received, `alarm_active` is set to `false`, effectively "unlatching" the alarm and turning off the LED.

# Lab Act 6: Bi-Directional Serial Communication (Arduino & Python)

This project establishes a full-duplex communication bridge between an Arduino Uno and a Python script. It demonstrates **event-driven programming** where hardware inputs (buttons) trigger software actions, which then loop back to control hardware outputs (LEDs).

## 1. System Architecture
The system is divided into three functional layers:

### A. Modular Header (`ledheader.h`)
To maintain clean code, LED operations are abstracted into a header file:
* **Pins Used:** Red (7), Green (6), and Blue (5).
* **`toggleLED(int pin)`:** A streamlined function that reads the current state of a pin and writes the inverse (`!digitalRead`), allowing one command to handle both ON and OFF states.

### B. Arduino Logic (The "Transceiver")
The Arduino acts as both a sensor node and an actuator:
* **Edge Detection:** The code compares `prevBtnState` with `currBtnState`. This ensures that a signal is only sent **once** per button press (on the falling edge), preventing a flood of data.
* **INPUT_PULLUP:** The buttons use internal pull-up resistors, meaning they read `HIGH` by default and `LOW` when pressed.
* **Outbound:** When a button is pressed, the Arduino sends a character ('R', 'G', or 'B') to Python.
* **Inbound:** When the Arduino receives a numeric command ('1', '2', or '3') from Python, it toggles the corresponding LED.


### C. Python Script (The "Logic Engine")
The Python script processes the data and sends back instructions:
* **Handshaking:** It waits for the Arduino to initialize (`time.sleep(2)`).
* **Data Routing:** It listens for characters. If it receives an 'R', it immediately sends back a '1'. This creates a "Remote Control" loop where the button press actually goes through the computer before lighting the LED.


## 2. Hardware Configuration
The circuit features a high-density breadboard setup:
* **Inputs:** Three pushbuttons connected to Digital Pins **10, 11, and 12**.
* **Outputs:** Three LEDs (Red, Green, Blue) connected to Digital Pins **5, 6, and 7**.
* **Wiring:** Each LED is protected by a resistor, and each button is tied to ground, utilizing the Arduino's internal pull-up resistors to simplify wiring.

## 3. Communication Protocol

| Action | Arduino Sends | Python Receives | Python Sends | Result |
| :--- | :---: | :---: | :---: | :--- |
| **Press Red Button** | "R" | "R" | "1" | **Red LED Toggles** |
| **Press Green Button** | "G" | "G" | "2" | **Green LED Toggles** |
| **Press Blue Button** | "B" | "B" | "3" | **Blue LED Toggles** |

## 4. How to Initialize
1.  Connect the Arduino and identify the correct COM port (e.g., `COM5`).
2.  Upload the Arduino sketch (ensure `ledheader.h` is in the same folder).
3.  Close the Arduino Serial Monitor (to free the port).
4.  Run the Python script.
5.  Press a button on the breadboard; you will see the Python console log the transaction and the corresponding LED will light up.

# Lab Act 7: Web-API Controlled Arduino System (IoT Integration)

This project represents an advanced integration of hardware and software, moving from local serial control to a **Web-based API interface**. By using **FastAPI**, this system acts as an IoT gateway that allows the Arduino to be controlled via HTTP requests from any device on the network.

## 1. System Architecture
The project is built on three main layers of technology:

### A. The Modular Header (`ledheader.h`)
This file handles the direct hardware manipulation and abstracts the pin logic.
* **LED Pins:** Red (7), Green (6), and Blue (5).
* **Functions:**
    * `initLEDPins()`: Configures the pins as outputs and ensures they start in the `LOW` state.
    * `toggleLED()`: Uses a bitwise NOT operator (`!digitalRead`) to flip the current state of a specific pin.
    * `setOnLED()` / `setOffLED()`: Provides batch commands to turn the entire array ON or OFF simultaneously.

### B. The Arduino "Server" Sketch
The Arduino waits for instructions from two distinct sources:
1. **Serial Commands (Inbound):** It parses incoming strings like "1", "2", "on", or "off". It uses `.trim()` and `.toLowerCase()` to sanitize the strings before processing them through a logic chain.
2. **Physical Buttons (Local):** Three pushbuttons (Pins 10, 11, 12) act as local overrides.
    * **Button 1:** Sends a confirmation message back to the Serial monitor.
    * **Buttons 2 & 3:** Directly toggle the Green and Blue LEDs respectively.
    * **Debounce:** A `delay(250)` is implemented to prevent mechanical "ghost" presses.



### C. The FastAPI Backend (Python)
This layer converts **Web URL requests** into **Serial data** for the Arduino.
* **Startup Event:** Automatically establishes a connection to the specified port (e.g., `COM5`) when the server initializes.
* **Endpoints:**
    * `/led/on`: Triggers the "on" command to light all LEDs.
    * `/led/off`: Triggers the "off" command to darken all LEDs.
    * `/led/{color}`: A dynamic route that accepts "red", "green", or "blue" and sends the corresponding numeric signal (1, 2, or 3).



## 2. Hardware Configuration
The circuit is a high-density setup featuring:
* **Inputs:** Three pushbuttons connected to Pins **10, 11, and 12** utilizing internal `INPUT_PULLUP` resistors.
* **Outputs:** Three LEDs (Red, Green, Blue) on Pins **7, 6, and 5**.
* **Connectivity:** A USB Serial connection interfaces the Arduino with the host PC running the FastAPI server.

## 3. Communication Logic Table

| Web Endpoint (URL) | Command Sent | Resulting Action |
| :--- | :---: | :--- |
| `GET /led/red` | "1" | Toggles Red LED |
| `GET /led/green` | "2" | Toggles Green LED |
| `GET /led/blue` | "3" | Toggles Blue LED |
| `GET /led/on` | "on" | All LEDs ON |
| `GET /led/off` | "off" | All LEDs OFF |

## 4. How to Initialize
1. **Hardware:** Connect the Arduino and confirm the COM port (e.g., `COM5`).
2. **Arduino:** Upload the sketch (ensure `ledheader.h` is in the same directory).
3. **Python Server:** Run the FastAPI server using uvicorn:  
   `uvicorn main:app --reload`
4. **Testing:** Open a browser and navigate to `http://127.0.0.1:8000/led/on` to trigger the system.

# Finals Lab Activity: Hardware-to-Cloud IoT Gateway

This project represents the culmination of the course, implementing a complete **Internet of Things (IoT) pipeline**. The system bridges a physical hardware event (a button press) to a remote web service using an **Arduino Uno** as the edge device and a **Python script** as the cloud gateway.

---

## 1. System Architecture

The data flow follows a specific path:  
$Physical\ Trigger \rightarrow Serial\ Encoding \rightarrow Logic\ Normalization \rightarrow HTTP\ Request$



### A. Arduino Layer: Edge Detection
The Arduino acts as the **"Event Producer,"** responsible for monitoring physical inputs and communicating state changes over Serial.

* **Pin Configuration:** A pushbutton is connected to **Pin 12** using `INPUT_PULLUP` mode, which holds the pin HIGH until the button is pressed to Ground (LOW).
* **Edge Detection Logic:** The code uses `lastButtonState` and `currentButtonState` to identify a **Falling Edge** (the exact moment the button transitions from HIGH to LOW).
* **Output:** When a valid press is detected, the Arduino sends the string `"Button 1 Pressed"` via Serial.
* **Debouncing:** A `delay(200)` is included to prevent mechanical contact "bounce" from triggering multiple unintended API calls.

### B. Python Layer: The IoT Gateway
The Python script serves as the **"Middleware,"** translating local serial data into internet-standard protocols.

* **Serial Integration:** The script utilizes the `pyserial` library to listen to **COM5** at a baud rate of **9600**.
* **Data Normalization:** Every incoming line is cleaned using `.decode("utf-8").strip().lower()` to ensure compatibility with the logic regardless of formatting or hidden characters.
* **Cloud Communication:** Upon detecting the normalized string `"button 1 pressed"`, the script uses the `requests` library to trigger an asynchronous **HTTP GET** call.
* **Dynamic Routing:** The script targets a specific LED group via a RESTful endpoint: `BASE_API/led/group/1/toggle`.

---

## 2. Communication Logic Table

| Phase | Component | Action / Data |
| :--- | :--- | :--- |
| **Physical** | Pushbutton | User completes the circuit to Ground. |
| **Logic** | Arduino | Detects state change and sends Serial string. |
| **Translation** | Python | Receives Serial string and validates the message. |
| **Network** | Python | Fires an HTTP GET request to the API Base URL. |
| **Execution** | Web API | Toggles the state of LED Group 1 and returns JSON. |

---

## 3. Operational Setup

* **Hardware:** Upload the `.ino` sketch to the Arduino and wire the button to **Pin 12** and **GND**.
* **Configuration:** In the Python script, ensure the `SERIAL_PORT` matches your device (e.g., `COM5`) and the `API_BASE_URL` is correct.
* **Deployment:** Run the Python script; it will log `"Listening to Arduino"` once the connection is stable.
* **Verification:** When the button is pressed, the Python console will display `"API response: SUCCESS"` upon a successful web transaction.
