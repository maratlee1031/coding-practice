// Week 1 review - 4 new C++ problems on this week's patterns.
// In this folder:
//   g++ -std=c++17 -O2 -Wall -Wextra review.cpp -o review; if ($?) { ./review }
// Each problem has a normal test and a speed test with 200,000 numbers.
#include <algorithm>
#include <chrono>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;

// 1. Return the size of the largest group of words that are anagrams of each other.
//    {"eat", "tea", "tan", "ate", "nat", "bat"} -> 3   ("eat", "tea", "ate")
//    {"a"} -> 1
//    Goal: about O(n * k log k), k = length of a word.
int largestAnagramGroup(const vector<string>& words) {
    unordered_map<string, int> counts;
    int best = 0;
    for (const string& w : words) {
        string key = w;
        sort(key.begin(), key.end());
        best = max(best, ++counts[key]);
    }
    return best;
}

// 2. Return the (at most) two most frequent values, most frequent first.
//    When two values have the same count, the smaller value comes first.
//    {4, 1, 4, 2, 2, 4, 1} -> {4, 1}     (4 three times; 1 and 2 twice, 1 is smaller)
//    {7} -> {7}
//    Goal: O(n log n) or better.
vector<int> topTwo(const vector<int>& nums) {
    unordered_map<int, int> counts;
    for (int x : nums) {
        counts[x]++;
    }
    vector<pair<int, int>> items;
    items.reserve(counts.size());
    for (const auto& kv : counts) {
        items.push_back({kv.first, kv.second});
    }
    sort(items.begin(), items.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
    vector<int> ans;
    for (int i = 0; i < (int)items.size() && i < 2; i++) {
        ans.push_back(items[i].first);
    }
    return ans;
}

// 3. a and b are sorted and not empty. Pick one number from each.
//    Return the smallest possible |a[i] + b[j] - target|.
//    a = {1, 4, 9}, b = {2, 6, 10}, target = 12 -> 1   (1 + 10 = 11 or 9 + 2 = 11)
//    Goal: O(n + m). Start i at the front of a and j at the back of b.
int closestPairSum(const vector<int>& a, const vector<int>& b, int target) {
    int i = 0;
    int j = (int)b.size() - 1;
    int best = INT_MAX;
    while (i < (int)a.size() && j >= 0) {
        int sum = a[i] + b[j];
        best = min(best, abs(sum - target));
        if (sum == target) {
            return 0;
        } else if (sum < target) {
            i++;
        } else {
            j--;
        }
    }
    return best;
}

// 4. Rearrange nums in place, in one pass, into three parts:
//      nums[0 .. lt)   <  pivot
//      nums[lt .. gt)  == pivot
//      nums[gt .. n)   >  pivot
//    Return {lt, gt}. The order inside each part does not matter.
//    {5, 1, 5, 8, 2, 9, 5}, pivot 5 -> e.g. {2, 1, 5, 5, 5, 9, 8}, returns {2, 5}
//    Goal: O(n), O(1) extra space (Sort Colors with "<, ==, >" instead of 0, 1, 2).
pair<int, int> threeWay(vector<int>& nums, int pivot) {
    int lt = 0;
    int i = 0;
    int gt = (int)nums.size();
    while (i < gt) {
        if (nums[i] < pivot) {
            swap(nums[lt++], nums[i++]);
        } else if (nums[i] > pivot) {
            swap(nums[i], nums[--gt]);
        } else {
            i++;
        }
    }
    return {lt, gt};
}

// ---------------- tests: do not change ----------------
int bruteAnagram(const vector<string>& w) {
    int best = 0;
    for (const string& x : w) {
        string sx = x;
        sort(sx.begin(), sx.end());
        int c = 0;
        for (const string& y : w) {
            string sy = y;
            sort(sy.begin(), sy.end());
            if (sx == sy) c++;
        }
        best = max(best, c);
    }
    return best;
}

vector<int> bruteTopTwo(const vector<int>& nums) {
    map<int, int> cnt;
    for (int x : nums) cnt[x]++;
    vector<int> out;
    for (int round = 0; round < 2; round++) {
        int bestV = 0, bestC = 0;
        for (auto& kv : cnt) {
            bool used = find(out.begin(), out.end(), kv.first) != out.end();
            if (!used && kv.second > bestC) { bestV = kv.first; bestC = kv.second; }
        }
        if (bestC > 0) out.push_back(bestV);
    }
    return out;
}

int bruteClosest(const vector<int>& a, const vector<int>& b, int t) {
    int best = INT_MAX;
    for (int x : a)
        for (int y : b) best = min(best, abs(x + y - t));
    return best;
}

bool checkThreeWay(vector<int> nums, int pivot) {
    vector<int> orig = nums;
    pair<int, int> r = threeWay(nums, pivot);
    int lt = r.first, gt = r.second, n = nums.size();
    if (lt < 0 || lt > gt || gt > n) return false;
    for (int i = 0; i < n; i++) {
        if (i < lt && !(nums[i] < pivot)) return false;
        if (i >= lt && i < gt && nums[i] != pivot) return false;
        if (i >= gt && !(nums[i] > pivot)) return false;
    }
    sort(orig.begin(), orig.end());
    sort(nums.begin(), nums.end());
    return orig == nums;   // same numbers, only moved around
}

template <class F>
void speed(const string& name, F f) {
    auto start = chrono::steady_clock::now();
    bool ok = f();
    double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - start).count();
    if (!ok) cout << "[FAIL] " << name << " speed: wrong answer on the big input\n";
    else if (ms > 1000) cout << "[SLOW] " << name << " speed: " << (int)ms << " ms (limit 1000 ms)\n";
    else cout << "[PASS] " << name << " speed: " << (int)ms << " ms\n";
}

