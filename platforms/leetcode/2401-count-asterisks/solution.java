class Solution {
    public int countAsterisks(String s) {
        int ans = 0, n = 0;
        for(char ch:s.toCharArray()){
            if(n%2==0 && ch=='*') ans++;
            else if(ch=='|') n++;
        }
        return ans;
    }
}
