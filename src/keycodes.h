// Keycodes.h

#ifndef KEYCODES_H
#define KEYCODES_H

#include <string>
#include <vector>

// Define the structure for your keycodes
struct KeyCode {
    const char* name;
    int code;
    const char* description;
};

// Declare the table as 'extern'.
// This is a promise that the variable is DEFINED somewhere else.
extern const std::vector<KeyCode> keycodeTable;

#endif // KEYCODES_H
