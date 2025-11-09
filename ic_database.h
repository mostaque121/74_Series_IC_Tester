/*
 * ========================================
 * ic_database.h (The IC Database)
 * ========================================
 */

#ifndef IC_DATABASE_H
#define IC_DATABASE_H
#define NUM_ELEMENTS(x) (sizeof(x) / sizeof((x)[0]))

#include <avr/pgmspace.h>
#include <Arduino.h>

// --- 1. Data Structures ---
enum PinFunction { IC_INPUT, IC_OUTPUT, IC_VCC, IC_GND, IC_NC };
typedef struct {
  uint16_t inputs;
  uint16_t outputs;
} TestVector;
typedef struct {
  const char* unitName;       // e.g., "Gate 1"
  uint16_t unitOutputMask;    // e.g., (1U << 1) for Pin 2
  uint8_t numTestVectors;     // e.g., 2
  const TestVector* testVectors; // Pointer to PROGMEM array
} UnitDefinition;
enum TestType { TEST_PER_UNIT, TEST_OVERALL };
typedef struct {
  const char* icName;
  const char* icDescription;
  uint8_t pinCount;
  const PinFunction* pinFunctions;
  TestType testType;
  uint8_t numUnits;
  const UnitDefinition* units;
} IC_Definition;


// --- 2. IC Definitions ---

// ===== 7400 (Quad 2-Input NAND Gate) =====
const char icName_7400[] PROGMEM = "7400";
const char icDesc_7400[] PROGMEM = "QUAD 2-IN NAND";
const char unitName_7400_G1[] PROGMEM = "Gate 1";
const char unitName_7400_G2[] PROGMEM = "Gate 2";
const char unitName_7400_G3[] PROGMEM = "Gate 3";
const char unitName_7400_G4[] PROGMEM = "Gate 4";
const PinFunction PROGMEM pinFunc_7400[] = {
  IC_INPUT,   // 1: 1A
  IC_INPUT,   // 2: 1B
  IC_OUTPUT,  // 3: 1Y
  IC_INPUT,   // 4: 2A
  IC_INPUT,   // 5: 2B
  IC_OUTPUT,  // 6: 2Y
  IC_GND,     // 7: GND
  IC_OUTPUT,  // 8: 3Y
  IC_INPUT,   // 9: 3B
  IC_INPUT,   // 10: 3A
  IC_OUTPUT,  // 11: 4Y
  IC_INPUT,   // 12: 4B
  IC_INPUT,   // 13: 4A
  IC_VCC      // 14: VCC
};
const TestVector PROGMEM testVec_7400_G1[] = {
  { 0, (1U << 2) },                  // A=0,B=0 -> Y=1
  { (1U << 0), (1U << 2) },          // A=1,B=0 -> Y=1
  { (1U << 1), (1U << 2) },          // A=0,B=1 -> Y=1
  { (1U << 0) | (1U << 1), 0 }       // A=1,B=1 -> Y=0
};
const TestVector PROGMEM testVec_7400_G2[] = {
  { 0, (1U << 5) },                  // A=0,B=0 -> Y=1
  { (1U << 3), (1U << 5) },          // A=1,B=0 -> Y=1
  { (1U << 4), (1U << 5) },          // A=0,B=1 -> Y=1
  { (1U << 3) | (1U << 4), 0 }       // A=1,B=1 -> Y=0
};
const TestVector PROGMEM testVec_7400_G3[] = {
  { 0, (1U << 7) },                  // A=0,B=0 -> Y=1
  { (1U << 9), (1U << 7) },         // A=1,B=0 -> Y=1
  { (1U << 8), (1U << 7) },          // A=0,B=1 -> Y=1
  { (1U << 9) | (1U << 8), 0 }      // A=1,B=1 -> Y=0
};
const TestVector PROGMEM testVec_7400_G4[] = {
  { 0, (1U << 10) },                 // A=0,B=0 -> Y=1
  { (1U << 12), (1U << 10) },        // A=1,B=0 -> Y=1
  { (1U << 11), (1U << 10) },        // A=0,B=1 -> Y=1
  { (1U << 12) | (1U << 11), 0 }     // A=1,B=1 -> Y=0
};
const UnitDefinition PROGMEM units_7400[] = {
  { unitName_7400_G1, (1U << 2), 4, testVec_7400_G1 },
  { unitName_7400_G2, (1U << 5), 4, testVec_7400_G2 },
  { unitName_7400_G3, (1U << 7), 4, testVec_7400_G3 },
  { unitName_7400_G4, (1U << 10), 4, testVec_7400_G4 }
};



// ===== 7402 (Quad 2-Input NOR Gate) =====
const char icName_7402[] PROGMEM = "7402";
const char icDesc_7402[] PROGMEM = "QUAD 2-IN NOR";
const char unitName_7402_G1[] PROGMEM = "Gate 1";
const char unitName_7402_G2[] PROGMEM = "Gate 2";
const char unitName_7402_G3[] PROGMEM = "Gate 3";
const char unitName_7402_G4[] PROGMEM = "Gate 4";
const PinFunction PROGMEM pinFunc_7402[] = {
  IC_OUTPUT, // 1: 1Y
  IC_INPUT,  // 2: 1A
  IC_INPUT,  // 3: 1B
  IC_OUTPUT, // 4: 2Y
  IC_INPUT,  // 5: 2A
  IC_INPUT,  // 6: 2B
  IC_GND,    // 7: GND
  IC_INPUT,  // 8: 3A
  IC_INPUT,  // 9: 3B
  IC_OUTPUT, // 10: 3Y
  IC_INPUT,  // 11: 4A
  IC_INPUT,  // 12: 4B
  IC_OUTPUT, // 13: 4Y
  IC_VCC     // 14: VCC
};
const TestVector PROGMEM testVec_7402_G1[] = {
  { 0, (1U << 0) },             // A=0,B=0 -> Y=1
  { (1U << 1), 0 },             // A=1,B=0 -> Y=0
  { (1U << 2), 0 },             // A=0,B=1 -> Y=0
  { (1U << 1) | (1U << 2), 0 }  // A=1,B=1 -> Y=0
};
const TestVector PROGMEM testVec_7402_G2[] = {
  { 0, (1U << 3) },             // A=0,B=0 -> Y=1
  { (1U << 4), 0 },             // A=1,B=0 -> Y=0
  { (1U << 5), 0 },             // A=0,B=1 -> Y=0
  { (1U << 4) | (1U << 5), 0 }  // A=1,B=1 -> Y=0
};
const TestVector PROGMEM testVec_7402_G3[] = {
  { 0, (1U << 9) },             // A=0,B=0 -> Y=1
  { (1U << 7), 0 },             // A=1,B=0 -> Y=0
  { (1U << 8), 0 },             // A=0,B=1 -> Y=0
  { (1U << 7) | (1U << 8), 0 }  // A=1,B=1 -> Y=0
};
const TestVector PROGMEM testVec_7402_G4[] = {
  { 0, (1U << 12) },            // A=0,B=0 -> Y=1
  { (1U << 10), 0 },            // A=1,B=0 -> Y=0
  { (1U << 11), 0 },            // A=0,B=1 -> Y=0
  { (1U << 10) | (1U << 11), 0 } // A=1,B=1 -> Y=0
};
const UnitDefinition PROGMEM units_7402[] = {
  { unitName_7402_G1, (1U << 0), 4, testVec_7402_G1 },
  { unitName_7402_G2, (1U << 3), 4, testVec_7402_G2 },
  { unitName_7402_G3, (1U << 9), 4, testVec_7402_G3 },
  { unitName_7402_G4, (1U << 12), 4, testVec_7402_G4 }
};




