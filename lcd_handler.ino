/*
 * ========================================
 * lcd_handler.ino (LCD Display Control)
 * ========================================
 */


/**
 * @brief Initializes the LCD screen.
 */
void lcd_setup() {
  lcd.init();
  lcd.backlight();
  lcd.clear();
}

/**
 * @brief Clears the screen and shows the main "ENTER IC" prompt.
 */
void lcd_printPrompt() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("ENTER IC NUMBER:"));
}

/**
 * @brief Prints the user's current input on the second line.
 */
void lcd_printInput() {
  // Clear only the second line
  lcd.setCursor(0, 1);
  for (int i = 0; i < LCD_COLS; i++) {
    lcd.print(" ");
  }
  
  // Print the input buffer (e.g., "7404")
  lcd.setCursor(0, 1);
  lcd.print(inputBuffer);
  
  // Show a blinking cursor
  lcd.cursor();
  lcd.setCursor(inputIndex, 1);
}

/**
 * @brief Shows a "SEARCHING..." message.
 */
void lcd_printSearching() {
  lcd.noCursor();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("SEARCHING..."));
}

/**
 * @brief Shows the "IC NOT FOUND" error message.
 * @param icName The IC name (from SRAM) that was not found.
 */
void lcd_printNotFound(const char* icName) {
  lcd.noCursor();
  lcd.clear();
  
  // Line 1: The name that failed
  lcd.setCursor(0, 0);
  lcd.print(icName);
  
  // Line 2: The error
  lcd.setCursor(0, 1);
  lcd.print(F("IC NOT FOUND"));
  
  // We'll also add the prompt to go back
  // This is a "scrolling" message
  delay(2000);
  lcd.setCursor(0, 1);
  lcd.print(F("PRESS B TO RETRY"));
}

/**
 * @brief Shows the IC description and "TESTING..."
 * @param icDef_progmem Pointer to the IC definition in PROGMEM.
 */
void lcd_printTesting(const IC_Definition* icDef_progmem) {
  lcd.noCursor();
  lcd.clear();
  
  // 1. Read IC description from PROGMEM
  // We must copy it to SRAM to print it
  char sramBuffer[LCD_COLS + 1]; // SRAM buffer
  
  // Read the pointer to the description string
  const char* descPtr_progmem = (const char*)pgm_read_ptr(&icDef_progmem->icDescription);
  
  // Copy the string from PROGMEM to SRAM
  strncpy_P(sramBuffer, descPtr_progmem, LCD_COLS);
  sramBuffer[LCD_COLS] = '\0'; // Ensure null termination
  
  // 2. Print to LCD
  lcd.setCursor(0, 0);
  lcd.print(sramBuffer); // Prints the (up to) 16 char description
  
  lcd.setCursor(0, 1);
  lcd.print(F("TESTING..."));
}

/**
 * @brief Shows the final test summary (GOOD, BAD, or specific errors).
 *        Handles single or multiple failures and prints "FAULTS:".
 * @param icDef_progmem Pointer to the IC definition in PROGMEM.
 * @param unitCount The total number of units for this IC.
 * @param failures The boolean array of test results.
 */
void lcd_printResultsSummary(const IC_Definition* icDef_progmem, uint8_t unitCount, bool* failures) {
    lcd.noCursor();
    lcd.clear(); // Clear LCD for new summary

    // --- 1. Print IC Description on Line 1 ---
    char sramBuffer[LCD_COLS + 1]; // SRAM buffer
    const char* ptr_progmem = (const char*)pgm_read_ptr(&icDef_progmem->icDescription);
    strncpy_P(sramBuffer, ptr_progmem, LCD_COLS);
    sramBuffer[LCD_COLS] = '\0'; // Ensure null termination

    lcd.setCursor(0, 0);
    lcd.print(sramBuffer); // Line 1: IC Description

    // --- 2. Count Failures ---
    int failCount = 0;
    for (int i = 0; i < unitCount; i++) {
        if (failures[i]) failCount++;
    }

    // --- 3. Print Result on Line 2 ---
    lcd.setCursor(0, 1);

    if (failCount == 0) {
        lcd.print(F("IC IS GOOD!")); // All passed
    } 
    else if (failCount == unitCount) {
        lcd.print(F("IC IS BAD!")); // All failed
    } 
    else {
        // Partial failure: Show "FAULTS: 1,3"
        lcd.print(F("FAULTS: "));
        int charsLeft = LCD_COLS - 8; // 8 chars reserved for "FAULTS: "
        int remainingFails = failCount;

        for (int i = 0; i < unitCount; i++) {
            if (failures[i]) {
                char numBuf[4]; // "99," max
                itoa(i + 1, numBuf, 10);
                remainingFails--; // this failure is being printed

                // Add comma only if more failures remain
                if (remainingFails > 0) strcat(numBuf, ",");

                if ((int)strlen(numBuf) <= charsLeft) {
                    lcd.print(numBuf);
                    charsLeft -= strlen(numBuf);
                } else {
                    break; // No more space
                }
            }
        }
    }
}
