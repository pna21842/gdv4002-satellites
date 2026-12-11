#pragma once

// Keys we want to use for the demo.  These have the following values
// Key.W = 0
// Key.A = 1
// Key.S = 2
// Key.D = 3
// Key.SPACE = 4
// These map to bit flags in the keys bitset we setup in main.cpp
// This enum isn't essential, but using Keys.W instead of just '0' makes our code more readable
// Checkout the workshop handbook (chapter 6) for more info
enum Key { W, A, S, D, SPACE };