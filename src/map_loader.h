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
    // TODO 1: open the file and read every line into a vector<string>
    // TODO 2: if the file can't open, or there are no rows, throw std::runtime_error("some message")
    // TODO 3: if any row's length differs from the first row's, throw as well
    // TODO 4: return WarehouseMap(rows);
}
