/*
 * ========================================
 * test_engine.h (The Test Engine)
 * ========================================
 */

#ifndef TEST_ENGINE_H
#define TEST_ENGINE_H

#include "config.h"
#include "ic_database.h"

// --- Helper: Select proper chip pin map based on pin count ---
inline const int* getChipPins(uint8_t pinCount) {
  if (pinCount == 14) {
    return chipPins14;
  } else if (pinCount == 16) {
    return chipPins16;
  } else {
    // Unsupported pin count. Silently fail.
    // The main loop will handle the null pointer.
    return nullptr;
  }
}

// --- Configure all Arduino pins based on the IC's pin functions ---
inline void configurePins(const IC_Definition* icDef_progmem, const int* chipPins) {
  uint8_t pinCount = pgm_read_byte(&icDef_progmem->pinCount);
  const PinFunction* pinFunc_progmem =
      (const PinFunction*)pgm_read_ptr(&icDef_progmem->pinFunctions);

  for (int i = 1; i <= pinCount; i++) {
    PinFunction func = (PinFunction)pgm_read_byte_near(pinFunc_progmem + (i - 1));
    int arduinoPin = chipPins[i];
    switch (func) {
      case IC_INPUT:
        pinMode(arduinoPin, OUTPUT); // IC input → Arduino drives
        break;

      case IC_OUTPUT:
        pinMode(arduinoPin, INPUT_PULLUP);  // IC output → Arduino reads
        break;

      case IC_VCC:
        pinMode(arduinoPin, OUTPUT);
        digitalWrite(arduinoPin, HIGH);
        break;

      case IC_GND:
        pinMode(arduinoPin, OUTPUT);
        digitalWrite(arduinoPin, LOW);
        break;

      case IC_NC:
        pinMode(arduinoPin, INPUT);
        break;
    }
  }
}

// --- Cleanup pins after test ---
inline void cleanupPins(const IC_Definition* icDef_progmem, const int* chipPins) {
  uint8_t pinCount = pgm_read_byte(&icDef_progmem->pinCount);
  const PinFunction* pinFunc_progmem =
      (const PinFunction*)pgm_read_ptr(&icDef_progmem->pinFunctions);

  for (int i = 1; i <= pinCount; i++) {
    PinFunction func = (PinFunction)pgm_read_byte_near(pinFunc_progmem + (i - 1));
    int arduinoPin = chipPins[i];
    pinMode(arduinoPin, INPUT);
    digitalWrite(arduinoPin, LOW);
  }
  // All Serial.print statements removed.
}

// --- Main Test Engine ---
inline void runTest(const IC_Definition* icDef_progmem, bool unitFailures[]) {
  // 1. Read IC definition
  uint8_t pinCount = pgm_read_byte(&icDef_progmem->pinCount);
  uint8_t numUnits = pgm_read_byte(&icDef_progmem->numUnits);
  TestType testType = (TestType)pgm_read_byte(&icDef_progmem->testType);
  const PinFunction* pinFunc_progmem =
      (const PinFunction*)pgm_read_ptr(&icDef_progmem->pinFunctions);

  const int* chipPins = getChipPins(pinCount);
  if (!chipPins) return; // Silently exit if pin count is invalid

  // 2. Configure pins
  configurePins(icDef_progmem, chipPins);
  delay(10); // allow power to stabilize

  // 3. Reset unit failure flags
  for (int i = 0; i < numUnits; i++) unitFailures[i] = false;

  // 4. Run all units
  const UnitDefinition* units_progmem =
      (const UnitDefinition*)pgm_read_ptr(&icDef_progmem->units);

  for (int u = 0; u < numUnits; u++) {
    const UnitDefinition* unit_progmem = units_progmem + u;
    uint8_t numVectors = pgm_read_byte(&unit_progmem->numTestVectors);
    uint16_t outputMask = pgm_read_word(&unit_progmem->unitOutputMask);
    const TestVector* vectors_progmem =
        (const TestVector*)pgm_read_ptr(&unit_progmem->testVectors);

    for (int v = 0; v < numVectors; v++) {
      // Load vector from PROGMEM
      TestVector currentVector;
      memcpy_P(&currentVector, &vectors_progmem[v], sizeof(TestVector));

      uint16_t inputsToSet = currentVector.inputs;
      uint16_t outputsToExpect = currentVector.outputs;

      // --- Apply inputs ---
      for (int i = 1; i <= pinCount; i++) {
        PinFunction func = (PinFunction)pgm_read_byte_near(pinFunc_progmem + (i - 1));
        int arduinoPin = chipPins[i];
        if (func == IC_INPUT) {
          bool val = (inputsToSet >> (i - 1)) & 1;
          digitalWrite(arduinoPin, val);
        }
      }

      delayMicroseconds(500); // allow logic to settle

      // --- Read outputs ---
      uint16_t actualOutputs = 0;
      for (int i = 1; i <= pinCount; i++) {
        PinFunction func = (PinFunction)pgm_read_byte_near(pinFunc_progmem + (i - 1));
        int arduinoPin = chipPins[i];
        if (func == IC_OUTPUT) {
          bool val = digitalRead(arduinoPin);
          if (val) actualOutputs |= (1U << (i - 1));
        }
      }

      uint16_t expected_val = outputsToExpect & outputMask;
      uint16_t actual_val   = actualOutputs & outputMask;

      // --- Check for mismatch ---
      if (expected_val != actual_val) {
        unitFailures[u] = true;
        // Stop testing this unit after first failure
        break;
      }
    } // end for vecloop
    
    // If TEST_OVERALL, a single unit failure fails the "whole" test
    if (testType == TEST_OVERALL && unitFailures[u]) {
      // Mark all units as failed (for display purposes)
      for (int i = 0; i < numUnits; i++) unitFailures[i] = true;
      break; // Stop testing other units
    }

  } // end for unit loop

  // Cleanup
  cleanupPins(icDef_progmem, chipPins);
  
  // No Serial.print, just return.
}

#endif