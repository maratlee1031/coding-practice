// Day 2 - C++ syntax practice: sort, lambda, pair, string as a map key
// Build and run: Ctrl+Shift+B, or in the cpp folder:
//   g++ -std=c++17 -Wall -Wextra -g day02_basics.cpp -o day02; ./day02
#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;

// Exercise 1: sort nums from largest to smallest (sort + lambda)
vector<int> sortDesc(vector<int> nums) {
    sort(nums.begin(), nums.end(), [](auto a, auto b){return a > b;});
    return nums;
}

// Exercise 2: return s with its letters sorted, e.g. "tea" -> "aet"
string sortedKey(string s) {
    sort(s.begin(), s.end());
    return s;
}

// Exercise 3: how many anagram groups are in words?
//             Use unordered_map<string, int> with key sortedKey(w)
int countGroups(const vector<string>& words) {
    unordered_map<string, int> groups;
    for (const string& w : words) {
        string key = sortedKey(w);
        groups[key]++;
    }
    return groups.size();
}

// Exercise 4: sort (score, name) by score descending, return the top name
string topName(vector<pair<int, string>> people) {
    sort(people.begin(), people.end(), [](const auto& a, const auto& b) {
        return a.first > b.first;
    });
    if (!people.empty()) {
        return people[0].second;
    }
    return "";
}

void print(const vector<int>& v) {
    for (int x : v) cout << x << ' ';
}

int main() {
    print(sortDesc({3, 1, 4, 1, 5}));
    cout << " (expected 5 4 3 1 1)\n";
    cout << sortedKey("tea") << "  (expected aet)\n";
    cout << countGroups({"eat", "tea", "tan", "ate", "nat", "bat"}) << "  (expected 3)\n";
    cout << topName({{80, "Amy"}, {95, "Bob"}, {70, "Cat"}}) << "  (expected Bob)\n";
    return 0;
}
