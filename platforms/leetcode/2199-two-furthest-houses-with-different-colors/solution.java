class Solution {
    public int maxDistance(int[] colors) {

        int len = colors.length;
        int left = -1;
        int rigth = -1;

        for (int i = 0; i < len; i++) {
            if (colors[i] != colors[len - 1]) {
                rigth = len - 1 - i;
                break;
            }
        }

        for (int i = len - 1; i > 0; i--) {
            if (colors[i] != colors[0]) {
                left = i;
                break;
            }
        }
        return left > rigth ? left : rigth;
    }
}
