#include <iostream>
#include <algorithm>
#include <cctype>

bool IsReversed(const std::string& word1, const std::string& word2) {
    return std::equal(
        word1.begin(),           
        word1.end(),            
        word2.rbegin(),         
        word2.rend(),            
        [](char c1, char c2) {  
            return std::tolower(c1) == std::tolower(c2);  
        }
    );
}

int main() {
    std::string word1, word2;
    std::getline(std::cin, word1);
    std::getline(std::cin, word2);
    
    std::cout << (IsReversed(word1, word2) ? "true" : "false")
              << std::endl;    
}