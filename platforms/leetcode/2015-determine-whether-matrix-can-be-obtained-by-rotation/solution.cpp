#include <vector>

using namespace std;

class Solution {
public:
    bool findRotation(vector<vector<int>>& mat, vector<vector<int>>& target) {
        int n = mat.size();
        
        // 4 cờ đại diện cho khả năng ma trận có thể xoay 0, 90, 180, 270 độ
        bool c0 = true, c90 = true, c180 = true, c270 = true;
        
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                // Chỉ kiểm tra nếu hướng xoay đó vẫn còn khả năng đúng
                if (c0 && mat[i][j] != target[i][j]) 
                    c0 = false;
                
                if (c90 && mat[i][j] != target[j][n - 1 - i]) 
                    c90 = false;
                
                if (c180 && mat[i][j] != target[n - 1 - i][n - 1 - j]) 
                    c180 = false;
                
                if (c270 && mat[i][j] != target[n - 1 - j][i]) 
                    c270 = false;
                
                // Early exit: Nếu cả 4 trường hợp đều đã sai, dừng ngay lập tức
                if (!c0 && !c90 && !c180 && !c270) {
                    return false;
                }
            }
        }
        
        // Trả về true nếu ít nhất 1 hướng xoay vẫn đúng đến cuối cùng
        return c0 || c90 || c180 || c270;
    }
};
