#include <MIDI.h>

MIDI_CREATE_DEFAULT_INSTANCE();

// Configuration
const int numKeys = 34;
const int numStops = 10;
const int totalInputs = numKeys + numStops;

// Define your pins (Mega pins 2 through 45)
int inputPins[totalInputs]; 
bool lastState[totalInputs];

// MIDI Settings
const int noteOffset = 36; // Starts at C2. Adjust based on your manual's range.
const int stopCCStart = 20; // MIDI CC numbers for stops

void setup() {
  MIDI.begin(MIDI_CHANNEL_OMNI);
  
  for (int i = 0; i < totalInputs; i++) {
    inputPins[i] = i + 2; // Mapping to Digital Pins 2 - 45
    pinMode(inputPins[i], INPUT_PULLUP);
    lastState[i] = HIGH; // Pullup defaults to HIGH
  }
}

void loop() {
  for (int i = 0; i < totalInputs; i++) {
    bool currentState = digitalRead(inputPins[i]);

    if (currentState != lastState[i]) {
      if (i < numKeys) {
        // Handle Key Presses (Note On/Off)
        if (currentState == LOW) {
          MIDI.sendNoteOn(noteOffset + i, 127, 1);
        } else {
          MIDI.sendNoteOff(noteOffset + i, 0, 1);
        }
      } else {
        // Handle Stops (MIDI CC)
        int stopIndex = i - numKeys;
        if (currentState == LOW) {
          MIDI.sendControlChange(stopCCStart + stopIndex, 127, 1);
        } else {
          MIDI.sendControlChange(stopCCStart + stopIndex, 0, 1);
        }
      }
      lastState[i] = currentState;
      delay(5); // Simple debouncing for reed switches
    }
  }
}