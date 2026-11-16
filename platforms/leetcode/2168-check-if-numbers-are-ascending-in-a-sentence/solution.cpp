class Solution {
    public:
    bool areNumbersAscending(string s) {
    int previous = 0;
    int i = 0;
    int n = (int)s.size();
    while (i < n) {
    if (isdigit(s[i])) {
    int current = 0;
    while (i < n && isdigit(s[i])) {
    current = current * 10 + (s[i] - '0');
    ++i;
    }
    if (current <= previous) {
    return false;
    }
    previous = current;
    } else {
    ++i;
    }
    }
    return true;
    }
    };
