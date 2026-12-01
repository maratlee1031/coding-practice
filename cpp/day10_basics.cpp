// Day 10 - C++ syntax practice: prefix sums, long long, 2D vectors, hash map counts
// In the cpp folder:
//   g++ -std=c++17 -Wall -Wextra -g day10_basics.cpp -o day10; if ($?) { ./day10 }
#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

// Exercise 1: P has n + 1 numbers. P[0] = 0, P[i + 1] = P[i] + nums[i].
//             {3, -1, 4, 1, -5} -> {0, 3, 2, 6, 7, 2}
vector<long long> prefixSums(const vector<int>& nums) {
    vector<long long> P(nums.size() + 1, 0);
    for (size_t i = 0; i < nums.size(); ++i) {
        P[i + 1] = P[i] + nums[i];
    }
    return P;
}

// Exercise 2: sum of nums[i..j] (both included), in O(1) with P.
//             P of {3, -1, 4, 1, -5}, i = 1, j = 3 -> -1 + 4 + 1 = 4
long long rangeSum(const vector<long long>& P, int i, int j) {
    return P[j + 1] - P[i];
}

// Exercise 3: how many subarrays have sum 0?
//             {1, -1, 2, -2, 0} -> 6
//             Two prefix sums that are equal mean the part between them sums to 0.
long long countZeroSum(const vector<int>& nums) {
    unordered_map<long long, int> seen;   // prefix value -> how many times seen
    seen[0] = 1;                          // the empty prefix
    long long prefix = 0, count = 0;
    for (int x : nums) {
        prefix += x;
        count += seen[prefix];
        seen[prefix]++;
    }
    return count;
}

int main() {
    vector<long long> P = prefixSums({3, -1, 4, 1, -5});
    for (long long x : P) cout << x << ' ';
    cout << " (expected 0 3 2 6 7 2)\n";
    cout << rangeSum(P, 1, 3) << "  (expected 4)\n";
    cout << rangeSum(P, 0, 4) << "  (expected 2)\n";
    cout << countZeroSum({1, -1, 2, -2, 0}) << "  (expected 6)\n";
    cout << countZeroSum({1, 2, 3}) << "  (expected 0)\n";
    return 0;
}
