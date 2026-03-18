// Ép trình biên dịch tối ưu hóa tốc độ cực đại và cuộn vòng lặp
#pragma GCC optimize("O3,unroll-loops")
// Ép CPU dùng tập lệnh AVX2 (tính toán song song phần cứng)
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

// Tắt đồng bộ I/O của C++ để lấy luồng I/O của C (nhanh nhất)
static const int _ = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    return 0;
}();

class Solution {
public:
    int countSubmatrices(vector<vector<int>>& grid, int k) {
        int ans = 0;
        int cols = grid[0].size();
        
        // CÚ CHỐT HẠ: Cấp phát mảng tĩnh trên Stack, kích thước theo constraint (<= 1000)
        // Bỏ qua hoàn toàn độ trễ của việc cấp phát Heap (vector)
        int dp[1005] = {0}; 

        for (const auto& row : grid) {
            int row_sum = 0;
            // Ép thành con trỏ thuần C để đọc tốc độ cao nhất
            const int* row_ptr = row.data(); 
            
            for (int j = 0; j < cols; ++j) {
                row_sum += row_ptr[j];
                dp[j] += row_sum;
                
                if (dp[j] <= k) {
                    ans++;
                } else {
                    cols = j; // Cắt tỉa (Pruning) tuyệt đối
                    break;    // Vượt k thì dừng hàng này
                }
            }
            // Nếu ngay cột đầu tiên đã vượt k, dừng duyệt toàn bộ phần còn lại của ma trận
            if (cols == 0) break;
        }
        
        return ans;
    }
};
