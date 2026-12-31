#pragma once
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "warehouse_map.h"

// Reads a floor plan file and builds the WarehouseMap.
// Throws std::runtime_error if the file can't be opened, is empty,
// or has rows of different lengths.
inline WarehouseMap load_map(const std::string& path) {
    std::ifstream inf{path};
    if (!inf) {
        throw std::runtime_error("Cannot open this file");
    }

    std::string strInput{};
    std::vector<std::string> strings;

    while (std::getline(inf, strInput)) {
        strings.push_back(strInput);
    }

    if (strings.empty()) {
        throw std::runtime_error("Map file is empty");
    }

    size_t length = strings[0].length();
    for (size_t i = 0; i < strings.size(); i++) {
        if (strings[i].length() != length) {
            throw std::runtime_error("Row " + std::to_string(i + 1) + " is of different length \n");
        }
    }

    WarehouseMap map(strings);
    return map; 
}
