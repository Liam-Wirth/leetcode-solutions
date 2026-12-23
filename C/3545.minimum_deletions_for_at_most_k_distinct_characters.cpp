#include <algorithm>
#include <vector>
#include <stdlib.h>
#include <string>
using namespace std;
class Solution {
public:
  int minDeletion(string s, int k) {
    vector<int> freq(26, 0);
    size_t amt;
    int del = 0;

    for (char c : s) {
      freq[c - 'a']++; // char math lol
    }
    sort(freq.rbegin(), freq.rend());
    // now we have to think about removing the least amount of letters total, to
    // do this, we grab K largest numbers, and remove the rest:

    for (int i = k; i < 26; i++) {
      del += freq[i];
    }

    return del;
  }
};
