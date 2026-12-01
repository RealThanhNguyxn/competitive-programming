#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

void kaprekarNumbers(int p, int q) {
    bool found = false;
        for (long long n = p; n <= q; n++) {
                long long sq = n * n;
                        string s = to_string(sq);
                                int d = (int)to_string(n).size();
                                        string r = s.substr(s.size() - d);
                                                string l = s.size() > (size_t)d ? s.substr(0, s.size() - d) : "0";
                                                        long long sum = stoll(l) + stoll(r);
                                                                if (sum == n) {
                                                                            if (found) cout << " ";
                                                                                        cout << n;
                                                                                                    found = true;
                                                                                                            }
                                                                                                                }
                                                                                                                    if (!found) cout << "INVALID RANGE";
                                                                                                                    }
                                                                                                                    
                                                                                                                    int main()
                                                                                                                    {
                                                                                                                        string p_temp;
                                                                                                                            getline(cin, p_temp);
                                                                                                                            
                                                                                                                                int p = stoi(ltrim(rtrim(p_temp)));
                                                                                                                                
                                                                                                                                    string q_temp;
                                                                                                                                        getline(cin, q_temp);
                                                                                                                                        
                                                                                                                                            int q = stoi(ltrim(rtrim(q_temp)));
                                                                                                                                            
                                                                                                                                                kaprekarNumbers(p, q);
                                                                                                                                                
                                                                                                                                                    return 0;
                                                                                                                                                    }
                                                                                                                                                    
                                                                                                                                                    string ltrim(const string &str) {
                                                                                                                                                        string s(str);
                                                                                                                                                        
                                                                                                                                                            s.erase(
                                                                                                                                                                    s.begin(),
                                                                                                                                                                            find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
                                                                                                                                                                                );
                                                                                                                                                                                
                                                                                                                                                                                    return s;
                                                                                                                                                                                    }
                                                                                                                                                                                    
                                                                                                                                                                                    string rtrim(const string &str) {
                                                                                                                                                                                        string s(str);
                                                                                                                                                                                        
                                                                                                                                                                                            s.erase(
                                                                                                                                                                                                    find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
                                                                                                                                                                                                            s.end()
                                                                                                                                                                                                                );
                                                                                                                                                                                                                
                                                                                                                                                                                                                    return s;
                                                                                                                                                                                                                    }
                                                                                                                                                                                                                    