int main() {
    mt19937 rng(7);
    auto R = [&](int lo, int hi) { return lo + (int)(rng() % (unsigned)(hi - lo + 1)); };

    // 1
    bool ok = largestAnagramGroup({"eat", "tea", "tan", "ate", "nat", "bat"}) == 3
              && largestAnagramGroup({"a"}) == 1;
    for (int it = 0; it < 300 && ok; it++) {
        vector<string> w(R(1, 8));
        for (string& s : w) {
            int len = R(1, 3);
            for (int k = 0; k < len; k++) s += char('a' + R(0, 2));
        }
        ok = largestAnagramGroup(w) == bruteAnagram(w);
    }
    cout << (ok ? "[PASS]" : "[FAIL]") << " 1 largestAnagramGroup\n";
    if (ok) speed("1 largestAnagramGroup", [&] {
        vector<string> w(200000);
        for (int i = 0; i < 200000; i++) w[i] = string(1 + i % 100, 'z') + (i % 2 ? "listen" : "silent");
        return largestAnagramGroup(w) == 2000;
    });

    // 2
    ok = topTwo({4, 1, 4, 2, 2, 4, 1}) == vector<int>{4, 1} && topTwo({7}) == vector<int>{7};
    for (int it = 0; it < 300 && ok; it++) {
        vector<int> a(R(1, 12));
        for (int& x : a) x = R(-3, 4);
        ok = topTwo(a) == bruteTopTwo(a);
    }
    cout << (ok ? "[PASS]" : "[FAIL]") << " 2 topTwo\n";
    if (ok) speed("2 topTwo", [&] {
        vector<int> a(200000);
        for (int i = 0; i < 200000; i++) a[i] = i % 50000;
        a[0] = 7;
        a[1] = 7;
        return topTwo(a) == vector<int>{7, 2};
    });

    // 3
    ok = closestPairSum({1, 4, 9}, {2, 6, 10}, 12) == 1 && closestPairSum({5}, {5}, 10) == 0;
    for (int it = 0; it < 300 && ok; it++) {
        vector<int> a(R(1, 8)), b(R(1, 8));
        for (int& x : a) x = R(-20, 20);
        for (int& x : b) x = R(-20, 20);
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        int t = R(-30, 30);
        ok = closestPairSum(a, b, t) == bruteClosest(a, b, t);
    }
    cout << (ok ? "[PASS]" : "[FAIL]") << " 3 closestPairSum\n";
    if (ok) speed("3 closestPairSum", [&] {
        vector<int> a(200000), b(200000);
        for (int i = 0; i < 200000; i++) { a[i] = 2 * i; b[i] = 2 * i; }
        return closestPairSum(a, b, 400001) == 1;
    });

    // 4
    ok = checkThreeWay({5, 1, 5, 8, 2, 9, 5}, 5) && checkThreeWay({}, 3) && checkThreeWay({1, 1}, 1);
    {
        vector<int> e = {5, 1, 5, 8, 2, 9, 5};
        ok = ok && threeWay(e, 5) == make_pair(2, 5);
    }
    for (int it = 0; it < 300 && ok; it++) {
        vector<int> a(R(0, 12));
        for (int& x : a) x = R(0, 4);
        ok = checkThreeWay(a, R(0, 4));
    }
    cout << (ok ? "[PASS]" : "[FAIL]") << " 4 threeWay\n";
    if (ok) speed("4 threeWay", [&] {
        vector<int> a(200000);
        for (int i = 0; i < 200000; i++) a[i] = (i * 7919) % 1000;
        return checkThreeWay(a, 500);
    });
    return 0;
}
