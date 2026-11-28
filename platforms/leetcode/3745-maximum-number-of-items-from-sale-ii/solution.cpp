class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        long long cheapestPrice = items[0][1];
        for (const auto& item : items) {
            cheapestPrice = min(cheapestPrice, (long long)item[1]);
        }

        vector<int> factorCount(n + 1, 0);
        for (const auto& item : items) {
            factorCount[item[0]]++;
        }

        // multipleCount[f] = number of items whose factor is a multiple of f.
        vector<int> multipleCount(n + 1, 0);
        for (int factor = 1; factor <= n; factor++) {
            for (int multiple = factor; multiple <= n; multiple += factor) {
                multipleCount[factor] += factorCount[multiple];
            }
        }

        // Each item contributes one "doubled" slot per free copy it can earn:
        // buying such a copy yields the copy itself plus one free copy.
        // A doubled copy of price p is only worth buying when p < 2 * cheapestPrice,
        // because the same money would otherwise buy p / cheapestPrice single copies.
        vector<pair<long long, long long>> slots;
        for (const auto& item : items) {
            long long price = item[1];
            if (price >= 2 * cheapestPrice) {
                continue;
            }

            long long freeCopies = (long long)multipleCount[item[0]] - 1;
            if (freeCopies > 0) {
                slots.emplace_back(price, freeCopies);
            }
        }
        sort(slots.begin(), slots.end());

        // Take the cheapest doubled slots first; each one never reduces the total.
        long long remaining = budget;
        long long doubledCopies = 0;
        for (const auto& slot : slots) {
            long long price = slot.first;
            long long available = slot.second;
            long long take = min(available, remaining / price);

            doubledCopies += take;
            remaining -= take * price;

            if (remaining < price) {
                break;
            }
        }

        // Spend whatever is left on the cheapest item: one copy each, no free copies.
        long long answer = 2 * doubledCopies + remaining / cheapestPrice;
        return (int)answer;
    }
};
