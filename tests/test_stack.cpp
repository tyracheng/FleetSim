#include <iostream>
#include "../src/ds/stack.h"

int main() {
    Stack<int> stack;
    std::cout << (stack.empty() ? "PASS" : "FAIL") << ": stack is initially empty\n";

    stack.push(1);
    stack.push(2);
    stack.push(3);
    std::cout << (stack.size() == 3 ? "PASS" : "FAIL") << ": stack size is 3\n";
    std::cout << (stack.top() == 3 ? "PASS" : "FAIL") << ": stack top is 3\n";
    stack.pop();
    std::cout << (stack.size() == 2 ? "PASS" : "FAIL") << ": stack size is 2\n";
    std::cout << (stack.top() == 2 ? "PASS" : "FAIL") << ": stack top is 2\n";
    stack.pop();
    std::cout << (stack.size() == 1 ? "PASS" : "FAIL") << ": stack size is 1\n";
    std::cout << (stack.top() == 1 ? "PASS" : "FAIL") << ": stack top is 1\n";
    stack.pop();
    std::cout << (stack.size() == 0 ? "PASS" : "FAIL") << ": stack size is 0\n";
    std::cout << (stack.empty() ? "PASS" : "FAIL") << ": stack is now empty\n";

};

// clang++ -std=c++17 -Wall -Wextra -g tests/test_stack.cpp -o test_stack && ./test_stack
