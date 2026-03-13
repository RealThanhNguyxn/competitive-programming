class Solution {
    public int minElements(int[] nums, int limit, int goal){
        long sum = 0;

        for (int x : nums) sum += x;

        if(sum == goal)return 0;

        long target = Math.abs(goal - sum);

        return (int)((target + limit - 1) / limit);
    }
}
