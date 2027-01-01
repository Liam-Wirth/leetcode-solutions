#include <bits/stdc++.h>
using namespace std;
/*
my thought process is as follows, I initially thought
"why not check and see if each row and column sums to <= 45? but that wont
handle duplicates, instead we'll just hash the whole thing per column, and per
row, and then keeping track of each "box" we are in based on whatever modulo 3
it is" while(still_checking) {
*/
class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        bool cols[9][9] = {};
        bool rows[9][9] = {};
        bool boxes[9][9] = {};
        for (int row = 0; row < 9; row++) {
            for (int col = 0; col < 9; col++) {
                if (board[row][col] == '.')
                    continue;

                int val = board[row][col] - '1';
                int box = (row / 3) * 3 + (col / 3);

                if (cols[col][val] || rows[row][val] || boxes[box][val]) {
                    return false;
                }
                cols[col][val] = true;
                rows[row][val] = true;
                boxes[box][val] = true;
            }
        }
        return true;
    }
};

