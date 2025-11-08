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
 * @brief Clears the screen and shows the main "Enter IC" prompt.
 */
void lcd_printPrompt() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("Enter IC Number:"));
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
 * @brief Shows a "Searching..." message.
 */
void lcd_printSearching() {
  lcd.noCursor();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("Searching..."));
}

/**
 * @brief Shows the "IC Not Found" error message.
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
  lcd.print(F("IC Not Found"));
  
  // We'll also add the prompt to go back
  // This is a "scrolling" message
  delay(2000);
  lcd.setCursor(0, 1);
  lcd.print(F("Press B to retry"));
}

/**
 * @brief Shows the IC description and "Testing..."
 * @param icDef_progmem Pointer to the IC definition in PROGMEM.
 */
void lcd_printTesting(const IC_Definition* icDef_progmem) {
  lcd.noCursor();
  lcd.clear();
  
  // 1. Read IC description from PROGMEM
  // We must copy it to SRAM to print it
  char sramBuffer[LCD_COLS + 1]; // SRAM buffer
  
  // Read the pointer to the description string
  // THIS IS THE FIX: Use 'icDescription', which is the member name in the struct
  const char* descPtr_progmem = (const char*)pgm_read_ptr(&icDef_progmem->icDescription);
  
  // Copy the string from PROGMEM to SRAM
  strncpy_P(sramBuffer, descPtr_progmem, LCD_COLS);
  sramBuffer[LCD_COLS] = '\0'; // Ensure null termination
  
  // 2. Print to LCD
  lcd.setCursor(0, 0);
  lcd.print(sramBuffer); // Prints the (up to) 16 char description
  
  lcd.setCursor(0, 1);
  lcd.print(F("Testing..."));
}

/**
 * @brief Shows the final test summary (Good, Bad, or specific errors).
 * @param icDef_progmem Pointer to the IC definition in PROGMEM.
 * @param unitCount The total number of units for this IC.
 * @param failures The boolean array of test results.
 */
void lcd_printResultsSummary(const IC_Definition* icDef_progmem, uint8_t unitCount, bool* failures) {
  lcd.noCursor();
  lcd.clear();

  // --- 1. Print Description on Line 1 ---
  char sramBuffer[LCD_COLS + 1]; // SRAM buffer
  
  // THIS IS THE FIX: Use 'icDescription', which is the member name in the struct
  const char* ptr_progmem = (const char*)pgm_read_ptr(&icDef_progmem->icDescription);
  
  strncpy_P(sramBuffer, ptr_progmem, LCD_COLS);
  sramBuffer[LCD_COLS] = '\0'; // Ensure null termination
  
  lcd.setCursor(0, 0);
  lcd.print(sramBuffer);

  // --- 2. Calculate Failures ---
  int failCount = 0;
  for (int i = 0; i < unitCount; i++) {
    if (failures[i]) {
      failCount++;
    }
  }

  // --- 3. Print Result on Line 2 ---
  lcd.setCursor(0, 1);
  if (failCount == 0) {
    // --- All Good! ---
    lcd.print(F("IC is Good!"));
    
  } else if (failCount == unitCount) {
    // --- All Bad! ---
    lcd.print(F("IC is Bad!"));
    
  } else {
    // --- Some Bad: Show "Units Bad: 1,3" ---
    lcd.print(F("Units Bad: "));
    int charsLeft = LCD_COLS - 11; // "Units Bad: " is 11 chars
    
    for (int i = 0; i < unitCount; i++) {
      if (failures[i]) {
        // 'i+1' is the unit number (1-based)
        // Check if we have space to print it
        
        char numBuf[4]; // "99," (3 chars + null)
        itoa(i + 1, numBuf, 10);
        
        // Add a comma if it's not the last failure
        if (i < (unitCount - 1)) {
          strcat(numBuf, ",");
        }
        
        if ((int)strlen(numBuf) <= charsLeft) {
          lcd.print(numBuf);
          charsLeft -= strlen(numBuf);
        } else {
          // No more space, stop printing numbers
          break; 
        }
      }
    }
  }
}