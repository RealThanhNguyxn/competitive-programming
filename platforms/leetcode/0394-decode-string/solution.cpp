class Solution {
public:
    string decodeString(string s) {
        int idx = 0;
        return decode(s, idx);
    }

private:
    string decode(const string& s, int &i) {
        string result;

        while (i < s.size() && s[i] != ']') {

            // If digit: parse the full number
            if (isdigit(s[i])) {
                int num = 0;
                while (i < s.size() && isdigit(s[i])) {
                    num = num * 10 + (s[i] - '0');
                    i++;
                }

                // eat the '['
                i++; // skip '['  

                // recursively decode the substring
                string decoded = decode(s, i);

                // now skip the ']'
                i++;

                // append decoded repeated num times
                while (num-- > 0) {
                    result += decoded;
                }
            } else {
                // regular character
                result += s[i];
                i++;
            }
        }

        return result;
    }
};
