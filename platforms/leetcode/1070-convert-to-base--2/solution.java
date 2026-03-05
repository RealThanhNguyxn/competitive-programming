class Solution {
    public String baseNeg2(int n) {
        StringBuilder res = new StringBuilder();
        while(n != 0){
            res.append(n & 1);
            n = -(n >> 1);  // Because Base is -2. When base is +2 we directly write "n = n >> 1" but when base is -2 we have to consider that. so we write, "n = -(n >> 1)".
        }
        return (res.length() > 0) ? res.reverse().toString() : "0";
    }
}
