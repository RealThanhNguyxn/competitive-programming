int longestNiceSubarray(int* nums, int n) {
    int len=0,max=0,bit=0;
    for(int i=0;i<n;i++)
    {
        while((bit&nums[i])!=0)
        {
            bit^=nums[len];
            len++;
        }
        bit|=nums[i];
        int s=i-len+1;
        if(s>max)
        {
            max=s;
        }
    }
    return max;
}
