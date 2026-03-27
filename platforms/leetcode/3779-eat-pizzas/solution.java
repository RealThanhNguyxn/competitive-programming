import java.util.Arrays;

class Solution {
    public long maxWeight(int[] pizzas) {
        int length = pizzas.length;
        
        // Sort pizzas in ascending order to easily pick heaviest ones
        Arrays.sort(pizzas);
        
        long weight = 0;
        int days = length / 4; // Total number of days
        int oddDays = days / 2 + days % 2; // Number of odd-numbered days
        int evenDays = days - oddDays; // Remaining are even-numbered days

        // Select heaviest pizzas for odd days
        for (int i = 0; i < oddDays; i++) {
            weight += pizzas[length - i - 1];
        }

        // Select second-heaviest pizzas for even days
        for (int j = 0; j < evenDays; j++) {
            weight += pizzas[length - oddDays - 2 - j * 2];
        }

        return weight;
    }
}
