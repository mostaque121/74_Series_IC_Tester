#ifndef LCD_HANDLER_H
#define LCD_HANDLER_H

#include "ic_database.h"

// LCD functions used by main and detect engine
void lcd_setup();
void lcd_printStartMenu();
void lcd_printPrompt();
void lcd_printInput();
void lcd_printSearching();
void lcd_printTesting(const IC_Definition* icDef_progmem);
void lcd_printResultsSummary(const IC_Definition* icDef_progmem, uint8_t unitCount, bool* failures);

void lcd_printDetecting();
void lcd_printDetectProgress(uint16_t current, uint16_t total);
void lcd_printDetected(const IC_Definition* icDef_progmem);
void lcd_printDetectFailed();
void lcd_printNotFound(const char* icName);

#endif
