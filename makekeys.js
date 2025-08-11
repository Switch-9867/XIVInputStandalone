const fs = require('node:fs');
const path = require('path');

// Use constants for values that don't change.
const INPUT_CSV_FILE = 'keycodes.csv';
const OUTPUT_DIR = 'src';
const HEADER_FILENAME = 'keycodes.h';
const CPP_FILENAME = 'keycodes.cpp';

/**
 * Parses the raw CSV text into an array of keycode objects.
 * @param {string} csvContent The raw string content from the CSV file.
 * @returns {Array<object>} An array of { constant, value, description }.
 */
function parseKeycodes(csvContent) {
    return csvContent
        .split(/\r?\n/) // Split into lines
        .filter(line => line && !line.includes("Constant")) // Filter out empty lines and the header
        .map(line => { // Map each valid line to an object
            const [constant, value, description] = line.split(',').map(s => s.trim());
            return { constant, value, description };
        });
}

/**
 * Generates the C++ header file content as a static string.
 * @returns {string} The content for keycodes.h.
 */
function generateHeaderFileContent() {
    return `// Keycodes.h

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
`;
}

/**
 * Generates the C++ source file content from the parsed keycode data.
 * @param {Array<object>} keycodes The array of keycode objects.
 * @returns {string} The content for keycodes.cpp.
 */
function generateCppFileContent(keycodes) {
    const escape = (str) => str.replace(/\\/g, '\\\\').replace(/"/g, '\\"');

    const lines = [
        '#include "keycodes.h"',
        '',
        'const std::vector<KeyCode> keycodeTable = {',
        ...keycodes.map(kc => `    { "${escape(kc.constant)}", ${kc.value}, "${escape(kc.description)}" },`),
        '};'
    ];

    return lines.join('\n');
}

/**
 * Main function to orchestrate the script's execution.
 */
function run() {
    try {
        // --- 1. Preparation ---
        // Create the output directory once.
        fs.mkdirSync(OUTPUT_DIR, { recursive: true });

        // --- 2. Read and Parse ---
        // Read the source file synchronously.
        const csvContent = fs.readFileSync(INPUT_CSV_FILE, 'utf8');
        const keycodes = parseKeycodes(csvContent);

        // --- 3. Generate Content ---
        const headerContent = generateHeaderFileContent();
        const cppContent = generateCppFileContent(keycodes);

        // --- 4. Write Files ---
        fs.writeFileSync(path.join(OUTPUT_DIR, HEADER_FILENAME), headerContent);
        fs.writeFileSync(path.join(OUTPUT_DIR, CPP_FILENAME), cppContent);
        
        console.log(`✅ Successfully generated ${HEADER_FILENAME} and ${CPP_FILENAME} in '${OUTPUT_DIR}/'`);

    } catch (err) {
        console.error('❌ An error occurred:', err);
    }
}

// Execute the main function.
run();