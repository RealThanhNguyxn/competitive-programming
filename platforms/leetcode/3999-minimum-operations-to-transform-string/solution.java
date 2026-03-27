class Solution {
    public int minOperations(String s) {
        int[]freq = new int[26];
        for(int i=0;i<s.length();i++){
            freq[s.charAt(i)-'a']++;
        }

        int res = 0;
        boolean flag = false;

        for(int i=1;i<26;i++){
            if(freq[i] > 0){
                res = i;
                break;
            }
        }

        return res!= 0 ? 26 - res : 0;

    }
}
