// Day 4 - C++ syntax practice: two pointers on strings and vectors
// In the cpp folder:
//   g++ -std=c++17 -Wall -Wextra -g day04_basics.cpp -o day04; if ($?) { ./day04 }
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// Exercise 1: reverse s[left..right] (both ends included) and return s.
//             ("abcdef", 1, 4) -> "aedcbf"
string reverseRange(string s, int left, int right) {
    // TODO: while (left < right), swap, then move both pointers
    while (left < right) {
        swap(s[left], s[right]);
        left++;
        right--;
    }
    return s;
}

// Exercise 2: count the vowels (a e i o u, upper or lower case).
//             "IceCreAm" -> 4
bool isVowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
           c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U';
}
int countVowels(const string& s) {
    int count = 0;
    // TODO: write a helper bool isVowel(char c) above this function
    for (char c : s) {
        if (isVowel(c)) {
            count++;
        }
    }
    return count;
}

// Exercise 3: remove every `val` in place (slow / fast pointers).
//             Return how many values are kept; they must be at the front of nums.
//             {3, 2, 2, 3, 4}, val 3 -> returns 3, nums starts with 2 2 4
int removeValue(vector<int>& nums, int val) {
    int slow = 0;
    int n = nums.size();
    for (int fast = 0; fast < n; fast++) {
        if (nums[fast] != val) {
            nums[slow] = nums[fast];
            slow++;
        }
    }
    return slow;
}


int main() {
    cout << reverseRange("abcdef", 1, 4) << "  (expected aedcbf)\n";
    cout << countVowels("IceCreAm") << "  (expected 4)\n";
    vector<int> nums = {3, 2, 2, 3, 4};
    int k = removeValue(nums, 3);
    cout << k << ":";
    for (int i = 0; i < k; i++) cout << ' ' << nums[i];
    cout << "  (expected 3: 2 2 4)\n";
    return 0;
}
