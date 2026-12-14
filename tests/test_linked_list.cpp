#include <iostream>
#include "../src/ds/linked_list.h"

int main() {
    LinkedList<int> list;
    std::cout<< (list.empty() ? "PASS": "FAIL") << ": new list is empty \n"; 
    std::cout << (list.size() == 0 ? "PASS" : "FAIL") << ": new list has size 0\n";

    list.push_back(7);
    std::cout << (list.size() == 1 ? "PASS" : "FAIL") << ": size is 1 after one push_back\n";
    std::cout << (!list.empty() ? "PASS" : "FAIL") << ": not empty after push_back\n";
    std::cout << (list.front() == 7 ? "PASS" : "FAIL") << ": front is 7\n";

    list.push_back(2);
    list.push_back(3);
    std::cout << (list.size() == 3 ? "PASS" : "FAIL") << ": size is 3 after two push backs\n";
    list.pop_front();
    std::cout << (list.size() == 2 ? "PASS" : "FAIL") << ": size is 2 after 1 pop\n";
    std::cout << (list.front() == 2 ? "PASS" : "FAIL") << ": front is 2\n";

    list.pop_front();
    list.pop_front();
    std::cout << (list.size() == 0 ? "PASS" : "FAIL") << ": empty\n";
    std::cout << (list.empty() ? "PASS" : "FAIL") << ": empty\n";

    list.push_back(1);
    list.push_back(5);
    list.push_back(7);
    list.push_back(9);
    list.push_back(4);
    std::cout << (list.size() == 5 ? "PASS" : "FAIL") << ": 5 items\n";
    std::cout << (!list.empty() ? "PASS" : "FAIL") << ": not empty\n";
    list.clear();
    std::cout << (list.size() == 0 ? "PASS" : "FAIL") << ": empty\n";
    std::cout << (list.empty() ? "PASS" : "FAIL") << ": empty\n";


    return 0;

    
}