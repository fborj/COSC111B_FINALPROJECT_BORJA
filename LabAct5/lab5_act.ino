#include "ledheader.h"

void setup() {
  // Initialize Serial Communication
  Serial.begin(9600);
  
  // Initialize LEDs using the function from our header file
  initLEDPins();
  
  Serial.println("System Ready.");
  Serial.println("Enter Command (R, G, B, A, O):");
}

void loop() {
  // Check if data is available in the serial buffer
  if (Serial.available() > 0) {
    
    // Read the incoming character
    char input = Serial.read();
    
    // Ignore newline or carriage return characters often sent by terminals
    if(input == '\n' || input == '\r') return;

    // Logic Handling
    // Using toupper() helps handle both 'r' and 'R' with a single case
    switch (toupper(input)) {
      
      case 'R': // Toggle Red
        toggleLED(RED_PIN);
        Serial.println("Red LED Toggled");
        break;

      case 'G': // Toggle Green
        toggleLED(GREEN_PIN);
        Serial.println("Green LED Toggled");
        break;

      case 'B': // Toggle Blue
        toggleLED(BLUE_PIN);
        Serial.println("Blue LED Toggled");
        break;

      case 'A': // All ON
        turnAllOn();
        Serial.println("All LEDs ON");
        break;

      case 'O': // All OFF
        turnAllOff();
        Serial.println("All LEDs OFF");
        break;

      default: // Error handling for any other input
        Serial.print("Error: Invalid Command '");
        Serial.print(input);
        Serial.println("'");
        break;
    }
  }
}