class Solution {
public:
    int findMinFibonacciNumbers(int k) {
        if(k==3 || k==2 || k==1) return 1;
        vector<long long> fib;
        fib.push_back(1);
        fib.push_back(1);
        while (true) {
            long long next = fib[fib.size() - 1] + fib[fib.size() - 2];
            if (next > k) break;
            fib.push_back(next);
        }
        int count=0;
        int i=fib.size()-1;
        while(k>0){
            if(fib[i]<=k){
                k-=fib[i];
                count++;
            }
            else i--;
        }
        return count;
    }
};
