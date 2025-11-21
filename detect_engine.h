#ifndef DETECT_ENGINE_H
#define DETECT_ENGINE_H

#include <avr/pgmspace.h>
#include <string.h>
#include "config.h"
#include "ic_database.h"
#include "test_engine.h"    // runTest()
#include "lcd_handler.h"

// -------------------- Detection Loop --------------------
/**
 * @brief Loops through all ICs in the database, runs the test, and returns the first matching IC.
 * 
 * @param outFailures Array to receive per-unit test results for the detected IC
 * @return const IC_Definition* Pointer to detected IC, or nullptr if none match
 */
inline const IC_Definition* runDetect(bool* outFailures) {
    bool localFailures[MAX_UNITS_PER_IC];
    const IC_Definition* detected = nullptr;

    // Show initial detecting message
    lcd_printDetecting();

    // Loop through each IC in the database
    for (uint16_t idx = 0; idx < DATABASE_SIZE; idx++) {

        // Update progress on LCD
        lcd_printDetectProgress(idx + 1, DATABASE_SIZE);

        const IC_Definition* icPtr = &icDatabase[idx];

        // Run the full functional test
        runTest(icPtr, localFailures);

        // Check if all units passed
        uint8_t numUnits = pgm_read_byte(&icPtr->numUnits);
        bool allGood = true;
        for (uint8_t u = 0; u < numUnits; u++) {
            if (localFailures[u]) {
                allGood = false;
                break;
            }
        }

        // If all units passed, we found the IC
        if (allGood) {
            detected = icPtr;
            // Copy results to output array
            memcpy(outFailures, localFailures, sizeof(bool) * MAX_UNITS_PER_IC);
            break; // Stop searching after first match
        }
    }

    return detected; // nullptr if no IC passed
}

#endif 
