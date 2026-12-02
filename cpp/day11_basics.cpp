// Day 11 - C++ syntax practice: % with negative numbers, compressing rows, first-index maps
// In the cpp folder:
//   g++ -std=c++17 -Wall -Wextra -g day11_basics.cpp -o day11; if ($?) { ./day11 }
#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

// Exercise 1: remainder that is always in 0..k-1, even when a is negative.
//             In C++, -7 % 5 is -2. We want 3 (like Python).
//             safeMod(-7, 5) -> 3    safeMod(12, 5) -> 2
int safeMod(long long a, int k) {
    // TODO: one line, ((a % k) + k) % k
    return static_cast<int>(((a % k) + k) % k);
}

// Exercise 2: add rows top..bottom together, column by column.
//             rows = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}, top = 1, bottom = 2 -> {11, 13, 15}
vector<int> columnSums(const vector<vector<int>>& rows, int top, int bottom) {
    vector<int> out(rows[0].size(), 0);
    // TODO: two loops
    for (int r = top; r <= bottom; r++) {
        for (size_t c = 0; c < rows[0].size(); c++) {
            out[c] += rows[r][c];
        }
    }
    return out;
}

// Exercise 3: length of the longest subarray whose sum is divisible by k (0 if none).
//             {2, 7, 6, 1, 4, 5}, k = 3 -> 4     (7 + 6 + 1 + 4 = 18)
//             Same remainder twice -> the part between them is divisible by k.
//             Keep the FIRST index of every remainder.
int longestDivisible(const vector<int>& nums, int k) {
    unordered_map<int, int> first;   // remainder -> first index where it appeared
    first[0] = -1;
    long long prefix = 0;
    int best = 0;
    // TODO: prefix += x; r = safeMod(prefix, k); if r was seen, update best, else store i
    for (int i = 0; i < static_cast<int>(nums.size()); i++) {
        prefix += nums[i];
        int r = safeMod(prefix, k);
        
        if (first.count(r)) {
            best = max(best, i - first[r]);
        } else {
            first[r] = i;
        }
    }
    return best;
}

int main() {
    cout << safeMod(-7, 5) << ' ' << safeMod(12, 5) << ' ' << safeMod(-10, 5) << "  (expected 3 2 0)\n";
    vector<vector<int>> rows = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    for (int x : columnSums(rows, 1, 2)) cout << x << ' ';
    cout << " (expected 11 13 15)\n";
    for (int x : columnSums(rows, 0, 0)) cout << x << ' ';
    cout << " (expected 1 2 3)\n";
    cout << longestDivisible({2, 7, 6, 1, 4, 5}, 3) << "  (expected 4)\n";
    cout << longestDivisible({-1, 2, 9}, 2) << "  (expected 3)\n";
    cout << longestDivisible({1, 1}, 5) << "  (expected 0)\n";
    return 0;
}