// ===== 7404 (Hex Inverter) =====
const char icName_7404[] PROGMEM = "7404";
const char icDesc_7404[] PROGMEM = "HEX INVERTER";
const char unitName_7404_G1[] PROGMEM = "Gate 1";
const char unitName_7404_G2[] PROGMEM = "Gate 2";
const char unitName_7404_G3[] PROGMEM = "Gate 3";
const char unitName_7404_G4[] PROGMEM = "Gate 4";
const char unitName_7404_G5[] PROGMEM = "Gate 5";
const char unitName_7404_G6[] PROGMEM = "Gate 6";
const PinFunction PROGMEM pinFunc_7404[] = {
  IC_INPUT, IC_OUTPUT, IC_INPUT, IC_OUTPUT, IC_INPUT, IC_OUTPUT, IC_GND,
  IC_OUTPUT, IC_INPUT, IC_OUTPUT, IC_INPUT, IC_OUTPUT, IC_INPUT, IC_VCC
};
const uint16_t ALL_Y_7404 = (1U<<1)|(1U<<3)|(1U<<5)|(1U<<7)|(1U<<9)|(1U<<11);
const TestVector PROGMEM testVec_7404_G1[] = {
    { 0, ALL_Y_7404 },                  // input 0 → output HIGH
    { (1U<<0), ALL_Y_7404 & ~(1U<<1) }  // input 1 → output LOW
};
const TestVector PROGMEM testVec_7404_G2[] = {
    { 0, ALL_Y_7404 },
    { (1U<<2), ALL_Y_7404 & ~(1U<<3) }
};
const TestVector PROGMEM testVec_7404_G3[] = {
    { 0, ALL_Y_7404 },
    { (1U<<4), ALL_Y_7404 & ~(1U<<5) }
};
const TestVector PROGMEM testVec_7404_G4[] = {
    { 0, ALL_Y_7404 },
    { (1U<<8), ALL_Y_7404 & ~(1U<<7) }
};
const TestVector PROGMEM testVec_7404_G5[] = {
    { 0, ALL_Y_7404 },
    { (1U<<10), ALL_Y_7404 & ~(1U<<9) }
};
const TestVector PROGMEM testVec_7404_G6[] = {
    { 0, ALL_Y_7404 },
    { (1U<<12), ALL_Y_7404 & ~(1U<<11) }
};
const UnitDefinition PROGMEM units_7404[] = {
  { unitName_7404_G1, (1U << 1), 2, testVec_7404_G1 },
  { unitName_7404_G2, (1U << 3), 2, testVec_7404_G2 },
  { unitName_7404_G3, (1U << 5), 2, testVec_7404_G3 },
  { unitName_7404_G4, (1U << 7), 2, testVec_7404_G4 },
  { unitName_7404_G5, (1U << 9), 2, testVec_7404_G5 },
  { unitName_7404_G6, (1U << 11), 2, testVec_7404_G6 }
};



// ===== 7408 (Quad 2-Input AND Gate) =====
const char icName_7408[] PROGMEM = "7408";
const char icDesc_7408[] PROGMEM = "QUAD 2-IN AND";
const char unitName_7408_G1[] PROGMEM = "Gate 1";
const char unitName_7408_G2[] PROGMEM = "Gate 2";
const char unitName_7408_G3[] PROGMEM = "Gate 3";
const char unitName_7408_G4[] PROGMEM = "Gate 4";
const PinFunction PROGMEM pinFunc_7408[] = {
  IC_INPUT,   // 1: 1A
  IC_INPUT,   // 2: 1B
  IC_OUTPUT,  // 3: 1Y
  IC_INPUT,   // 4: 2A
  IC_INPUT,   // 5: 2B
  IC_OUTPUT,  // 6: 2Y
  IC_GND,     // 7: GND
  IC_OUTPUT,  // 8: 3Y
  IC_INPUT,   // 9: 3B
  IC_INPUT,   // 10: 3A
  IC_OUTPUT,  // 11: 4Y
  IC_INPUT,   // 12: 4B
  IC_INPUT,   // 13: 4A
  IC_VCC      // 14: VCC
};
const TestVector PROGMEM testVec_7408_G1[] = {
  { 0, 0 },                                 // A=0,B=0 -> Y=0
  { (1U << 0), 0 },                         // A=1,B=0 -> Y=0
  { (1U << 1), 0 },                         // A=0,B=1 -> Y=0
  { (1U << 0) | (1U << 1), (1U << 2) }      // A=1,B=1 -> Y=1
};
const TestVector PROGMEM testVec_7408_G2[] = {
  { 0, 0 },                                 // A=0,B=0 -> Y=0
  { (1U << 3), 0 },                         // A=1,B=0 -> Y=0
  { (1U << 4), 0 },                         // A=0,B=1 -> Y=0
  { (1U << 3) | (1U << 4), (1U << 5) }      // A=1,B=1 -> Y=1
};
const TestVector PROGMEM testVec_7408_G3[] = {
  { 0, 0 },                                 // A=0,B=0 -> Y=0
  { (1U << 9), 0 },                         // A=1,B=0 -> Y=0
  { (1U << 8), 0 },                         // A=0,B=1 -> Y=0
  { (1U << 9) | (1U << 8), (1U << 7) }      // A=1,B=1 -> Y=1
};
const TestVector PROGMEM testVec_7408_G4[] = {
  { 0, 0 },                                 // A=0,B=0 -> Y=0
  { (1U << 12), 0 },                        // A=1,B=0 -> Y=0
  { (1U << 11), 0 },                        // A=0,B=1 -> Y=0
  { (1U << 12) | (1U << 11), (1U << 10) }   // A=1,B=1 -> Y=1
};
const UnitDefinition PROGMEM units_7408[] = {
  { unitName_7408_G1, (1U << 2), 4, testVec_7408_G1 },
  { unitName_7408_G2, (1U << 5), 4, testVec_7408_G2 },
  { unitName_7408_G3, (1U << 7), 4, testVec_7408_G3 },
  { unitName_7408_G4, (1U << 10), 4, testVec_7408_G4 }
};



