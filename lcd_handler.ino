#include <LiquidCrystal_I2C.h>
#include <avr/pgmspace.h>
#include "config.h"
#include "ic_database.h"

// -------------------- LCD Object --------------------
extern LiquidCrystal_I2C lcd;

// -------------------- LCD Functions --------------------
void lcd_setup() {
    lcd.init();
    lcd.backlight();
    lcd.clear();
}

void lcd_printStartMenu() {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("A=TEST  D=DETECT"));
}

void lcd_printPrompt() {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("ENTER IC NUMBER:"));
}

void lcd_printInput() {
    lcd.setCursor(0, 1);
    for (int i = 0; i < LCD_COLS; i++) lcd.print(" ");
    lcd.setCursor(0, 1);
    extern char inputBuffer[];
    lcd.print(inputBuffer);
}

void lcd_printSearching() {
    lcd.noCursor();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("SEARCHING..."));
}

void lcd_printTesting(const IC_Definition* icDef_progmem) {
    lcd.noCursor();
    lcd.clear();

    char sramBuffer[LCD_COLS + 1];
    const char* descPtr_progmem = (const char*)pgm_read_ptr(&icDef_progmem->icDescription);
    strncpy_P(sramBuffer, descPtr_progmem, LCD_COLS);
    sramBuffer[LCD_COLS] = '\0';

    lcd.setCursor(0, 0);
    lcd.print(sramBuffer);
    lcd.setCursor(0, 1);
    lcd.print(F("TESTING..."));
}

void lcd_printNotFound(const char* icName) {
    lcd.noCursor();
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print(icName);
    lcd.setCursor(0,1);
    lcd.print(F("IC NOT FOUND"));
}

void lcd_printResultsSummary(const IC_Definition* icDef_progmem, uint8_t unitCount, bool* failures) {
    lcd.noCursor();
    lcd.clear();

    char sramBuffer[LCD_COLS + 1];
    const char* descPtr_progmem = (const char*)pgm_read_ptr(&icDef_progmem->icDescription);
    strncpy_P(sramBuffer, descPtr_progmem, LCD_COLS);
    sramBuffer[LCD_COLS] = '\0';

    lcd.setCursor(0, 0);
    lcd.print(sramBuffer);

    lcd.setCursor(0, 1);
    int failCount = 0;
    for (int i = 0; i < unitCount; i++) if (failures[i]) failCount++;

    if (failCount == 0) lcd.print(F("IC IS GOOD!"));
    else if (failCount == unitCount) lcd.print(F("IC IS BAD!"));
    else {
        lcd.print(F("FAULTS:"));
        int charsLeft = LCD_COLS - 7;
        for (int i = 0; i < unitCount; i++) {
            if (failures[i] && charsLeft > 0) {
                lcd.print(i + 1);
                charsLeft--;
            }
        }
    }
}

void lcd_printDetecting() {
    lcd.noCursor();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("DETECTING..."));
}

void lcd_printDetectProgress(uint16_t current, uint16_t total) {
    lcd.setCursor(0, 1);

    // Calculate progress as number of characters in the bar
    uint8_t barLength = LCD_COLS; // full width of the line
    uint8_t filled = (current * barLength) / total; // how many chars to fill

    for (uint8_t i = 0; i < barLength; i++) {
        if (i < filled) lcd.print('-'); // filled part
        else lcd.print(' ');           // empty part
    }
}


void lcd_printDetected(const IC_Definition* icDef_progmem) {
    lcd.noCursor();
    lcd.clear();

    // First line: DETECTED: <IC_NAME>
    lcd.setCursor(0, 0);
    lcd.print(F("DETECTED: "));
    
    char sramName[LCD_COLS + 1];
    const char* namePtr_progmem = (const char*)pgm_read_ptr(&icDef_progmem->icName);
    strncpy_P(sramName, namePtr_progmem, LCD_COLS - 10); // -10 because "DETECTED: " takes 10 chars
    sramName[LCD_COLS - 10] = '\0';
    lcd.print(sramName);

    // Second line: IC description
    lcd.setCursor(0, 1);
    char sramDesc[LCD_COLS + 1];
    const char* descPtr_progmem = (const char*)pgm_read_ptr(&icDef_progmem->icDescription);
    strncpy_P(sramDesc, descPtr_progmem, LCD_COLS);
    sramDesc[LCD_COLS] = '\0';
    lcd.print(sramDesc);
}


void lcd_printDetectFailed() {
    lcd.noCursor();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("IC NOT RECOGNIZED"));
    lcd.setCursor(0, 1);
    lcd.print(F("MAYBE DAMAGED"));
}
