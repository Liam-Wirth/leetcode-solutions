#include <string>
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countVowelSubstrings(string word) {

        std::unordered_set<char> vowels = {'a', 'e', 'i', 'o', 'u'};
        int out = 0;
        for (int l = 0; l < word.size(); l++) {
            if (vowels.contains(word[l])) {
                // then we need to start counting
                std::unordered_set<char> seen;
                seen.insert(word[l]);
                // keep goin
                for (int r = l + 1; r < word.size(); r++) {
                    if (vowels.contains(word[r])) {
                        seen.insert(word[r]);
                        if (seen.size() == vowels.size()) {
                            out += 1;
                        }
                        continue;
                    } else {
                        // we 
                        break;
                    }
                }
            }
        }
        return out;
    }
};

