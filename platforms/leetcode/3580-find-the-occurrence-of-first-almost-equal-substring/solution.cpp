class Solution {
    public:
    int minStartingIndex(string s, string pattern) {
    int n = (int)s.size();
    int m = (int)pattern.size();
    if (m > n) {
    return -1;
    }
    vector<int> prefixMatch = computeZ(pattern + '#' + s);
    string reversedPattern = pattern;
    reverse(reversedPattern.begin(), reversedPattern.end());
    string reversedText = s;
    reverse(reversedText.begin(), reversedText.end());
    vector<int> suffixMatch = computeZ(reversedPattern + '#' + reversedText);
    for (int i = 0; i + m <= n; ++i) {
    int fromStart = prefixMatch[m + 1 + i];
    int end = i + m - 1;
    int fromEnd = suffixMatch[m + 1 + (n - 1 - end)];
    if (fromStart + fromEnd >= m - 1) {
    return i;
    }
    }
    return -1;
    }
    private:
    vector<int> computeZ(const string& text) {
    int size = (int)text.size();
    vector<int> z(size, 0);
    int left = 0;
    int right = 0;
    for (int i = 1; i < size; ++i) {
    if (i <= right) {
    z[i] = min(right - i + 1, z[i - left]);
    }
    while (i + z[i] < size && text[z[i]] == text[i + z[i]]) {
    ++z[i];
    }
    if (i + z[i] - 1 > right) {
    left = i;
    right = i + z[i] - 1;
    }
    }
    return z;
    }
    };
