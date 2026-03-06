class Solution {
public:
    // Thêm 'const' và '&' để tránh copy chuỗi, tiết kiệm tối đa RAM
    bool checkOnesSegment(const string& s) { 
        return s.find("01") == string::npos;
    }
};
