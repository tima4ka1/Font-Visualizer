#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

/**
 * Converts a hexadecimal string (e.g. "001824243C242400") into a vector of bytes.
 * Each 2 hex characters represent one byte (8 bits).
 */
vector<unsigned char> hexToBytes(const string &hex) {
    vector<unsigned char> bytes;
    for (size_t i = 0; i < hex.length(); i += 2) {
        string byteString = hex.substr(i, 2);
        unsigned char byte = static_cast<unsigned char>(stoi(byteString, nullptr, 16));
        bytes.push_back(byte);
    }
    return bytes;
}

/**
 * Prints an 8x8 matrix representing a letter or symbol.
 * Each byte corresponds to one row, and each bit (from left to right)
 * determines whether a pixel is filled ("█") or empty (" ").
 */
void printMatrix(const vector<unsigned char> &bytes) {
    for (unsigned char byte : bytes) {
        for (int bit = 7; bit >= 0; bit--) {
            cout << ((byte & (1 << bit)) ? "█" : " ");
        }
        cout << endl;
    }
}

int main() {
    cout << "Paste all hex codes (each on a new line), then press Enter twice:\n" << endl;

    string allInput, line;
    vector<string> hexCodes;

    // Read all input lines (block paste supported)
    while (true) {
        getline(cin, line);
        if (line.empty()) break; // empty line means end of input
        hexCodes.push_back(line);
    }

    if (hexCodes.empty()) {
        cout << "No input received. Exiting." << endl;
        return 0;
    }

    cout << "\n✅ Result:\n" << endl;

    // Display each character separately
    for (size_t i = 0; i < hexCodes.size(); i++) {
        string cleanHex;
        for (char c : hexCodes[i]) {
            if (c != ' ' && c != '\t' && c != '\n')
                cleanHex += c;
        }

        if (cleanHex.length() != 16) {
            cout << "⚠️ Skipping invalid code at line " << i + 1 << " (not 16 hex digits)\n";
            continue;
        }

        vector<unsigned char> bytes = hexToBytes(cleanHex);

        cout << "Letter " << char('A' + i) << ":\n";
        printMatrix(bytes);
        cout << endl;
    }

    return 0;
}

/*
--------------------------------------------
 Instructions
--------------------------------------------
💡 Usage:
1. Run the program (e.g. ./font_visualizer).
2. Paste your hex codes — one per line.
   Example input:
   001824243C242400
   0078444478447800
3. After pasting all lines, press Enter twice.
4. The program will print each letter as an 8x8 pixel matrix.

⚠️ Notes:
- Each code must contain exactly 16 hexadecimal digits (8 bytes).
- Invalid lines will be skipped.
- Each “█” represents a filled pixel, and spaces represent empty ones.

Example output:

Letter A:
   ████
  █    █
  ██████
  █    █
  █    █
*/