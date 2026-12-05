#include <cassert>
#include <cstring>
#include <iostream>

void reverseString(char* s) {
    int n = std::strlen(s);
    for (int i = 0; i < n / 2; ++i) {
        char tmp = s[i];
        s[i] = s[n - 1 - i];
        s[n - 1 - i] = tmp;
    }
}

void testReverseString() {
    char odd[] = "hello";
    reverseString(odd);
    assert(std::strcmp(odd, "olleh") == 0);

    char even[] = "abcd";
    reverseString(even);
    assert(std::strcmp(even, "dcba") == 0);

    char single[] = "x";
    reverseString(single);
    assert(std::strcmp(single, "x") == 0);

    char empty[] = "";
    reverseString(empty);
    assert(std::strcmp(empty, "") == 0);

    std::cout << "Tests passed\n";
}

int main() {
    testReverseString();
}