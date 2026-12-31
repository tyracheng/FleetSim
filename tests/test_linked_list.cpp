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


    LinkedList<int> original;
    original.push_back(1);
    original.push_back(2);
    original.push_back(3); 
    LinkedList<int> copy(original);
    std::cout << (copy.size() == 3 ? "PASS" : "FAIL") << ": copied successfully: size 3\n";
    std::cout << (copy.front() == 1 ? "PASS" : "FAIL") << ": copied successfully: front is 1\n";
    copy.pop_front();
    std::cout << (copy.size() == 2 ? "PASS" : "FAIL") << ": copy is size 2\n";
    std::cout << (original.size() == 3 ? "PASS" : "FAIL") << ": original is still size 3\n";
    std::cout << (original.front() == 1 ? "PASS" : "FAIL") << ": original front is still 1\n";
    std::cout << (copy.front() == 2 ? "PASS" : "FAIL") << ": popped successfully\n";

    LinkedList<int> a;
    a.push_back(1);
    a.push_back(2);
    a.push_back(3);

    LinkedList<int> b;
    b.push_back(7);
    b.push_back(8);

    b = a;
    std::cout << (b.size() == 3 ? "PASS" : "FAIL") << ": b has size 3 after assignment\n";
    std::cout << (b.front() == 1 ? "PASS" : "FAIL") << ": b's old 7 and 8 are gone\n";
    b.pop_front();
    std::cout << (b.size() == 2 ? "PASS" : "FAIL") << ": checking the node content \n";
    std::cout << (a.size() == 3 ? "PASS" : "FAIL") << ": a did not change, still size 3\n";
    std::cout << (a.front() == 1 ? "PASS" : "FAIL") << ": front is still 2 for a\n";

    a = a;
    std::cout << (a.size() == 3 ? "PASS" : "FAIL") << "\n";
    std::cout << (a.front() == 1 ? "PASS" : "FAIL") << "\n";


    return 0;
}

// clang++ -std=c++17 -Wall -Wextra -g tests/test_linked_list.cpp -o test_linked_list && ./test_linked_list