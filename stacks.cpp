#include <iostream>
#include <stack>
#include <string>
using namespace std;

// 1. Check balanced parentheses: (), {}, []
bool isBalanced(const string& s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '{' || c == '[') {
            st.push(c);
        } else if (c == ')' || c == '}' || c == ']') {
            if (st.empty()) return false; // closing without opening
            char top = st.top();
            st.pop();
            if ((c == ')' && top != '(') ||
                (c == '}' && top != '{') ||
                (c == ']' && top != '[')) {
                return false;
            }
        }
    }
    return st.empty(); // true only if no unclosed brackets remain
}

// 2. Reverse a string using a stack
string reverseString(const string& input) {
    stack<char> st;
    for (char c : input) st.push(c);

    string res;
    while (!st.empty()) {
        res += st.top();
        st.pop();
    }
    return res;
}

int main() {
    cout << "((())) balanced? " << (isBalanced("((()))") ? "Yes" : "No") << "\n";
    cout << "(() balanced? "    << (isBalanced("(()") ? "Yes" : "No") << "\n";
    cout << "Reverse 'Hello': " << reverseString("Hello") << "\n";
    return 0;
}