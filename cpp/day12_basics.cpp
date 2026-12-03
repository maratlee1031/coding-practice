// Day 12 - C++ syntax practice: string / vector as a stack, std::stack, getline split
// In the cpp folder:
//   g++ -std=c++17 -Wall -Wextra -g day12_basics.cpp -o day12; if ($?) { ./day12 }
#include <iostream>
#include <sstream>
#include <stack>
#include <string>
#include <vector>
using namespace std;

// Exercise 1: are the brackets ( ) [ ] { } balanced?
//             "{[()]}" -> true    "([)]" -> false    "((" -> false    "" -> true
//             Push every opening bracket. On a closing bracket, the top must be its partner.
bool balanced(const string& s) {
    stack<char> st;
    // TODO: for each c in s ...
    //       opening: st.push(c)
    //       closing: if st.empty() return false; check st.top(); st.pop()
    //       at the end: return st.empty()
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else {
            if (st.empty()) return false;
            char top = st.top();
            if ((c == ')' && top != '(') ||
                (c == ']' && top != '[') ||
                (c == '}' && top != '{')) {
                return false;
            }
            st.pop();
        }
    }
    return st.empty();
}

// Exercise 2: split a string at every sep, keeping empty pieces.
//             splitBy("/a//b/", '/') -> ["", "a", "", "b"]
vector<string> splitBy(const string& s, char sep) {
    vector<string> out;
    // TODO: stringstream ss(s); string part;
    //       while (getline(ss, part, sep)) out.push_back(part);
    stringstream ss(s);
    string part;
    while (getline(ss, part, sep)) {
        out.push_back(part);
    }
    return out;
}

// Exercise 3: '#' is the backspace key. What is left on the screen?
//             "ab#c##d" -> "d"    "###x" -> "x"   (backspace on an empty screen does nothing)
//             Use the string out itself as the stack: push_back / pop_back.
string typed(const string& keys) {
    string out;
    // TODO
    for (char c : keys) {
        if (c == '#') {
            if (!out.empty()) {
                out.pop_back();
            }
        } else {
            out.push_back(c);
        }
    }
    return out;
}

int main() {
    cout << boolalpha;
    cout << balanced("{[()]}") << ' ' << balanced("([)]") << ' ' << balanced("((") << ' '
         << balanced("") << ' ' << balanced(")(") << "  (expected true false false true false)\n";
    for (const string& p : splitBy("/a//b/", '/')) cout << '[' << p << ']';
    cout << "  (expected [][a][][b])\n";
    for (const string& p : splitBy("x,y", ',')) cout << '[' << p << ']';
    cout << "  (expected [x][y])\n";
    cout << typed("ab#c##d") << ' ' << typed("###x") << ' ' << typed("hello") << "  (expected d x hello)\n";
    return 0;
}
