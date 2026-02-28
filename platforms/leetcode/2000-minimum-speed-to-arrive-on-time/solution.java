class Solution {
    private boolean getHour(double hr, int nums[], int k)
    {
        double time=0;
        for(int i=0;i<nums.length;i++)
        {
            if(i==nums.length-1)
            time+=(double)nums[i]/k;
            else
            time+=Math.ceil((double)nums[i]/k);
        }
        return time<=hr;

    }
    public int minSpeedOnTime(int[] dist, double hour) {
        if (hour <= dist.length - 1) return -1;
        
        int low=1, high=10_000_000;
        while(low<=high)
        {
            int mid=low+(high-low)/2;
            if(getHour(hour, dist, mid))
            {
                high=mid-1;
            }
            else
            low=mid+1;
        }
        return low;
    }
}
