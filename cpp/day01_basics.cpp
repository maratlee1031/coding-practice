// Day 1 — C++ 刷題語法練習（題目本身在 LeetCode 上寫，這裡只練語法）
// 編譯執行（VS Code 終端機）：
//   g++ -std=c++17 -Wall -Wextra -g day01_basics.cpp -o day01; ./day01
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

// 練習 1：回傳 nums 所有元素的總和（用 range-based for）
int sumAll(const vector<int>& nums) {
    int total = 0;
    // TODO
    for(int num : nums) {
        total += num;
    }
    return total;
}

// 練習 2：回傳字串裡出現次數最多的小寫字母（用 int cnt[26]）
char mostFrequent(const string& s) {
    int cnt[26] = {0};
    // TODO
    for(char c : s) {
        if(c >= 'a' && c <= 'z') {
            cnt[c - 'a']++;
        }
    }
    int maxFreq = 0;
    char mostFrequentChar = 'a';
    for(int i = 0; i < 26; i++) {
        if(cnt[i] > maxFreq) {
            maxFreq = cnt[i];
            mostFrequentChar = 'a' + i;
        }
    }
    return mostFrequentChar;
}

// 練習 3：回傳 nums 裡「只出現一次」的元素個數（用 unordered_map<int, int> 計數）
int countUnique(const vector<int>& nums) {
    unordered_map<int, int> freq;
    // TODO
    for(int num : nums) {
        freq[num]++;
    }
    int uniqueCount = 0;
    for(auto& p : freq){
        if(p.second == 1) {
            uniqueCount++;
        }
    }
    return uniqueCount;
}

int main() {
    cout << sumAll({1, 2, 3, 4}) << "  (should be 10)\n";
    cout << mostFrequent("hello world") << "  (should be l)\n";
    cout << countUnique({1, 2, 2, 3, 3, 3, 4}) << "  (should be 2)\n";
    return 0;
}
