int passThePillow(int n, int time) {
    int i=0,j=0,t=0;
    int c=1;
    while(t!=time)
    {
        
        if(c%2!=0)
        {
            i++;
        }
        else
        {
            i--;
        }

        if(i==n-1)
        {
            c=2;
        }
        if(i==0)
        {
            c=1;
        }
        t++;
    }
    return i+1;
}
