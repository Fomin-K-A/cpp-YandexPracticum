#include <cstdlib>
#include <iostream>
#include <string>
#include <stack>

bool IsOpeningParenthesis(const char c) {
    return c == '(' || c == '{' || c == '[';
}

char ClosingParenthesis(const char c) {
    if (c == '(') {
        return ')';
    }
    if (c == '{') {
        return '}';
    }
    if (c == '[') {
        return ']';
    }
    std::abort();
}

bool IsValidSequence(const std::string& str) {
    std::stack<char> stack;

    for (char ch : str) {
        if (IsOpeningParenthesis(ch)) {
            stack.push(ch);
            continue;
        }
        if (stack.empty()) {
            return false;
        }
        if (ClosingParenthesis(stack.top()) != ch) {
            return false;
        }
        stack.pop();
    }

    return stack.empty();
}

using namespace std::literals;

int main() {
    std::string sequence;
    std::cin >> sequence;
    std::cout << (IsValidSequence(sequence) ? "Да"s : "Нет"s) << std::endl;
}