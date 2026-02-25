class Solution {
public:
    bool isReachable(int targetX, int targetY) {
        // gcd 2 ki power mein honi chaiye
        return popcount(1u*gcd(targetX,targetY)) == 1;
    }
};
