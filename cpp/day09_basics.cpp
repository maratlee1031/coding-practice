// Day 9 - C++ syntax practice: count arrays of 26, comparing vectors, deque
// In the cpp folder:
//   g++ -std=c++17 -Wall -Wextra -g day09_basics.cpp -o day09; if ($?) { ./day09 }
#include <deque>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Exercise 1: do a and b use exactly the same letters the same number of times?
//             Only 'a'..'z'.  "listen", "silent" -> true    "aab", "abb" -> false
bool sameLetters(const string& a, const string& b) {
    vector<int> ca(26, 0), cb(26, 0);
    // TODO: ca[ch - 'a']++ for every ch in a, the same for b, then compare with ==
    for (char ch : a) ca[ch - 'a']++;
    for (char ch : b) cb[ch - 'a']++;
    return ca == cb;
}

// Exercise 2 (firmware filter): average of the last k samples, once k samples exist.
//             {10, 20, 30, 40}, k = 2 -> {15, 25, 35}
vector<double> movingAverage(const vector<int>& samples, int k) {
    vector<double> out;
    deque<int> last;   // the last k samples
    int sum = 0;
    // TODO: push_back the new sample and add it to sum;
    //       if (int)last.size() > k, subtract last.front() and pop_front();
    //       if (int)last.size() == k, out.push_back((double)sum / k)
    for (int s : samples) {
        last.push_back(s);
        sum += s;
        if ((int)last.size() > k) {
            sum -= last.front();
            last.pop_front();
        }
        if ((int)last.size() == k) {
            out.push_back((double)sum / k);
        }
    }
    return out;
}

// Exercise 3 (monotonic deque): the minimum of every window of size k.
//             {4, 2, 5, 1, 3}, k = 2 -> {2, 2, 1, 1}
//             Same idea as LeetCode 239, but for the minimum.
vector<int> windowMin(const vector<int>& nums, int k) {
    vector<int> out;
    deque<int> dq;     // indexes; their values go UP from front to back
    // TODO: while dq is not empty and nums[dq.back()] >= nums[right], pop_back();
    //       push_back(right); if dq.front() <= right - k, pop_front();
    //       if right >= k - 1, out.push_back(nums[dq.front()])
    for (int right = 0; right < (int)nums.size(); right++) {
        while (!dq.empty() && nums[dq.back()] >= nums[right]) {
            dq.pop_back();
        }
        dq.push_back(right);
        if (dq.front() <= right - k) {
            dq.pop_front();
        }
        if (right >= k - 1) {
            out.push_back(nums[dq.front()]);
        }
    }
    return out;
}

void print(const vector<double>& v) {
    for (double x : v) cout << x << ' ';
}
void print(const vector<int>& v) {
    for (int x : v) cout << x << ' ';
}

int main() {
    cout << boolalpha;
    cout << sameLetters("listen", "silent") << ' ' << sameLetters("aab", "abb") << ' '
         << sameLetters("abc", "abcd") << "  (expected true false false)\n";
    print(movingAverage({10, 20, 30, 40}, 2));
    cout << " (expected 15 25 35)\n";
    print(movingAverage({1, 2, 4}, 3));
    cout << " (expected 2.33333)\n";
    print(windowMin({4, 2, 5, 1, 3}, 2));
    cout << " (expected 2 2 1 1)\n";
    print(windowMin({3, 1, 2}, 1));
    cout << " (expected 3 1 2)\n";
    return 0;
}
