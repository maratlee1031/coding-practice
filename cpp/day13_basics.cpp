// Day 13 - C++ syntax practice: monotonic stack, pair, structured bindings, struct + getline
// In the cpp folder:
//   g++ -std=c++17 -Wall -Wextra -g day13_basics.cpp -o day13; if ($?) { ./day13 }
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// Exercise 1: for every number, the first LARGER number to its right (-1 if none).
//             {2, 1, 2, 4, 3} -> {4, 2, 4, -1, -1}
//             Keep a stack of indices whose answer is still unknown.
//             A new number pops every smaller number on top: it is their answer.
vector<int> nextGreater(const vector<int>& nums) {
    vector<int> ans(nums.size(), -1);
    vector<int> st;   // indices
    // TODO: for each i: while the top is smaller than nums[i], set its answer and pop; push i
    for (int i = 0; i < (int)nums.size(); i++) {
        // 當堆疊不是空的，且堆疊頂端對應的數字小於目前的 nums[i]
        while (!st.empty() && nums[st.back()] < nums[i]) {
            ans[st.back()] = nums[i];
            st.pop_back();
        }
        st.push_back(i); 
    }
    return ans;
}

// Exercise 2: group equal neighbours into (char, count) pairs.
//             "aaabccdd" -> (a,3) (b,1) (c,2) (d,2)
//             The back of out is the run we are building: same char -> count + 1,
//             new char -> push_back({c, 1}).
vector<pair<char, int>> runs(const string& s) {
    vector<pair<char, int>> out;
    // TODO
    for (char c : s) {
        if (!out.empty() && out.back().first == c) {
            out.back().second++;
        } else {
            out.push_back({c, 1});
        }
    }
    return out;
}

// Exercise 3: parse one log line "id:type:time" into a struct.
//             "3:start:15" -> {3, "start", 15}
//             Use getline(ss, part, ':') three times and stoi.
struct LogLine {
    int id;
    string type;
    int time;
};

LogLine parseLog(const string& line) {
    LogLine out{0, "", 0};
    // TODO
     stringstream ss(line);
    string part;

    if (getline(ss, part, ':')) {
        out.id = stoi(part);
    }
    if (getline(ss, part, ':')) {
        out.type = part;
    }
    if (getline(ss, part, ':')) {
        out.time = stoi(part);
    }
    return out;
};

int main() {
    for (int x : nextGreater({2, 1, 2, 4, 3})) cout << x << ' ';
    cout << " (expected 4 2 4 -1 -1)\n";
    for (int x : nextGreater({5, 4, 3})) cout << x << ' ';
    cout << " (expected -1 -1 -1)\n";

    for (auto [c, k] : runs("aaabccdd")) cout << c << k << ' ';
    cout << " (expected a3 b1 c2 d2)\n";

    LogLine a = parseLog("3:start:15");
    LogLine b = parseLog("0:end:7");
    cout << a.id << ' ' << a.type << ' ' << a.time << " | " << b.id << ' ' << b.type << ' ' << b.time
         << "  (expected 3 start 15 | 0 end 7)\n";
    return 0;
}
