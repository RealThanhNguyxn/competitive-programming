class Solution {
public:
    int eatenApples(vector<int>& apples, vector<int>& days) {
        int n = apples.size();
        using P = pair<int,int>; // (expiration day, count)

        // Min-heap: sort by expiration day
        priority_queue<P, vector<P>, greater<P>> pq;

        int eaten = 0;
        int day = 0;

        while (day < n || !pq.empty()) {
            // Add today's apples
            if (day < n && apples[day] > 0) {
                // expiration = day + days[day]
                pq.emplace(day + days[day], apples[day]);
            }

            // Remove rotten apples (expired ≤ current day)
            while (!pq.empty() && pq.top().first <= day) {
                pq.pop();
            }

            // Eat one apple from the earliest expiration batch
            if (!pq.empty()) {
                auto [exp, cnt] = pq.top();
                pq.pop();

                // Eat one apple
                eaten++;

                // Put back if more apples remain
                if (cnt > 1) {
                    pq.emplace(exp, cnt - 1);
                }
            }
            day++;
        }

        return eaten;
    }
};