// ===== 7411 (Triple 3-Input AND Gate) =====
const char icName_7411[] PROGMEM = "7411";
const char icDesc_7411[] PROGMEM = "TRIPLE 3-IN AND";
const char unitName_7411_G1[] PROGMEM = "Gate 1";
const char unitName_7411_G2[] PROGMEM = "Gate 2";
const char unitName_7411_G3[] PROGMEM = "Gate 3";
const PinFunction PROGMEM pinFunc_7411[14] = {
  IC_INPUT,   //  1: 1A
  IC_INPUT,   //  2: 1B
  IC_INPUT,   //  3: 2A
  IC_INPUT,   //  4: 2B
  IC_INPUT,   //  5: 2C
  IC_OUTPUT,  //  6: 2Y
  IC_GND,     //  7: GND
  IC_OUTPUT,  //  8: 3Y
  IC_INPUT,   //  9: 3C
  IC_INPUT,   // 10: 3B
  IC_INPUT,   // 11: 3A
  IC_OUTPUT,  // 12: 1Y
  IC_INPUT,   // 13: 1C
  IC_VCC      // 14: VCC
};
const TestVector PROGMEM testVec_7411_G1[] = {
  { 0, 0 },                                          // 000 -> 0
  { (1U << 0), 0 },                                  // 100 -> 0
  { (1U << 1), 0 },                                  // 010 -> 0
  { (1U << 0) | (1U << 1), 0 },                      // 110 -> 0
  { (1U << 12), 0 },                                 // 001 -> 0
  { (1U << 0) | (1U << 12), 0 },                     // 101 -> 0
  { (1U << 1) | (1U << 12), 0 },                     // 011 -> 0
  { (1U << 0) | (1U << 1) | (1U << 12), (1U << 11) } // 111 -> 1
};
const TestVector PROGMEM testVec_7411_G2[] = {
  { 0, 0 },                                       // 000 -> 0
  { (1U << 2), 0 },                               // 100 -> 0
  { (1U << 3), 0 },                               // 010 -> 0
  { (1U << 2) | (1U << 3), 0 },                   // 110 -> 0
  { (1U << 4), 0 },                               // 001 -> 0
  { (1U << 2) | (1U << 4), 0 },                   // 101 -> 0
  { (1U << 3) | (1U << 4), 0 },                   // 011 -> 0
  { (1U << 2) | (1U << 3) | (1U << 4), (1U << 5) } // 111 -> 1
};
const TestVector PROGMEM testVec_7411_G3[] = {
  { 0, 0 },                                       // 000 -> 0
  { (1U << 10), 0 },                              // 100 -> 0
  { (1U << 9), 0 },                               // 010 -> 0
  { (1U << 10) | (1U << 9), 0 },                  // 110 -> 0
  { (1U << 8), 0 },                               // 001 -> 0
  { (1U << 10) | (1U << 8), 0 },                  // 101 -> 0
  { (1U << 9) | (1U << 8), 0 },                   // 011 -> 0
  { (1U << 10) | (1U << 9) | (1U << 8), (1U << 7) } // 111 -> 1
};
const UnitDefinition PROGMEM units_7411[] = {
  { unitName_7411_G1, (1U << 11), 8, testVec_7411_G1 },
  { unitName_7411_G2, (1U << 5), 8, testVec_7411_G2 },
  { unitName_7411_G3, (1U << 7), 8, testVec_7411_G3 }
};




// ===== 7432 (Quad 2-Input OR Gate) =====
const char icName_7432[] PROGMEM = "7432";
const char icDesc_7432[] PROGMEM = "QUAD 2-IN OR";
const char unitName_7432_G1[] PROGMEM = "Gate 1";
const char unitName_7432_G2[] PROGMEM = "Gate 2";
const char unitName_7432_G3[] PROGMEM = "Gate 3";
const char unitName_7432_G4[] PROGMEM = "Gate 4";
const PinFunction PROGMEM pinFunc_7432[] = {
  IC_INPUT, IC_INPUT, IC_OUTPUT, IC_INPUT, IC_INPUT, IC_OUTPUT, IC_GND,
  IC_OUTPUT, IC_INPUT, IC_INPUT, IC_OUTPUT, IC_INPUT, IC_INPUT, IC_VCC
};
const TestVector PROGMEM testVec_7432_G1[] = {
  { 0, 0 },
  { (1U << 0), (1U << 2) },           // A=1,B=0 → Y=1
  { (1U << 1), (1U << 2) },           // A=0,B=1 → Y=1
  { (1U << 0) | (1U << 1), (1U << 2) } // A=1,B=1 → Y=1
};
const TestVector PROGMEM testVec_7432_G2[] = {
  { 0, 0 },
  { (1U << 3), (1U << 5) },
  { (1U << 4), (1U << 5) },
  { (1U << 3) | (1U << 4), (1U << 5) }
};
const TestVector PROGMEM testVec_7432_G3[] = {
  { 0, 0 },
  { (1U << 8), (1U << 7) },
  { (1U << 9), (1U << 7) },
  { (1U << 8) | (1U << 9), (1U << 7) }
};
const TestVector PROGMEM testVec_7432_G4[] = {
  { 0, 0 },
  { (1U << 11), (1U << 10) },
  { (1U << 12), (1U << 10) },
  { (1U << 11) | (1U << 12), (1U << 10) }
};
const UnitDefinition PROGMEM units_7432[] = {
  { unitName_7432_G1, (1U << 2), 4, testVec_7432_G1 },
  { unitName_7432_G2, (1U << 5), 4, testVec_7432_G2 },
  { unitName_7432_G3, (1U << 7), 4, testVec_7432_G3 },
  { unitName_7432_G4, (1U << 10), 4, testVec_7432_G4 }
};



// ===== 7447 (BCD to 7-Segment Decoder) =====
const char icName_7447[] PROGMEM = "7447";
const char icDesc_7447[] PROGMEM = "BCD TO 7-SEG DEC";
const char unitName_7447_U1[] PROGMEM = "Decoder";

const PinFunction PROGMEM pinFunc_7447[16] = {
  IC_INPUT,  // 1: B (BCD Input B)
  IC_INPUT,  // 2: C (BCD Input C)
  IC_INPUT,  // 3: /LT (Lamp Test, Active LOW)
  IC_INPUT,  // 4: /BI/RBO (Blanking Input, Active LOW)
  IC_INPUT,  // 5: /RBI (Ripple Blanking Input, Active LOW)
  IC_INPUT,  // 6: D (BCD Input D)
  IC_INPUT,  // 7: A (BCD Input A)
  IC_GND,    // 8: GND
  IC_OUTPUT, // 9: e (Active LOW)
  IC_OUTPUT, // 10: d (Active LOW)
  IC_OUTPUT, // 11: c (Active LOW)
  IC_OUTPUT, // 12: b (Active LOW)
  IC_OUTPUT, // 13: a (Active LOW)
  IC_OUTPUT, // 14: g (Active LOW)
  IC_OUTPUT, // 15: f (Active LOW)
  IC_VCC     // 16: VCC
};
const uint16_t Y_MASK_7447 = (1U << 8) | (1U << 9) | (1U << 10) | (1U << 11) | (1U << 12) | (1U << 13) | (1U << 14);
const uint16_t VAL_0 = Y_MASK_7447 & ~((1U << 12) | (1U << 11) | (1U << 10) | (1U << 9) | (1U << 8) | (1U << 14));        // g=OFF
const uint16_t VAL_1 = Y_MASK_7447 & ~((1U << 11) | (1U << 10));                                                          // a,d,e,f,g=OFF
const uint16_t VAL_2 = Y_MASK_7447 & ~((1U << 12) | (1U << 11) | (1U << 9) | (1U << 8) | (1U << 13));                    // c,f=OFF
const uint16_t VAL_3 = Y_MASK_7447 & ~((1U << 12) | (1U << 11) | (1U << 10) | (1U << 9) | (1U << 13));                   // e,f=OFF
const uint16_t VAL_4 = Y_MASK_7447 & ~((1U << 11) | (1U << 10) | (1U << 14) | (1U << 13));                               // a,d,e=OFF
const uint16_t VAL_5 = Y_MASK_7447 & ~((1U << 12) | (1U << 10) | (1U << 9) | (1U << 14) | (1U << 13));                   // b,e=OFF
const uint16_t VAL_6 = Y_MASK_7447 & ~((1U << 10) | (1U << 9) | (1U << 8) | (1U << 14) | (1U << 13));                    // a,b=OFF
const uint16_t VAL_7 = Y_MASK_7447 & ~((1U << 12) | (1U << 11) | (1U << 10));                                            // d,e,f,g=OFF
const uint16_t VAL_8 = Y_MASK_7447 & ~((1U << 12) | (1U << 11) | (1U << 10) | (1U << 9) | (1U << 8) | (1U << 14) | (1U << 13)); // all ON
const uint16_t VAL_9 = Y_MASK_7447 & ~((1U << 12) | (1U << 11) | (1U << 10) | (1U << 14) | (1U << 13));                  // d,e=OFF
const TestVector PROGMEM testVec_7447_U1[] = {
  // Normal operation (nLT, nBI, nRBI all HIGH = inactive)
  { (1U << 2) | (1U << 3) | (1U << 4) | 0, VAL_0 },                                                // 0
  { (1U << 2) | (1U << 3) | (1U << 4) | (1U << 6), VAL_1 },                                        // 1
  { (1U << 2) | (1U << 3) | (1U << 4) | (1U << 0), VAL_2 },                                        // 2
  { (1U << 2) | (1U << 3) | (1U << 4) | (1U << 6) | (1U << 0), VAL_3 },                            // 3
  { (1U << 2) | (1U << 3) | (1U << 4) | (1U << 1), VAL_4 },                                        // 4
  { (1U << 2) | (1U << 3) | (1U << 4) | (1U << 6) | (1U << 1), VAL_5 },                            // 5
  { (1U << 2) | (1U << 3) | (1U << 4) | (1U << 0) | (1U << 1), VAL_6 },                            // 6
  { (1U << 2) | (1U << 3) | (1U << 4) | (1U << 6) | (1U << 0) | (1U << 1), VAL_7 },                // 7
  { (1U << 2) | (1U << 3) | (1U << 4) | (1U << 5), VAL_8 },                                        // 8
  { (1U << 2) | (1U << 3) | (1U << 4) | (1U << 6) | (1U << 5), VAL_9 }                             // 9
};
const UnitDefinition PROGMEM units_7447[] = {
  { unitName_7447_U1, Y_MASK_7447, NUM_ELEMENTS(testVec_7447_U1), testVec_7447_U1 }
};






