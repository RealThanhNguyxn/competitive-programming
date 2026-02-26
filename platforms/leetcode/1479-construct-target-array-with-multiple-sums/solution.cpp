class Solution {
public:
    bool isPossible(vector<int>& target) {
        long long sum = 0;
        priority_queue<long long> pq;
        
        for (int x : target) {
            sum += x;
            pq.push(x);
        }
        
        // Work backwards until all elements become 1
        while (true) {
            long long mx = pq.top(); pq.pop();
            long long rest = sum - mx;
            
            // If the largest is 1 or the rest is 1, it's possible
            if (mx == 1 || rest == 1) {
                return true;
            }

            // If invalid (cannot reduce) then false
            if (rest == 0 || mx <= rest) {
                return false;
            }
            
            long long prev = mx % rest;
            
            // If prev becomes 0 or doesn't change, impossible
            if (prev == 0) {
                return false;
            }

            // Update and push back
            sum = rest + prev;
            pq.push(prev);
        }
        
        return true;
    }
};
