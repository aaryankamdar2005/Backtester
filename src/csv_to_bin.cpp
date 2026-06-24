#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstring>
#include "../include/types.h"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input.csv> <output.bin>\n";
        return 1;
    }

    std::ifstream infile(argv[1]);
    if (!infile.is_open()) {
        std::cerr << "Failed to open input file.\n";
        return 1;
    }

    std::ofstream outfile(argv[2], std::ios::binary);
    if (!outfile.is_open()) {
        std::cerr << "Failed to open output file.\n";
        return 1;
    }

    std::string line;
    // Skip header assuming format: Symbol,Timestamp,Price,Volume,Side
    std::getline(infile, line);

    size_t count = 0;
    while (std::getline(infile, line)) {
        if (line.empty()) continue;

        Tick tick{};
        std::memset(&tick, 0, sizeof(Tick)); // Clear padding

        std::stringstream ss(line);
        std::string token;

        // Symbol
        if (std::getline(ss, token, ',')) {
            std::strncpy(tick.symbol, token.c_str(), sizeof(tick.symbol) - 1);
        }
        // Timestamp
        if (std::getline(ss, token, ',')) {
            tick.timestamp = std::stoull(token);
        }
        // Price
        if (std::getline(ss, token, ',')) {
            tick.price = std::stod(token);
        }
        // Volume
        if (std::getline(ss, token, ',')) {
            tick.volume = static_cast<uint32_t>(std::stoul(token));
        }
        // Side
        if (std::getline(ss, token, ',')) {
            tick.side = static_cast<uint8_t>(std::stoi(token));
        }

        outfile.write(reinterpret_cast<const char*>(&tick), sizeof(Tick));
        ++count;
    }

    std::cout << "Successfully converted " << count << " ticks to binary.\n";
    return 0;
}