// ===== 7474 (Dual D-FlipFlop) =====
const char icName_7474[] PROGMEM = "7474";
const char icDesc_7474[] PROGMEM = "DUAL D-FF";
const char unitName_7474_FF1[] PROGMEM = "FlipFlop 1";
const char unitName_7474_FF2[] PROGMEM = "FlipFlop 2";
const PinFunction PROGMEM pinFunc_7474[] = {
  IC_INPUT, IC_INPUT, IC_INPUT, IC_INPUT, IC_OUTPUT, IC_OUTPUT, IC_GND,
  IC_OUTPUT, IC_OUTPUT, IC_INPUT, IC_INPUT, IC_INPUT, IC_INPUT, IC_VCC
};
const TestVector PROGMEM testVec_7474_FF1[] = {
  { (1U << 3), (1U << 5) }, { (1U << 0), (1U << 4) },
  { (1U << 0) | (1U << 3), (1U << 4) }, { (1U << 0) | (1U << 2) | (1U << 3), (1U << 5) },
  { (1U << 0) | (1U << 1) | (1U << 3), (1U << 5) }, { (1U << 0) | (1U << 1) | (1U << 2) | (1U << 3), (1U << 4) }
};
const TestVector PROGMEM testVec_7474_FF2[] = {
  { (1U << 9), (1U << 7) }, { (1U << 12), (1U << 8) },
  { (1U << 9) | (1U << 12), (1U << 8) }, { (1U << 9) | (1U << 10) | (1U << 12), (1U << 7) },
  { (1U << 9) | (1U << 11) | (1U << 12), (1U << 7) }, { (1U << 9) | (1U << 10) | (1U << 11) | (1U << 12), (1U << 8) }
};
const UnitDefinition PROGMEM units_7474[] = {
  { unitName_7474_FF1, (1U << 4) | (1U << 5), 6, testVec_7474_FF1 },
  { unitName_7474_FF2, (1U << 7) | (1U << 8), 6, testVec_7474_FF2 }
};



// ===== 7476 (Dual J-K Flip-Flop w/ Preset & Clear) =====
const char icName_7476[] PROGMEM = "7476";
const char icDesc_7476[] PROGMEM = "Dual J-K Flip-Flop w/ Preset & Clear";
const char unitName_7476_FF1[] PROGMEM = "FlipFlop 1";
const char unitName_7476_FF2[] PROGMEM = "FlipFlop 2";
const PinFunction PROGMEM pinFunc_7476[16] = {
  IC_INPUT,  // 1: 1CLK (Clock)
  IC_INPUT,  // 2: 1/PRE (Preset, Active LOW)
  IC_INPUT,  // 3: 1/CLR (Clear, Active LOW)
  IC_INPUT,  // 4: 1J
  IC_VCC,    // 5: VCC
  IC_INPUT,  // 6: 2CLK (Clock)
  IC_INPUT,  // 7: 2/PRE (Preset, Active LOW)
  IC_INPUT,  // 8: 2/CLR (Clear, Active LOW)
  IC_INPUT,  // 9: 2J
  IC_OUTPUT, // 10: 2/Q
  IC_OUTPUT, // 11: 2Q
  IC_INPUT,  // 12: 2K
  IC_GND,    // 13: GND
  IC_OUTPUT, // 14: 1/Q
  IC_OUTPUT, // 15: 1Q
  IC_INPUT   // 16: 1K
};
const TestVector PROGMEM testVec_7476_FF1[] = {
  // --- Test 1: Asynchronous Set ---
  { (1U << 2), (1U << 14) }, // /PRE=L, /CLR=H -> Asynchronous Set (Q=H)

  // --- Test 2: Asynchronous Clear ---
  { (1U << 1), (1U << 13) }, // /PRE=H, /CLR=L -> Asynchronous Clear (Q=L)

  // --- Test 3: J=0, K=0 (HOLD) ---
  // (State: Q=L)
  { (1U << 0) | (1U << 1) | (1U << 2), (1U << 13) }, // Setup: J=0, K=0, CLK=H -> Hold (Q remains L)
  { (1U << 1) | (1U << 2), (1U << 13) }, // Trigger: J=0, K=0, CLK=H->L -> HOLD. (Q was L, stays L)

  // --- Test 4: J=1, K=0 (SET) ---
  // (State: Q=L)
  { (1U << 0) | (1U << 1) | (1U << 2) | (1U << 15), (1U << 13) }, // Setup: J=1, K=0, CLK=H -> Hold (Q remains L)
  { (1U << 1) | (1U << 2) | (1U << 15), (1U << 14) }, // Trigger: J=1, K=0, CLK=H->L -> SET (Q -> H).

  // --- Test 5: J=1, K=1 (TOGGLE) ---
  // (State: Q=H)
  { (1U << 0) | (1U << 1) | (1U << 2) | (1U << 3) | (1U << 15), (1U << 14) }, // Setup: J=1, K=1, CLK=H -> Hold (Q remains H)
  { (1U << 1) | (1U << 2) | (1U << 3) | (1U << 15), (1U << 13) }, // Trigger: J=1, K=1, CLK=H->L -> TOGGLE (Q -> L).

  // --- Test 6: J=1, K=1 (TOGGLE again) ---
  // (State: Q=L)
  { (1U << 0) | (1U << 1) | (1U << 2) | (1U << 3) | (1U << 15), (1U << 13) }, // Setup: J=1, K=1, CLK=H -> Hold (Q remains L)
  { (1U << 1) | (1U << 2) | (1U << 3) | (1U << 15), (1U << 14) } // Trigger: J=1, K=1, CLK=H->L -> TOGGLE (Q -> H).
};
const TestVector PROGMEM testVec_7476_FF2[] = {
  // Assumes:
  // CLK = (1U << 5) [Bit PRESENT = HIGH, Bit ABSENT = LOW]
  // ...other pins...

  // --- Test 1: Asynchronous Set ---
  { (1U << 7), (1U << 10) }, // /PRE=L, /CLR=H -> Asynchronous Set (Q=H)

  // --- Test 2: Asynchronous Clear ---
  { (1U << 6), (1U << 9) }, // /PRE=H, /CLR=L -> Asynchronous Clear (Q=L)

  // --- Test 3: J=0, K=0 (HOLD) ---
  // (State: Q=L)
  { (1U << 5) | (1U << 6) | (1U << 7), (1U << 9) }, // Setup: J=0, K=0, CLK=H -> Hold (Q remains L)
  { (1U << 6) | (1U << 7), (1U << 9) }, // Trigger: J=0, K=0, CLK=H->L -> HOLD. (Q was L, stays L)

  // --- Test 4: J=1, K=0 (SET) ---
  // (State: Q=L)
  { (1U << 5) | (1U << 6) | (1U << 7) | (1U << 11), (1U << 9) }, // Setup: J=1, K=0, CLK=H -> Hold (Q remains L)
  { (1U << 6) | (1U << 7) | (1U << 11), (1U << 10) }, // Trigger: J=1, K=0, CLK=H->L -> SET (Q -> H).

  // --- Test 5: J=1, K=1 (TOGGLE) ---
  // (State: Q=H)
  { (1U << 5) | (1U << 6) | (1U << 7) | (1U << 8) | (1U << 11), (1U << 10) }, // Setup: J=1, K=1, CLK=H -> Hold (Q remains H)
  { (1U << 6) | (1U << 7) | (1U << 8) | (1U << 11), (1U << 9) }, // Trigger: J=1, K=1, CLK=H->L -> TOGGLE (Q -> L).

  // --- Test 6: J=1, K=1 (TOGGLE again) ---
  // (State: Q=L)
  { (1U << 5) | (1U << 6) | (1U << 7) | (1U << 8) | (1U << 11), (1U << 9) }, // Setup: J=1, K=1, CLK=H -> Hold (Q remains L)
  { (1U << 6) | (1U << 7) | (1U << 8) | (1U << 11), (1U << 10) } // Trigger: J=1, K=1, CLK=H->L -> TOGGLE (Q -> H).
};
const UnitDefinition PROGMEM units_7476[] = {
  { unitName_7476_FF1, (1U << 13) | (1U << 14), 12, testVec_7476_FF1 },
  { unitName_7476_FF2, (1U << 9) | (1U << 10), 12, testVec_7476_FF2 }
};



