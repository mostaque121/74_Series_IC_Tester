/*
 * ========================================
 * config.h (Configuration File)
 * ========================================
 */

#ifndef CONFIG_H
#define CONFIG_H

// --- Includes for Constants ---
#include <Keypad.h>
#include <LiquidCrystal_I2C.h>

// --- LCD Setup ---
#define LCD_ADDRESS 0x27 // I2C address (0x27 or 0x3F)
#define LCD_COLS 16      // 16 columns
#define LCD_ROWS 2       // 2 rows

// --- Keypad Setup ---
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {45, 43, 41, 39}; 
byte colPins[COLS] = {53, 51, 49, 47};

// --- Test Rig Pin Mapping ---
// Maps IC pins (1-16) to Arduino pins
// Index 0 is unused (IC pins are 1-based)
const int chipPins14[15] = {0, 52, 50, 48, 46, 44, 42, 40, 34, 32, 30, 28, 26, 24, 22};
const int chipPins16[17] = {0, 52, 50, 48, 46, 44, 42, 40, 38, 36, 34, 32, 30, 28, 26, 24, 22};


// --- Other Global Settings ---
#define MAX_INPUT_LEN 6 // Max IC name length (e.g., "74194")
#define MAX_UNITS_PER_IC 10 // Max units/gates in a single IC (e.g., 6 for 7404, 10 is a safe number)

// --- Database Total IC ---
#ifndef DATABASE_SIZE
  #define DATABASE_SIZE 16 
#endif

#endif // CONFIG_H