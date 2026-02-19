#include <bits/stdc++.h>
#define Code ios_base::sync_with_stdio(0);
#define by cin.tie(0);
#define Bhanu cout.tie(0);
#define ll long long
#define pii pair<int,int>
#define PQ priority_queue<int>
#define PQG priority_queue<int,vector<int>,greater<int>>
#define pll pair<long long,long long>
#define F first
#define S second
#define pb push_back
#define mod 1000000007
#define inf 1e18
using namespace std;

class Solution {
public:

    bool f(ll num,ll k,int x){
        ll counter = (1 << x);
        ll t = num; ll ans = 0;
        ll ind = (1 << (x-1));
        num++;
        while(t >= ind){
            if(num >= counter){
                ans += ((num/counter) * (counter/2));
                ll temp = num % counter;
                if(temp > counter/2) ans += (temp - counter/2);
            }
            else{
                if(num > counter/2){
                    ans += (num - counter/2);
                }
            }

            for(int i=0; i<x; i++){
                counter <<= 1; ind <<= 1;
            }
        }
        return ans <= k;
    }

    long long findMaximumNumber(long long k, int x) {
        Code by Bhanu
        ll low = 0, high = 1e16;
        ll ans = -1;
        while(low <= high){
            ll mid = low + (high - low)/2;
            if(f(mid,k,x)){
                low = mid + 1;
                ans = mid;
            }
            else{
                high = mid - 1;
            }
        }
        return ans;
    }
};
