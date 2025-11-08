/*
 * ========================================
 * IC_Tester_Main.ino (Main File)
 * ========================================
 */

// --- Library Includes ---
#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <avr/pgmspace.h>
#include <string.h>

// --- Project Includes ---
// config.h MUST be first to define hardware
#include "config.h"
#include "ic_database.h"
#include "test_engine.h"

// --- Global LCD & Keypad Objects ---
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS);
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// --- State Machine ---
enum State {
  SELECTING,
  SEARCHING,
  TESTING,
  NOT_FOUND,
  SHOWING_RESULTS
};
State currentState = SELECTING;

// --- Global Buffers & Pointers ---
char inputBuffer[MAX_INPUT_LEN + 1]; // +1 for null terminator
byte inputIndex = 0;
// This holds the pointer to the IC we are testing
const IC_Definition* icToTest_progmem = nullptr;
// This holds the test results
bool g_unitFailures[MAX_UNITS_PER_IC];


// --- Function Prototypes (to satisfy Arduino compiler) ---
void checkKeypad();
void findAndRunTest();
void runRetest();
void clearInput();

// --- LCD Handler Prototypes (from lcd_handler.ino) ---
void lcd_setup();
void lcd_printPrompt();
void lcd_printInput();
void lcd_printSearching();
void lcd_printNotFound(const char* icName);
void lcd_printTesting(const IC_Definition* icDef_progmem);
void lcd_printResultsSummary(const IC_Definition* icDef_progmem, uint8_t unitCount, bool* failures);

// ----------------------------------------------------
// SETUP - Runs once on boot
// ----------------------------------------------------
void setup() {
  lcd_setup();
  // Make sure the buffer is empty at the start
  clearInput();
}

// ----------------------------------------------------
// LOOP - Runs continuously
// ----------------------------------------------------
void loop() {
  // The keypad check drives the whole application
  checkKeypad();
}

// ----------------------------------------------------
// HELPER FUNCTIONS
// ----------------------------------------------------

/**
 * @brief Checks for a key press and acts based on the current state.
 */
void checkKeypad() {
  // Get a key from the keypad
  char key = keypad.getKey();

  // Only act if a key was actually pressed
  if (key) {
    switch (currentState) {
      
      case SELECTING:
        // Handle input while in selection mode
        
        if (key >= '0' && key <= '9') {
          // Add character to buffer (if not full)
          if (inputIndex < MAX_INPUT_LEN) {
            inputBuffer[inputIndex++] = key;
            inputBuffer[inputIndex] = '\0'; // Keep it null-terminated
            lcd_printInput(); // Update LCD
          }
        } 
        else if (key == 'C') { // Use 'C' to clear input
          clearInput();
        } 
        else if (key == 'A') { // 'A' to confirm and start test
          if (inputIndex > 0) { // Only search if something was typed
            findAndRunTest();
          }
        }
        break;

      case SEARCHING:
      case TESTING:
        // While searching or testing, ignore all key presses
        // This prevents distortion
        break;

      case NOT_FOUND:
        // Wait for user to press 'B' to go back
        if (key == 'B') {
          clearInput(); // Clears buffer and shows prompt
          currentState = SELECTING;
        }
        break;

      case SHOWING_RESULTS:
        // After results are shown, 'A' re-tests, 'B' goes back
        if (key == 'A') {
          runRetest();
        } 
        else if (key == 'B') {
          clearInput(); // Clears buffer and shows prompt
          currentState = SELECTING;
        }
        break;
    }
  }
}

/**
 * @brief Searches the PROGMEM database for the IC name in the inputBuffer.
 */
void findAndRunTest() {
  currentState = SEARCHING;
  lcd_printSearching();

  int foundIndex = -1;
  char progmemNameBuffer[MAX_INPUT_LEN + 2]; // SRAM buffer

  // Loop through the entire database
  for (int i = 0; i < DATABASE_SIZE; i++) {
    
    // Copy the name from PROGMEM into SRAM to compare it.
    strcpy_P(progmemNameBuffer, (char*)pgm_read_ptr(&icDatabase[i].icName));

    // Now we can do a standard string comparison
    if (strcmp(inputBuffer, progmemNameBuffer) == 0) {
      foundIndex = i; // We found it!
      break;          // Stop searching
    }
  }

  // --- Check if we found a match ---
  if (foundIndex != -1) {
    // --- IC FOUND ---
    currentState = TESTING; // Set state to block keypad

    // 1. Get a direct PROGMEM pointer to the IC
    icToTest_progmem = &icDatabase[foundIndex];

    // 2. Show "Testing..." message on LCD
    lcd_printTesting(icToTest_progmem);

    // 3. Run the test! (This is the silent hardware test)
    runTest(icToTest_progmem, g_unitFailures);

    // 4. Get unit count for results
    uint8_t unitCount = pgm_read_byte(&icToTest_progmem->numUnits);

    // 5. Display the final, granular results
    lcd_printResultsSummary(icToTest_progmem, unitCount, g_unitFailures);
    
    currentState = SHOWING_RESULTS; // Move to results state

  } else {
    // --- IC NOT FOUND ---
    currentState = NOT_FOUND;
    lcd_printNotFound(inputBuffer);
    // Stay in this state until user presses 'B'
  }
}

/**
 * @brief Re-runs the test on the last-found IC.
 */
void runRetest() {
  // Only re-test if we have a valid IC pointer
  if (icToTest_progmem == nullptr) {
    clearInput();
    currentState = SELECTING;
    return;
  }
  
  currentState = TESTING;

  // 1. Show "Testing..." message
  lcd_printTesting(icToTest_progmem);

  // 2. Re-run the test
  runTest(icToTest_progmem, g_unitFailures);

  // 3. Get unit count
  uint8_t unitCount = pgm_read_byte(&icToTest_progmem->numUnits);

  // 4. Display results
  lcd_printResultsSummary(icToTest_progmem, unitCount, g_unitFailures);

  currentState = SHOWING_RESULTS;
}


/**
 * @brief Clears the input buffer and resets the LCD to the prompt.
 */
void clearInput() {
  inputIndex = 0;
  inputBuffer[0] = '\0';
  lcd_printPrompt();
  lcd_printInput(); // Update LCD to show empty input
}