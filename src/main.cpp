#include <iostream>
#include <exception>
#include "warehouse_map.h"
#include "map_loader.h"

int main() {
    try {
        WarehouseMap map = load_map("maps/warehouse.map");
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}

// int main() {
//     std::ifstream inf{"maps/warehouse.map"};

//     if (!inf) {
//         std::cerr << "Cannot open warehouse.map\n";
//         return 1;
//     }

//     std::string strInput{};
//     std::vector<std::string> strings;

//     while (std::getline(inf, strInput)) {
//         strings.push_back(strInput);
//         std::cout << strInput << "\n";
//     }
//     std::cout << strings.size() << "\n";

//     if (strings.empty()) {
//         return 1;
//     }

//     size_t length = strings[0].length();
//     for (size_t i = 0; i < strings.size(); i++) {
//         if (strings[i].length() != length) {
//             std::cerr << "Row " << i + 1 << " is of different length. \n";
//             return 1;
//         }
//     }

//     WarehouseMap map(strings);
//     std::cout << map.width() << " x " << map.height() << "\n";

//     int count = 0;
//     for (int x = 0; x < map.width(); x++) {
//         for (int y = 0; y < map.height(); y++) {
//             if (map.valid(x, y)) {
//                 count++;
//             }
//         }
//     }

//     std::cout << map.components().size() << "\n";

//     return 0;
// }

// clang++ -std=c++17 -Wall -Wextra -g src/main.cpp -o fleetsim && ./fleetsim