// ===== 7485 (4-bit Magnitude Comparator) =====
const char icName_7485[] PROGMEM = "7485";
const char icDesc_7485[] PROGMEM = "4-BIT COMPARATOR";
const char unitName_7485[] PROGMEM = "Comparator";
const PinFunction PROGMEM pinFunc_7485[] = {
  IC_INPUT, // B3
  IC_INPUT, // IA<B
  IC_INPUT, // IA=B
  IC_INPUT, // IA>B
  IC_OUTPUT, // OA>B
  IC_OUTPUT, // OA=B
  IC_OUTPUT, // OA<B 
  IC_GND, // GND
  IC_INPUT, // B0 
  IC_INPUT, // A0
  IC_INPUT, // B1
  IC_INPUT, // A1
  IC_INPUT, // A2
  IC_INPUT, // B2
  IC_INPUT, // A3
  IC_VCC // VCC
};
const TestVector PROGMEM testVec_7485_Main[] = {

  // A=B cases
  { (1U<<2),                                  (1U<<5) },    // A=0000, B=0000
  { (1U<<2) | (1U<<9)  | (1U<<8),             (1U<<5) },    // A=0001, B=0001
  { (1U<<2) | (1U<<11) | (1U<<10),            (1U<<5) },    // A=0010, B=0010
  { (1U<<2) | (1U<<12) | (1U<<13),            (1U<<5) },    // A=0100, B=0100
  { (1U<<2) | (1U<<14) | (1U<<0),             (1U<<5) },    // A=1000, B=1000

  // ===== A > B cases (OA>B HIGH) =====
  { (1U<<2) | (1U<<9),                        (1U<<4) },    // A=0001, B=0000
  { (1U<<2) | (1U<<11) | (1U<<8),             (1U<<4) },    // A=0010, B=0001
  { (1U<<2) | (1U<<12) | (1U<<8) | (1U<<10),  (1U<<4) },    // A=0100, B=0011
  { (1U<<2) | (1U<<14) | (1U<<13)| (1U<<8),   (1U<<4) },    // A=1000, B=0101

  // ===== A < B cases (OA<B HIGH) =====
  { (1U<<2) | (1U<<8),                        (1U<<6) },    // A=0000, B=0001
  { (1U<<2) | (1U<<9) | (1U<<10),             (1U<<6) },    // A=0001, B=0010
  { (1U<<2) | (1U<<9) | (1U<<11)| (1U<<13),   (1U<<6) },    // A=0011, B=0100 
  { (1U<<2) | (1U<<14)| (1U<<8) | (1U<<0),    (1U<<6) }     // A=1000, B=1001
};
const UnitDefinition PROGMEM units_7485[] = {
  { unitName_7485, (1U<<3)|(1U<<4)|(1U<<5), NUM_ELEMENTS(testVec_7485_Main), testVec_7485_Main }
};



