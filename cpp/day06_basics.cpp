// Day 6 - C++ syntax practice: pointers vs references, helpers with ranges
// In the cpp folder:
//   g++ -std=c++17 -Wall -Wextra -g day06_basics.cpp -o day06; if ($?) { ./day06 }
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Exercise 1: the same swap written two ways.
void swapPtr(int* a, int* b) {
    // TODO: use *a and *b
    int temp = *a;
    *a = *b;
    *b = temp;
}    
    


void swapRef(int& a, int& b) {
    // TODO: use a and b directly (they ARE the caller's variables)
    int temp = a;
    a = b;
    b = temp;
}

// Exercise 2: is s[left..right] (both ends included) a palindrome?
//             ("xabbay", 1, 4) -> true     ("abc", 0, 2) -> false
bool isPalinRange(const string& s, int left, int right) {
    // TODO: two ends
    while (left < right) {
        if (s[left] != s[right]) {
            return false;
        }
        left++;
        right--;
    }
    return true;
}

// Exercise 3: count how many values are > limit, walking with a pointer.
//             int* p = v.data() points at v[0]; v.data() + v.size() is one past the end.
int countAbove(const vector<int>& v, int limit) {
    int count = 0;
    // TODO: for (const int* p = v.data(); p < v.data() + v.size(); p++)
    for(const int* p = v.data(); p < v.data() + v.size(); p++) {
        if (*p > limit) {
            count++;
        }
    }
    return count;
}
    

int main() {
    int x = 1, y = 2;
    swapPtr(&x, &y);
    cout << x << ' ' << y << "  (expected 2 1)\n";
    swapRef(x, y);
    cout << x << ' ' << y << "  (expected 1 2)\n";
    cout << isPalinRange("xabbay", 1, 4) << ' ' << isPalinRange("abc", 0, 2)
         << "  (expected 1 0)\n";
    cout << countAbove({5, 12, 7, 30, 1}, 6) << "  (expected 3)\n";
    return 0;
}
