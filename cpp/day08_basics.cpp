// Day 8 - C++ syntax practice: sliding windows, unordered_map erase, INT_MIN
// In the cpp folder:
//   g++ -std=c++17 -Wall -Wextra -g day08_basics.cpp -o day08; if ($?) { ./day08 }
#include <algorithm>
#include <climits>
#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

// Exercise 1 (fixed window): largest sum of k numbers next to each other.
//             {2, 1, 5, 1, 3, 2}, k = 3 -> 9      (5 + 1 + 3)
//             Numbers can be negative, so start best at INT_MIN, not 0.
int maxWindowSum(const vector<int>& nums, int k) {
    int best = INT_MIN;
    int sum = 0;
    for (int right = 0; right < (int)nums.size(); right++) {
        sum += nums[right];
        if (right >= k) {
            sum -= nums[right - k];
        }
        if (right >= k - 1) {
            best = max(best, sum);
        }
    }
    return best;
}

// Exercise 2 (fixed window + counting map): how many windows of size k
//             have k different values?
//             {1, 2, 1, 3, 4, 3}, k = 3 -> 2      ({2, 1, 3} and {1, 3, 4})
int countDistinctWindows(const vector<int>& nums, int k) {
    unordered_map<int, int> cnt;   // value -> how many times it is in the window
    int count = 0;
    for (int right = 0; right < (int)nums.size(); right++) {
        cnt[nums[right]]++;
        if (right >= k) {
            int left_val = nums[right - k];
            cnt[left_val]--;
            if (cnt[left_val] == 0) {
                cnt.erase(left_val);
            }
        }
        if (right >= k - 1 && (int)cnt.size() == k) {
            count++;
        }
    }
    return count;
}

// Exercise 3 (window that grows and shrinks): all numbers are >= 0.
//             Longest run of neighbours whose sum is <= limit.
//             {3, 1, 2, 1, 4, 1}, limit = 5 -> 3   (1 + 2 + 1)
int longestSumAtMost(const vector<int>& nums, int limit) {
    int best = 0;
    int sum = 0;
    int left = 0;
    for (int right = 0; right < (int)nums.size(); right++) {
        sum += nums[right];
        while (sum > limit) {
            sum -= nums[left];
            left++;
        }
        best = max(best, right - left + 1);
    }
    return best;
}

int main() {
    cout << maxWindowSum({2, 1, 5, 1, 3, 2}, 3) << "  (expected 9)\n";
    cout << maxWindowSum({-3, -1, -2}, 2) << "  (expected -3)\n";
    cout << countDistinctWindows({1, 2, 1, 3, 4, 3}, 3) << "  (expected 2)\n";
    cout << countDistinctWindows({5, 5, 5}, 1) << "  (expected 3)\n";
    cout << longestSumAtMost({3, 1, 2, 1, 4, 1}, 5) << "  (expected 3)\n";
    cout << longestSumAtMost({9, 9}, 5) << "  (expected 0)\n";
    return 0;
}
