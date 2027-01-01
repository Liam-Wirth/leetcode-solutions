#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isValid(string s) {
        stack<char> stack;
        for (char ch : s) {
            switch(ch) {
                case '(':
                    stack.push(')');
                    break;
                case '{':
                    stack.push('}');
                    break;
                case '[':
                    stack.push(']');
                    break;
                default:
                    // char is a closing paren, needs to be off stack

                    if(stack.empty()) {
                        return false;
                    }
                    char top = stack.top();
                    stack.pop();
                    if(top !=ch) {
                        return false;
                    }
            }
        }
        return stack.empty();
        
    }
};

