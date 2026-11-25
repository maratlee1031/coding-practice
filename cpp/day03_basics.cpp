// Day 3 - C++ syntax practice: prefix arrays, reverse loops, in-place marking
// Build and run: Ctrl+Shift+B, or in the cpp folder:
//   g++ -std=c++17 -Wall -Wextra -g day03_basics.cpp -o day03; if ($?) { ./day03 }
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;

// Exercise 1: prefix sums. out[i] = nums[0] + ... + nums[i]
//             {1, 2, 3, 4} -> {1, 3, 6, 10}
vector<int> prefixSums(const vector<int>& nums) {
    vector<int> out(nums.size(), 0);
    // TODO
    out[0] = nums[0];
    for (int i = 1; i < (int)nums.size(); i++) {
        out[i] = out[i - 1] + nums[i];
    }
    return out;
}

// Exercise 2: suffix max, walking from right to left.
//             out[i] = max of nums[i..end]
//             {3, 1, 4, 1, 5, 2} -> {5, 5, 5, 5, 5, 2}
vector<int> suffixMax(const vector<int>& nums) {
    vector<int> out(nums.size(), 0);
    // TODO: for (int i = n - 1; i >= 0; i--)
    int n = (int)nums.size();
    out[n - 1] = nums[n - 1];
    for (int i = n - 2; i >= 0; i--) {
        out[i] = max(nums[i], out[i + 1]);
    }
    return out;
}

// Exercise 3: nums has n values, each in 1..n.
//             Return true if every value 1..n appears (a permutation).
//             No extra array: mark "value v was seen" by making nums[v - 1] negative.
//             Use abs() because a slot may already be negative.
bool isPermutation(vector<int> nums) {
    // TODO
    int n = (int)nums.size();
    for (int i = 0; i < n; i++) {
        int v = abs(nums[i]);
        if (nums[v - 1] > 0) {
            nums[v - 1] = -nums[v - 1];
        }
    }
    for (int i = 0; i < n; i++) {
        if (nums[i] > 0) {
            return false;
        }
    }    
    return true;
}

void print(const vector<int>& v) {
    for (int x : v) cout << x << ' ';
}

int main() {
    print(prefixSums({1, 2, 3, 4}));
    cout << " (expected 1 3 6 10)\n";
    print(suffixMax({3, 1, 4, 1, 5, 2}));
    cout << " (expected 5 5 5 5 5 2)\n";
    cout << isPermutation({3, 1, 2}) << isPermutation({3, 1, 1}) << "  (expected 10)\n";
    return 0;
}
