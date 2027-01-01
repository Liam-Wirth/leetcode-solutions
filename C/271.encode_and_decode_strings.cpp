#include <bits/stdc++.h>
using namespace std;
class Codec {
public:

    // Encodes a list of strings to a single string.
    string encode(vector<string>& strs) {
        string output = "";

        for(string& str : strs) {
            output += to_string(str.size()) + "#" + str;

        }

       return output; 
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(string s) {
        
        vector<string> out;
        size_t numstart = 0;
        while (numstart < s.size()){
            size_t numend = s.find('#', numstart);
            size_t size = stoul(s.substr(numstart, numend));
            out.push_back(s.substr(numend+1, size));
            numstart = numend+1+size;
        }
        
        return out;

    }
};

// Your Codec object will be instantiated and called as such:
// Codec codec;
// codec.decode(codec.encode(strs));

/*

hmm, why not string bounds?
wait regex uses delimiters and escapes when the delimiter is seen, why not do that?


delim = #
escape = \
we need to know how long the string is

so maybe #=5<string> could indicate "this striing is 5 chars long?""


*/
