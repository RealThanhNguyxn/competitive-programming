class Solution {
public:
static bool comp(pair<int,int> &a,pair<int,int>&b){
    double x= double(a.first)/double(a.second); // damage/time_req_to_kill 
    double y = double(b.first)/double(b.second);// damage/time_req_to_kill 
   return x>y;
}
    long long minDamage(int power, vector<int>& damage, vector<int>& health) {
        vector<pair<int,int>> vp;
         long long int totaldamage=0;
        long long int ans=0;
        for(auto it: damage) totaldamage += it; // calculate total damage
        for(int i=0;i<damage.size();i++){
            int time; // time required to kill ith enemy
            if(health[i]%power==0) time= health[i]/power;
            else time= health[i]/power+1;
            vp.push_back({damage[i],time});
        }
        sort(vp.begin(),vp.end(), comp); // sort using comparator funciton
        for(auto it: vp){
            ans+= it.second * totaldamage;
            totaldamage-= it.first;
        }
        return ans;
    }
};