// ===== 7486 (Quad 2-Input XOR Gate) =====
const char icName_7486[] PROGMEM = "7486";
const char icDesc_7486[] PROGMEM = "QUAD 2-IN XOR";
const char unitName_7486_G1[] PROGMEM = "Gate 1";
const char unitName_7486_G2[] PROGMEM = "Gate 2";
const char unitName_7486_G3[] PROGMEM = "Gate 3";
const char unitName_7486_G4[] PROGMEM = "Gate 4";
const PinFunction PROGMEM pinFunc_7486[] = {
  IC_INPUT,   // 1: 1A
  IC_INPUT,   // 2: 1B
  IC_OUTPUT,  // 3: 1Y
  IC_INPUT,   // 4: 2A
  IC_INPUT,   // 5: 2B
  IC_OUTPUT,  // 6: 2Y
  IC_GND,     // 7: GND
  IC_OUTPUT,  // 8: 3Y
  IC_INPUT,   // 9: 3A
  IC_INPUT,   // 10: 3B
  IC_OUTPUT,  // 11: 4Y
  IC_INPUT,   // 12: 4A
  IC_INPUT,   // 13: 4B
  IC_VCC      // 14: VCC
};
const TestVector PROGMEM testVec_7486_G1[] = {
  { 0, 0 },                                 // A=0,B=0 -> Y=0
  { (1U << 0), (1U << 2) },                 // A=1,B=0 -> Y=1
  { (1U << 1), (1U << 2) },                 // A=0,B=1 -> Y=1
  { (1U << 0) | (1U << 1), 0 }              // A=1,B=1 -> Y=0
};
const TestVector PROGMEM testVec_7486_G2[] = {
  { 0, 0 },                                 // A=0,B=0 -> Y=0
  { (1U << 3), (1U << 5) },                 // A=1,B=0 -> Y=1
  { (1U << 4), (1U << 5) },                 // A=0,B=1 -> Y=1
  { (1U << 3) | (1U << 4), 0 }              // A=1,B=1 -> Y=0
};
const TestVector PROGMEM testVec_7486_G3[] = {
  { 0, 0 },                                 // A=0,B=0 -> Y=0
  { (1U << 8), (1U << 7) },                 // A=1,B=0 -> Y=1
  { (1U << 9), (1U << 7) },                 // A=0,B=1 -> Y=1
  { (1U << 8) | (1U << 9), 0 }              // A=1,B=1 -> Y=0
};
const TestVector PROGMEM testVec_7486_G4[] = {
  { 0, 0 },                                 // A=0,B=0 -> Y=0
  { (1U << 11), (1U << 10) },               // A=1,B=0 -> Y=1
  { (1U << 12), (1U << 10) },               // A=0,B=1 -> Y=1
  { (1U << 11) | (1U << 12), 0 }            // A=1,B=1 -> Y=0
};
const UnitDefinition PROGMEM units_7486[] = {
  { unitName_7486_G1, (1U << 2), 4, testVec_7486_G1 },
  { unitName_7486_G2, (1U << 5), 4, testVec_7486_G2 },
  { unitName_7486_G3, (1U << 7), 4, testVec_7486_G3 },
  { unitName_7486_G4, (1U << 10), 4, testVec_7486_G4 }
};



// ===== 74138 (3-to-8 Line Decoder) =====
const char icName_74138[] PROGMEM = "74138";
const char icDesc_74138[] PROGMEM = "3 TO 8 DECODER";
const char unitName_74138_U1[] PROGMEM = "Decoder";
const PinFunction PROGMEM pinFunc_74138[16] = {
  IC_INPUT,  // A
  IC_INPUT,  // B
  IC_INPUT,  // C
  IC_INPUT,  // G2A
  IC_INPUT,  // G2B
  IC_INPUT,  // G1
  IC_OUTPUT, // Y7
  IC_GND,    // GND
  IC_OUTPUT, // Y6
  IC_OUTPUT, // Y5
  IC_OUTPUT, // Y4
  IC_OUTPUT, // Y3
  IC_OUTPUT, // Y2
  IC_OUTPUT, // Y1
  IC_OUTPUT, // Y0
  IC_VCC     // VCC
};
const uint16_t Y_MASK = (1U<<6) | (1U<<8) | (1U<<9) | (1U<<10) | (1U<<11) | (1U<<12) | (1U<<13) | (1U<<14);
const TestVector PROGMEM testVec_74138_U1[] = {
  { (1U<<5), Y_MASK & ~(1U<<14) }, // ABC=000 → Y0 LOW
  { (1U<<5) | (1U<<0), Y_MASK & ~(1U<<13) }, // ABC=001 → Y1 LOW
  { (1U<<5) | (1U<<1), Y_MASK & ~(1U<<12) }, // ABC=010 → Y2 LOW
  { (1U<<5) | (1U<<0) | (1U<<1), Y_MASK & ~(1U<<11) }, // ABC=011 → Y3 LOW
  { (1U<<5) | (1U<<2), Y_MASK & ~(1U<<10) }, // ABC=100 → Y4 LOW
  { (1U<<5) | (1U<<0) | (1U<<2), Y_MASK & ~(1U<<9)  }, // ABC=101 → Y5 LOW
  { (1U<<5) | (1U<<1) | (1U<<2), Y_MASK & ~(1U<<8)  }, // ABC=110 → Y6 LOW
  { (1U<<5) | (1U<<0) | (1U<<1) | (1U<<2), Y_MASK & ~(1U<<6) }, // ABC=111 → Y7 LOW
  { 0,                     Y_MASK },
  { (1U<<4),               Y_MASK },
  { (1U<<4) |(1U<<5),      Y_MASK },
  { (1U<<4) | (1U<<5),     Y_MASK }
};
const UnitDefinition PROGMEM units_74138[] = {
  { unitName_74138_U1, Y_MASK, NUM_ELEMENTS(testVec_74138_U1), testVec_74138_U1 }
};



// ===== 74139 (Dual 2-to-4 Line Decoder) =====
const char icName_74139[] PROGMEM = "74139";
const char icDesc_74139[] PROGMEM = "DUAL 2 TO 4 DEC";
const char unitName_74139_DecA[] PROGMEM = "Decoder A";
const char unitName_74139_DecB[] PROGMEM = "Decoder B";
const PinFunction PROGMEM pinFunc_74139[16] = {
  IC_INPUT,  // 1: /1EN (Enable 1)
  IC_INPUT,  // 2: 1S0 (Select 0)
  IC_INPUT,  // 3: 1S1 (Select 1)
  IC_OUTPUT, // 4: /1Y0
  IC_OUTPUT, // 5: /1Y1
  IC_OUTPUT, // 6: /1Y2
  IC_OUTPUT, // 7: /1Y3
  IC_GND,    // 8: GND
  IC_OUTPUT, // 9: /2Y3
  IC_OUTPUT, // 10: /2Y2
  IC_OUTPUT, // 11: /2Y1
  IC_OUTPUT, // 12: /2Y0
  IC_INPUT,  // 13: 2S1 (Select 1)
  IC_INPUT,  // 14: 2S0 (Select 0)
  IC_INPUT,  // 15: /2EN (Enable 2)
  IC_VCC     // 16: VCC
};
const uint16_t Y_MASK_74139_A = (1U<<3) | (1U<<4) | (1U<<5) | (1U<<6);
const TestVector PROGMEM testVec_74139_DecA[] = {
  // Test 1: Disabled (/1EN = HIGH). All outputs HIGH.
  { (1U<<0), Y_MASK_74139_A },
  // Test 2: Enabled. S1=0, S0=0 -> /1Y0 LOW
  { 0, Y_MASK_74139_A & ~(1U<<3) },
  // Test 3: Enabled. S1=0, S0=1 -> /1Y1 LOW
  { (1U<<1), Y_MASK_74139_A & ~(1U<<4) },
  // Test 4: Enabled. S1=1, S0=0 -> /1Y2 LOW
  { (1U<<2), Y_MASK_74139_A & ~(1U<<5) },
  // Test 5: Enabled. S1=1, S0=1 -> /1Y3 LOW
  { (1U<<1) | (1U<<2), Y_MASK_74139_A & ~(1U<<6) }
};
const uint16_t Y_MASK_74139_B = (1U<<8) | (1U<<9) | (1U<<10) | (1U<<11);
const TestVector PROGMEM testVec_74139_DecB[] = {
  // Test 1: Disabled (/2EN = HIGH). All outputs HIGH.
  { (1U<<14), Y_MASK_74139_B },
  // Test 2: Enabled. S1=0, S0=0 -> /2Y0 LOW
  { 0, Y_MASK_74139_B & ~(1U<<11) },
  // Test 3: Enabled. S1=0, S0=1 -> /2Y1 LOW
  { (1U<<13), Y_MASK_74139_B & ~(1U<<10) },
  // Test 4: Enabled. S1=1, S0=0 -> /2Y2 LOW
  { (1U<<12), Y_MASK_74139_B & ~(1U<<9) },
  // Test 5: Enabled. S1=1, S0=1 -> /2Y3 LOW
  { (1U<<12) | (1U<<13), Y_MASK_74139_B & ~(1U<<8) }
};
const UnitDefinition PROGMEM units_74139[] = {
  { unitName_74139_DecA, Y_MASK_74139_A, 5, testVec_74139_DecA },
  { unitName_74139_DecB, Y_MASK_74139_B, 5, testVec_74139_DecB }
};





