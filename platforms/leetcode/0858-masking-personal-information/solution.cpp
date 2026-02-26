class Solution {
public:
    string maskPII(string s) {
        // Check if email
        if (s.find('@') != string::npos) {
            // Convert to lowercase
            for (char &c : s) {
                c = tolower(c);
            }
            // Find '@'
            int at = s.find('@');
            // Mask: first char + "*****" + last char before '@' + domain
            return s.substr(0, 1) + "*****" + s.substr(at - 1);
        }
        
        // Otherwise, phone number
        string digits;
        for (char c : s) {
            if (isdigit(c))
                digits.push_back(c);
        }
        int n = digits.size();
        string suffix = "***-***-" + digits.substr(n - 4);
        
        if (n == 10) {
            return suffix;
        } else {
            // Country code has n - 10 digits
            return "+" + string(n - 10, '*') + "-" + suffix;
        }
    }
};
