#include <iostream>

// gives me a pointer to an array with our input.
std::string GetInput() {
    // Something is wack if its over 8kb, and I have no better way to find length without tutorials.
    // Update: it was over 8kb. I still don't know a better way to get the length.
    const uint16_t maxLength = 8192*4;

    FILE *file = fopen("../input", "r");

    char buffer[maxLength];
    auto f_len = fread(buffer, sizeof buffer[0], maxLength, file);

    // Reread the actual length this time.
    rewind(file);
    char resultUnformatted[f_len];
    fread(resultUnformatted, sizeof resultUnformatted[0], f_len, file);
    fclose(file);

    std::string result = resultUnformatted;

    // I don't like all the newlines. Get rid of them.
    for (int16_t i = 0; i < f_len; i++) {
        auto pos = result.find('\n');
        if (pos != std::string::npos) {
            result.replace(pos, 1, "");
        }
    }

    result.shrink_to_fit();

    return result;
}

/// Advent of code 2025 day 1. For more info, see <a href="https://adventofcode.com/2025/day/1">this page</a>.
/// I tried to do this using nothing but documentation. No tutorials.
int main() {
    std::string input = GetInput();

    uint16_t password = 0;
    int16_t position = 50;

    uint8_t currentInstructionLength;

    for (int16_t i = 0; i < input.length(); i += currentInstructionLength) {
        // Get our next direction input.
        auto trimmedInput = input.substr(i, input.length() - i);
        trimmedInput[0] = 0; // thats definitely not R or L;
        currentInstructionLength = trimmedInput.find_first_of("RL");


        // Parse directions
        char direction = input[i];
        auto temp = input.substr(i + 1, currentInstructionLength-1);
        int amount = atoi(temp.c_str());

        if (direction == 'L') {
            position -= amount;
        } else if (direction == 'R') {
            position += amount;
        } else {
            // if we dont have a direction, something broke.
            continue;
        }

        while (position < 0) { position += 100; }
        while (position > 99) { position -= 100; }

        if (position == 0) { password++; }
    }

    std::cout << password << std::endl;

    return 0;
}
