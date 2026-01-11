#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    stack<char> st;
    queue<char> q;

public:
    void pushCharacter(char ch) {
        st.push(ch);
    }

    void enqueueCharacter(char ch) {
        q.push(ch);
    }

    char popCharacter() {
        char c = st.top();
        st.pop();
        return c;
    }

    char dequeueCharacter() {
        char c = q.front();
        q.pop();
        return c;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    Solution obj;

    for (char c : s) {
        obj.pushCharacter(c);
        obj.enqueueCharacter(c);
    }

    bool isPalindrome = true;
    for (int i = 0; i < (int)s.size() / 2; i++) {
        if (obj.popCharacter() != obj.dequeueCharacter()) {
            isPalindrome = false;
            break;
        }
    }

    cout << "The word, " << s << ", is " << (isPalindrome ? "a palindrome." : "not a palindrome.") << "\n";
    return 0;
}
