#include <iostream>
#include <string>
using namespace std;
class Solution {
public:
    int myAtoi(string s) {
        int64_t out = 0;
        int sign = 1;
        ltrim(s);

        for (size_t i = 0; i < s.length(); i++) {
            if (s[i] == '-' && i == 0) {
                sign = -1;
            } else if (s[i] == '+' && i == 0) {
                sign = 1;
            } else {
                if (s[i] < '0' || s[i] > '9') {
                    break;
                }

                out = out * 10 + sign * (s[i] - '0');

                if (out > std::numeric_limits<int>::max()) {
                    return std::numeric_limits<int>::max();
                }
                if (out < std::numeric_limits<int>::min()) {
                    return std::numeric_limits<int>::min();
                }
            }
        }

        return static_cast<int>(out);
    }
    void ltrim(std::string& s) {
        // Finds the first character that is NOT a space, tab, newline, etc.
        size_t start = s.find_first_not_of(" \t\n\r\f\v");

        if (start == std::string::npos) {
            s.clear();
        } else {
            s.erase(0, start);
        }
    }
    bool would_overflow(int& i) {
        int MAX_DIV = std::numeric_limits<int>::max() / 10;
        int MIN_DIV = std::numeric_limits<int>::min() / 10;
        if (i >= MAX_DIV || i <= MIN_DIV) {
            return true;
        } else {
            return false;
        }
    }
};
