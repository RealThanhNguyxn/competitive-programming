int min(int a, int b)
{
    return (a > b) ? b : a;
    //returns minimum of two numbers
}
int minFlipsMonoIncr(char * s){
    int ans=0;
    int ones=0;

    for(int i = 0; i<strlen(s);i++)
    {
        if(s[i]=='1')
            ones++;
        else
            ans=min(ones,ans+1);
    }
    return ans;
}
