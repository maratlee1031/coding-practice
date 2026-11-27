// Day 5 - C++ syntax practice: sort, skip duplicates, keep the best answer
// In the cpp folder:
//   g++ -std=c++17 -Wall -Wextra -g day05_basics.cpp -o day05; if ($?) { ./day05 }
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;

// Exercise 1: sort nums, then return every different value once (skip duplicates).
//             {3, 1, 3, 2, 1} -> {1, 2, 3}
vector<int> sortedUnique(vector<int> nums) {
    vector<int> out;
    // TODO: sort, then use `continue` when nums[i] == nums[i - 1]
    sort(nums.begin(), nums.end());
    for (int i = 0; i < (int)nums.size(); ++i) {
        if (i > 0 && nums[i] == nums[i - 1]) continue;
        out.push_back(nums[i]);
    }
    return out;
}

// Exercise 2: return the value in nums that is closest to target.
//             {10, 4, -3, 7}, target 5 -> 4     (nums is never empty)
int closestValue(const vector<int>& nums, int target) {
    int best = nums[0];
    // TODO: use abs() and update best
    for (int x : nums) {
        if (abs(x - target) < abs(best - target)) {
            best = x;
        }
    }
    return best;
}

// Exercise 3: nums is sorted. Return all DIFFERENT pairs whose sum is target.
//             {1, 1, 2, 3, 3, 4, 5, 5}, target 6 -> {1 5} {2 4} {3 3}
vector<vector<int>> uniquePairs(const vector<int>& nums, int target) {
    vector<vector<int>> out;
    // TODO: two ends; after a match, move both pointers and skip equal values
    int left = 0;
    int right = nums.size() - 1;
    while (left < right) {
        int sum = nums[left] + nums[right];
        if (sum == target) {
            out.push_back({nums[left], nums[right]});
            // Skip equal values
            int val = nums[left];
            while (left < right && nums[left] == val) ++left;
            val = nums[right];
            while (left < right && nums[right] == val) --right;
        } else if (sum < target) {
            ++left;
        } else {
            --right;
        }
    }
    return out;
}

int main() {
    for (int x : sortedUnique({3, 1, 3, 2, 1})) cout << x << ' ';
    cout << " (expected 1 2 3)\n";
    cout << closestValue({10, 4, -3, 7}, 5) << "  (expected 4)\n";
    for (const vector<int>& p : uniquePairs({1, 1, 2, 3, 3, 4, 5, 5}, 6))
        cout << '{' << p[0] << ' ' << p[1] << "} ";
    cout << " (expected {1 5} {2 4} {3 3})\n";
    return 0;
}
