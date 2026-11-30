#include <bits/stdc++.h>
using namespace std;

int main(){
 ios::sync_with_stdio(false);
 cin.tie(nullptr);
 int n; long long s;
 cin>>n>>s;
 vector<long long>a(n);
 for(int i=0;i<n;i++)cin>>a[i];
 long long ans=0,sum=0;
 int r=0;
 for(int l=0;l<n;l++){
   while(r<n && sum<s){ sum+=a[r]; r++; }
   if(sum<s) break;
   ans += (long long)(n - r + 1);
   sum -= a[l];
 }
 cout<<ans<<"\n";
}
