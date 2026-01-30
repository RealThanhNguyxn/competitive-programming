class Solution {
public:
    int totalMoney(int n) {
        
        int temp = n;
        int s = 1;
        int st = s ;
        int money = 0;
        int cnt = 1;

        while(temp--)
        {
             
             money += s;
             s++;
             if(cnt == 7)
             {
                 st++;
                 s = st;
                 cnt = 0;
             }
             cnt++;

        }

        return money;
    }
};
