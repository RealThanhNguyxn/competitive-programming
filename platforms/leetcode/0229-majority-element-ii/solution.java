class Solution {
    public List<Integer> majorityElement(int[] nums) {
        List<Integer> ans = new ArrayList<>();
        int n = nums.length;
        
        // Potential candidates and their vote counts
        int c1 = 0, c2 = 1; // Initialize differently to handle cases like [0,0,0]
        int v1 = 0, v2 = 0;

        // Step 1: Boyer-Moore Voting Algorithm (Extended)
        for (int num : nums) {
            if (num == c1) {
                v1++;
            } else if (num == c2) {
                v2++;
            } else if (v1 == 0) {
                c1 = num;
                v1 = 1;
            } else if (v2 == 0) {
                c2 = num;
                v2 = 1;
            } else {
                v1--;
                v2--;
            }
        }

        // Step 2: Verification phase
        v1 = 0;
        v2 = 0;
        for (int num : nums) {
            if (num == c1) v1++;
            else if (num == c2) v2++;
        }

        if (v1 > n / 3) ans.add(c1);
        if (v2 > n / 3) ans.add(c2);

        return ans;
    }
}
