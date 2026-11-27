class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        const int maxFactor = 1500;

        vector<int> factorCount(maxFactor + 1, 0);
        for (const auto& item : items) {
            factorCount[item[0]]++;
        }

        // bonusByFactor[f]: free copies granted by buying an item whose factor is f.
        vector<int> bonusByFactor(maxFactor + 1, -1);
        for (const auto& item : items) {
            int factor = item[0];
            if (bonusByFactor[factor] != -1) {
                continue;
            }

            int count = 0;
            for (int multiple = factor; multiple <= maxFactor; multiple += factor) {
                count += factorCount[multiple];
            }
            bonusByFactor[factor] = count - 1;
        }

        int cheapestPrice = items[0][1];
        for (const auto& item : items) {
            cheapestPrice = min(cheapestPrice, item[1]);
        }

        // dp[spent] = the most copies the first copy of each chosen item yields
        // (1 bought copy plus all free copies), spending exactly 'spent'.
        // Every further copy is bought from the cheapest item, so the money
        // left over buys (budget - spent) / cheapestPrice more copies.
        const int impossible = -1e9;
        vector<int> dp(budget + 1, impossible);
        dp[0] = 0;

        for (const auto& item : items) {
            int price = item[1];
            int firstCopyValue = 1 + bonusByFactor[item[0]];

            for (int spent = budget - price; spent >= 0; spent--) {
                if (dp[spent] != impossible) {
                    dp[spent + price] = max(dp[spent + price], dp[spent] + firstCopyValue);
                }
            }
        }

        int answer = 0;
        for (int spent = 0; spent <= budget; spent++) {
            if (dp[spent] != impossible) {
                answer = max(answer, dp[spent] + (budget - spent) / cheapestPrice);
            }
        }
        return answer;
    }
};
