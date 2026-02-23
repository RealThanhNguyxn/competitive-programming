class Solution {
    public int minTimeToType(String word) {
        char current = 'a';
        int time = 0;

        for (char ch : word.toCharArray()) {

            int diff = Math.abs(current - ch);

            time += Math.min(diff, 26 - diff);
            current = ch;
            time++;
        }

        return time;
    }
}
