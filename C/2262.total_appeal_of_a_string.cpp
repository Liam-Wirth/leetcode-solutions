#include <iostream>
#include <string>
using namespace std;
//TODO: revisit this one

class Solution {
public:

    long long appealSum(string s) {
        long long appeal = 0;
        long long cur = 0;
        vector<int> idx(26, -1); // keyed by s[i] - 'a'
        long long ending = 0;
        for(auto i = 0; i < s.size(); i++) {
            int c = s[i] - 'a';
            cur += i - idx[c];
            appeal+= cur;
            idx[c] = i;

        }



        return appeal;


        
    }
};