// ===== 74153 (Dual 4-to-1 Line Multiplexer) =====
const char icName_74153[] PROGMEM = "74153";
const char icDesc_74153[] PROGMEM = "DUAL 4 TO 1 MUX";
const char unitName_74153_MuxA[] PROGMEM = "Mux A";
const char unitName_74153_MuxB[] PROGMEM = "Mux B";
const PinFunction PROGMEM pinFunc_74153[16] = {
  IC_INPUT,  // 1: /Ea (Enable A, Active LOW)
  IC_INPUT,  // 2: S1 (Select 1)
  IC_INPUT,  // 3: I3a (Input 3A)
  IC_INPUT,  // 4: I2a (Input 2A)
  IC_INPUT,  // 5: I1a (Input 1A)
  IC_INPUT,  // 6: I0a (Input 0A)
  IC_OUTPUT, // 7: Za (Output A)
  IC_GND,    // 8: GND
  IC_OUTPUT, // 9: Zb (Output B)
  IC_INPUT,  // 10: I0b (Input 0B)
  IC_INPUT,  // 11: I1b (Input 1B)
  IC_INPUT,  // 12: I2b (Input 2B)
  IC_INPUT,  // 13: I3b (Input 3B)
  IC_INPUT,  // 14: S0 (Select 0)
  IC_INPUT,  // 15: /Eb (Enable B, Active LOW)
  IC_VCC     // 16: VCC
};
const TestVector PROGMEM testVec_74153_MuxA[] = {
  // Test Enable: /Ea = HIGH -> Output = LOW
  { (1U << 0), 0 },
  // S1=0, S0=0 -> Select I0a(5)
  { (1U << 5), (1U << 6) },                     // I0a=H -> Za=H
  { 0, 0 },                                     // I0a=L -> Za=L
  // S1=0, S0=1 -> Select I1a(4)
  { (1U << 13) | (1U << 4), (1U << 6) },        // I1a=H -> Za=H
  { (1U << 13), 0 },                            // I1a=L -> Za=L
  // S1=1, S0=0 -> Select I2a(3)
  { (1U << 1) | (1U << 3), (1U << 6) },         // I2a=H -> Za=H
  { (1U << 1), 0 },                             // I2a=L -> Za=L
  // S1=1, S0=1 -> Select I3a(2)
  { (1U << 1) | (1U << 13) | (1U << 2), (1U << 6) }, // I3a=H -> Za=H
  { (1U << 1) | (1U << 13), 0 }                 // I3a=L -> Za=L
};
const TestVector PROGMEM testVec_74153_MuxB[] = {
  // Test Enable: /Eb = HIGH -> Output = LOW
  { (1U << 14), 0 },
  // S1=0, S0=0 -> Select I0b(9)
  { (1U << 9), (1U << 8) },                     // I0b=H -> Zb=H
  { 0, 0 },                                     // I0b=L -> Zb=L
  // S1=0, S0=1 -> Select I1b(10)
  { (1U << 13) | (1U << 10), (1U << 8) },       // I1b=H -> Zb=H
  { (1U << 13), 0 },                            // I1b=L -> Zb=L
  // S1=1, S0=0 -> Select I2b(11)
  { (1U << 1) | (1U << 11), (1U << 8) },        // I2b=H -> Zb=H
  { (1U << 1), 0 },                             // I2b=L -> Zb=L
  // S1=1, S0=1 -> Select I3b(12)
  { (1U << 1) | (1U << 13) | (1U << 12), (1U << 8) }, // I3b=H -> Zb=H
  { (1U << 1) | (1U << 13), 0 }                 // I3b=L -> Zb=L
};
const UnitDefinition PROGMEM units_74153[] = {
  { unitName_74153_MuxA, (1U << 6), 9, testVec_74153_MuxA },
  { unitName_74153_MuxB, (1U << 8), 9, testVec_74153_MuxB }
};




// ===== 74194 (4-bit universal shift register) =====
const char icName_74194[] PROGMEM = "74194";
const char icDesc_74194[] PROGMEM = "4-BIT SHIFT REG";
const char unitName_74194_U1[] PROGMEM = "Register";
const PinFunction PROGMEM pinFunc_74194[16] = {
  IC_INPUT,  // 1: /CLR (Clear, Active LOW)
  IC_INPUT,  // 2: SR (Serial In Right)
  IC_INPUT,  // 3: A (Parallel In)
  IC_INPUT,  // 4: B (Parallel In)
  IC_INPUT,  // 5: C (Parallel In)
  IC_INPUT,  // 6: D (Parallel In)
  IC_INPUT,  // 7: SL (Serial In Left)
  IC_GND,    // 8: GND
  IC_INPUT,  // 9: S0 (Mode Select 0)
  IC_INPUT,  // 10: S1 (Mode Select 1)
  IC_INPUT,  // 11: CLK (Clock)
  IC_OUTPUT, // 12: QD
  IC_OUTPUT, // 13: QC
  IC_OUTPUT, // 14: QB
  IC_OUTPUT, // 15: QA
  IC_VCC     // 16: VCC
};
const uint16_t Y_MASK_74194 = (1U<<11) | (1U<<12) | (1U<<13) | (1U<<14);
const TestVector PROGMEM testVec_74194_U1[] = {
  // Pin map: /CLR(0), SR(1), A(2), B(3), C(4), D(5), SL(6)
  //          S0(8), S1(9), CLK(10)
  // Output map: QD(11), QC(12), QB(13), QA(14)
  // Mode (S1,S0): 00=Hold, 01=ShiftRight, 10=ShiftLeft, 11=Load

  // Test 1: Asynchronous Clear (/CLR = LOW). State -> 0000
  // Inputs: /CLR(0)=L. Expected: 0000 (QD,QC,QB,QA = 0000)
  { 0, 0 },
  // STATE IS NOW: 0000

  // Test 2: Parallel Load 1010 (D=1, C=0, B=1, A=0). S1(9)=H, S0(8)=H
  // Setup (CLK=L): Set inputs /CLR=H, B=H, D=H, S0=H, S1=H
  { (1U<<0) | (1U<<3) | (1U<<5) | (1U<<8) | (1U<<9), 0 },
  // Clock (CLK=H): Latch A,B,C,D -> QA,QB,QC,QD
  // Expected: 1010 (D->QD, C->QC, B->QB, A->QA)
  { (1U<<0) | (1U<<3) | (1U<<5) | (1U<<8) | (1U<<9) | (1U<<10), (1U<<11) | (1U<<13) },
  // STATE IS NOW: 1010 (QD=1, QC=0, QB=1, QA=0)

  // Test 3: Shift Right (from 1010). S1(9)=L, S0(8)=H. SR(1)=H
  // SR(H) -> QA, QA(0) -> QB, QB(1) -> QC, QC(0) -> QD
  // Setup (CLK=L): Set inputs /CLR=H, SR=H, S0=H
  { (1U<<0) | (1U<<1) | (1U<<8), (1U<<11) | (1U<<13) }, // Expect 1010 (old state)
  // Clock (CLK=H): Shift.
  // Expected: 0101 (QD=0, QC=1, QB=0, QA=1)
  { (1U<<0) | (1U<<1) | (1U<<8) | (1U<<10), (1U<<12) | (1U<<14) },
  // STATE IS NOW: 0101 (QD=0, QC=1, QB=0, QA=1)

  // Test 4: Shift Left (from 0101). S1(9)=H, S0(8)=L. SL(6)=H
  // SL(H) -> QD, QD(0) -> QC, QC(1) -> QB, QB(0) -> QA
  // Setup (CLK=L): Set inputs /CLR=H, SL=H, S1=H
  { (1U<<0) | (1U<<6) | (1U<<9), (1U<<12) | (1U<<14) }, // Expect 0101 (old state)
  // Clock (CLK=H): Shift.
  // Expected: 1010 (QD=1, QC=0, QB=1, QA=0)
  { (1U<<0) | (1U<<6) | (1U<<9) | (1U<<10), (1U<<11) | (1U<<13) },
  // STATE IS NOW: 1010

  // Test 5: Hold (from 1010). S1(9)=L, S0(8)=L
  // Setup (CLK=L): Set inputs /CLR=H
  { (1U<<0), (1U<<11) | (1U<<13) }, // Expect 1010 (old state)
  // Clock (CLK=H): Hold.
  // Expected: 1010 (no change)
  { (1U<<0) | (1U<<10), (1U<<11) | (1U<<13) },
  // STATE IS NOW: 1010

  // Test 6: Asynchronous Clear again.
  // Inputs: /CLR(0)=L. Expected: 0000
  { 0, 0 }
};
const UnitDefinition PROGMEM units_74194[] = {
  { unitName_74194_U1, Y_MASK_74194, NUM_ELEMENTS(testVec_74194_U1), testVec_74194_U1 }
};



