// ============================================================
// SolenoidPatterns.cpp
//
// Implements 4 reusable solenoid patterns.
// Each pattern has its own step list and loop interval.
// ============================================================

#include "SolenoidPatterns.h"

// ---------------------------
// Pattern A
// ---------------------------
SolenoidStep patternA_steps[] = {
    {80, 130},
    {501, 0},
    {80, 131},
    {502, 0},
    {80, 132},
    {1003, 0},
};

SolenoidPattern g_patternA = {
    patternA_steps,
    6,
    5000
};

// ---------------------------
// Pattern B
// ---------------------------
SolenoidStep patternB_steps[] = {
    {80, 130},
    {501, 0},
    {80, 131},
    {502, 0},
    {80, 132},
    {1003, 0},
};

SolenoidPattern g_patternB = {
    patternB_steps,
    6,
    5000
};

// ---------------------------
// Pattern C
// ---------------------------
SolenoidStep patternC_steps[] = {
    {90, 130},
    {501, 0},
    {90, 131},
    {502, 0},
    {90, 132},
    {1003, 0},
};

SolenoidPattern g_patternC = {
    patternC_steps,
    6,
    5000
};

// ---------------------------
// Pattern D
// ---------------------------
SolenoidStep patternD_steps[] = {
    {100, 154},
    {1000, 0},
};

SolenoidPattern g_patternD = {
    patternD_steps,
    2,
    5000
};

