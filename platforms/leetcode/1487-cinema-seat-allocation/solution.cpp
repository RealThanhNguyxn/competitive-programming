#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maxNumberOfFamilies(int n, vector<vector<int>>& reservedSeats) {
        // Sort to group reservations by row for O(1) space and high cache efficiency
        sort(reservedSeats.begin(), reservedSeats.end());
        
        int max_families = 2 * n;
        int m = reservedSeats.size();
        int i = 0;
        
        // Bitmask representations for the required seat blocks
        const int LEFT = 60;   // Seats 2,3,4,5
        const int MIDDLE = 240; // Seats 4,5,6,7
        const int RIGHT = 960;  // Seats 6,7,8,9
        
        while (i < m) {
            int row = reservedSeats[i][0];
            int mask = 0;
            
            // Build the bitmask for the current row
            while (i < m && reservedSeats[i][0] == row) {
                int seat = reservedSeats[i][1];
                mask |= (1 << seat);
                i++;
            }
            
            // Deduct the 2 families we initially assumed for this row
            max_families -= 2;
            
            // Add back the families we can actually fit based on the bitmask
            if ((mask & LEFT) == 0 && (mask & RIGHT) == 0) {
                // Both Left and Right blocks are free
                max_families += 2;
            } else if ((mask & LEFT) == 0 || (mask & RIGHT) == 0 || (mask & MIDDLE) == 0) {
                // At least one of the blocks (Left, Right, or Middle) is free
                max_families += 1;
            }
        }
        
        return max_families;
    }
};