// ===== 74283 (4-bit Binary Full Adder) =====
const char icName_74283[] PROGMEM = "74283";
const char icDesc_74283[] PROGMEM = "4-BIT FULL ADDER";
const char unitName_74283_U1[] PROGMEM = "Adder";
const PinFunction PROGMEM pinFunc_74283[16] = {
  IC_OUTPUT, // 1: S2 (Sum 2)
  IC_INPUT,  // 2: B2
  IC_INPUT,  // 3: A2
  IC_OUTPUT, // 4: S1 (Sum 1)
  IC_INPUT,  // 5: A1
  IC_INPUT,  // 6: B1
  IC_INPUT,  // 7: C0 (Carry In)
  IC_GND,    // 8: GND
  IC_OUTPUT, // 9: C4 (Carry Out)
  IC_OUTPUT, // 10: S4 (Sum 4)
  IC_INPUT,  // 11: B4
  IC_INPUT,  // 12: A4
  IC_OUTPUT, // 13: S3 (Sum 3)
  IC_INPUT,  // 14: A3
  IC_INPUT,  // 15: B3
  IC_VCC     // 16: VCC
};
const uint16_t Y_MASK_74283 = (1U << 0) | (1U << 3) | (1U << 8) | (1U << 9) | (1U << 12);
const TestVector PROGMEM testVec_74283_U1[] = {
  // Test 1: 0 + 0, C0=0. Result = 0
  { 0, 0 },

  // Test 2: 0 + 0, C0=1. Result = 1 (S1)
  { (1U << 6), (1U << 3) },

  // Test 3: 1 (A1) + 1 (B1), C0=0. Result = 2 (S2)
  { (1U << 4) | (1U << 5), (1U << 0) },

  // Test 4: 15 (A) + 0 (B), C0=0. Result = 15 (S1|S2|S3|S4)
  { (1U << 4) | (1U << 2) | (1U << 13) | (1U << 11),
    (1U << 3) | (1U << 0) | (1U << 12) | (1U << 9) },

  // Test 5: 15 (A) + 1 (B1), C0=0. Result = 16 (C4)
  { (1U << 4) | (1U << 2) | (1U << 13) | (1U << 11) | (1U << 5),
    (1U << 8) },

  // Test 6: 9 (A=1001) + 5 (B=0101), C0=1. Result = 15 (S1|S2|S3|S4)
  { (1U << 4) | (1U << 11) | (1U << 5) | (1U << 14) | (1U << 6),
    (1U << 3) | (1U << 0) | (1U << 12) | (1U << 9) },

  // Test 7: 10 (A=1010) + 10 (B=1010), C0=0. Result = 20 (C4 | S3)
  { (1U << 2) | (1U << 11) | (1U << 1) | (1U << 10),
    (1U << 12) | (1U << 8) }
};
const UnitDefinition PROGMEM units_74283[] = {
  { unitName_74283_U1, Y_MASK_74283, NUM_ELEMENTS(testVec_74283_U1), testVec_74283_U1 }
};
















// ==== 3. Main Database Array ====
const IC_Definition icDatabase[] PROGMEM = {
  { icName_7400,  icDesc_7400,   14,  pinFunc_7400,   TEST_PER_UNIT,  4,  units_7400  }, //0
  { icName_7402,  icDesc_7402,   14,  pinFunc_7402,   TEST_PER_UNIT,  4,  units_7402  }, //1
  { icName_7404,  icDesc_7404,   14,  pinFunc_7404,   TEST_PER_UNIT,  6,  units_7404  }, //2
  { icName_7408,  icDesc_7408,   14,  pinFunc_7408,   TEST_PER_UNIT,  4,  units_7408  }, //3
  { icName_7411,  icDesc_7411,   14,  pinFunc_7411,   TEST_PER_UNIT,  3,  units_7411  }, //4
  { icName_7432,  icDesc_7432,   14,  pinFunc_7432,   TEST_PER_UNIT,  4,  units_7432  }, //5
  { icName_7447,  icDesc_7447,   16,  pinFunc_7447,   TEST_OVERALL,   1,  units_7447  }, //6
  { icName_7474,  icDesc_7474,   14,  pinFunc_7474,   TEST_PER_UNIT,  2,  units_7474  }, //7
  { icName_7476,  icDesc_7476,   16,  pinFunc_7476,   TEST_PER_UNIT,  2,  units_7476  }, //8
  { icName_7485,  icDesc_7485,   16,  pinFunc_7485,   TEST_OVERALL,   1,  units_7485  }, //9
  { icName_7486,  icDesc_7486,   14,  pinFunc_7486,   TEST_PER_UNIT,  4,  units_7486  }, //10
  { icName_74138, icDesc_74138,  16,  pinFunc_74138,  TEST_OVERALL,   1,  units_74138 }, //11
  { icName_74139, icDesc_74139,  16,  pinFunc_74139,  TEST_PER_UNIT,  2,  units_74139 }, //12
  { icName_74153, icDesc_74153,  16,  pinFunc_74153,  TEST_PER_UNIT,  2,  units_74153 }, //13
  { icName_74194, icDesc_74194,  16,  pinFunc_74194,  TEST_OVERALL,   1,  units_74194 }, //14
  { icName_74283, icDesc_74283,  16,  pinFunc_74283,  TEST_OVERALL,   1,  units_74283 }, //15
};

#endif
