#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"
#include "ic_database.h"
#include "test_engine.h"
#include "detect_engine.h"


// -------------------- Globals --------------------
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS);
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

enum State { START_MENU, SELECTING, SEARCHING, TESTING, NOT_FOUND, DETECTING, SHOWING_RESULTS };
State currentState = START_MENU;
enum LastAction { NONE, LAST_TEST, LAST_DETECT };
LastAction lastAction = NONE;

char inputBuffer[MAX_INPUT_LEN + 1];
byte inputIndex = 0;
const IC_Definition* icToTest_progmem = nullptr;
bool g_unitFailures[MAX_UNITS_PER_IC];



// -------------------- Function Prototypes --------------------
void checkKeypad();
void findAndRunTest();
void startDetectMode();
void runRetest();
void clearInput();

// -------------------- Setup & Loop --------------------
void setup() {
    lcd_setup();
    lcd_printStartMenu();  
}

void loop() {
    checkKeypad();
}

// -------------------- Keypad Handler --------------------
void checkKeypad() {
    char key = keypad.getKey();
    if (!key) return;

    switch(currentState) {

        case START_MENU:
            if (key == 'A') { currentState = SELECTING; clearInput();  }
            else if (key == 'D') { startDetectMode(); }
            break;

        case SELECTING:
            if (key >= '0' && key <= '9') {
                if (inputIndex < MAX_INPUT_LEN) {
                    inputBuffer[inputIndex++] = key;
                    inputBuffer[inputIndex] = '\0';
                    lcd_printInput();
                }
            } else if (key == 'C') { clearInput(); }
            else if (key == 'B') { currentState = START_MENU; lcd_printStartMenu(); }
            else if (key == 'A') { if (inputIndex > 0) findAndRunTest(); }
            break;

        case SEARCHING:
        case TESTING:
        case DETECTING:
            break;

        case NOT_FOUND:
            if (key == 'B') {
                if (lastAction == LAST_TEST) { currentState = SELECTING; clearInput(); }
                else if (lastAction == LAST_DETECT) { currentState = START_MENU; lcd_printStartMenu(); }
            }
            break;

        case SHOWING_RESULTS:
            if (key == 'A') {
                if (lastAction == LAST_TEST) runRetest();
            } else if (key == 'B') {
                if (lastAction == LAST_TEST) { currentState = SELECTING; clearInput(); }
                else if (lastAction == LAST_DETECT) { currentState = START_MENU; lcd_printStartMenu(); }
            } else if (key == 'D') {
                 if (lastAction == LAST_DETECT) { startDetectMode(); }
            }

            break;
    }
}

// -------------------- Test & Detect Functions --------------------
void findAndRunTest() {
    currentState = SEARCHING;
    lcd_printSearching();

    int foundIndex = -1;
    char progmemNameBuffer[MAX_INPUT_LEN + 2];

    for (int i = 0; i < DATABASE_SIZE; i++) {
        strcpy_P(progmemNameBuffer, (char*)pgm_read_ptr(&icDatabase[i].icName));
        if (strcmp(inputBuffer, progmemNameBuffer) == 0) { foundIndex = i; break; }
    }

    if (foundIndex != -1) {
        currentState = TESTING;
        icToTest_progmem = &icDatabase[foundIndex];
        lcd_printTesting(icToTest_progmem);
        runTest(icToTest_progmem, g_unitFailures);

        uint8_t unitCount = pgm_read_byte(&icToTest_progmem->numUnits);
        lcd_printResultsSummary(icToTest_progmem, unitCount, g_unitFailures);

        lastAction = LAST_TEST;
        currentState = SHOWING_RESULTS;
    } else {
        currentState = NOT_FOUND;
        lastAction = LAST_TEST;
        lcd_printNotFound(inputBuffer);
    }
}

void startDetectMode() {
    currentState = DETECTING;
    lastAction = LAST_DETECT;

    bool unitFailures[MAX_UNITS_PER_IC];
    const IC_Definition* detectedIC = runDetect(unitFailures);

    if (detectedIC) {
        icToTest_progmem = detectedIC;
        memcpy(g_unitFailures, unitFailures, sizeof(bool) * MAX_UNITS_PER_IC);
        lcd_printDetected(icToTest_progmem);
    } else {
        lcd_printDetectFailed();
    }

    currentState = SHOWING_RESULTS;
}

void runRetest() {
    if (!icToTest_progmem) { clearInput(); currentState = SELECTING; return; }

    currentState = TESTING;
    lcd_printTesting(icToTest_progmem);
    runTest(icToTest_progmem, g_unitFailures);

    uint8_t unitCount = pgm_read_byte(&icToTest_progmem->numUnits);
    lcd_printResultsSummary(icToTest_progmem, unitCount, g_unitFailures);

    currentState = SHOWING_RESULTS;
}

void clearInput() {
    inputIndex = 0;
    inputBuffer[0] = '\0';
    
    if (currentState == SELECTING) {
        lcd_printPrompt();
        lcd_printInput();
    }
}
