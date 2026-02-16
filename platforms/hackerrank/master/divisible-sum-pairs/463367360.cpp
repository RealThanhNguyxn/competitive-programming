#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
        cin.tie(nullptr);
        
            int n, k;
                cin >> n >> k;
                    vector<long long> freq(k, 0);
                    
                        long long ans = 0;
                            for (int i = 0; i < n; i++) {
                                    long long x;
                                            cin >> x;
                                                    int r = (int)((x % k + k) % k);
                                                            int need = (k - r) % k;
                                                                    ans += freq[need];
                                                                            freq[r]++;
                                                                                }
                                                                                
                                                                                    cout << ans << "\n";
                                                                                        return 0;
                                                                                        }
