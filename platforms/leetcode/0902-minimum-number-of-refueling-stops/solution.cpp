class Solution
{
public:
    int minRefuelStops(int target,
                       int startFuel,
                       vector<vector<int>>& stations)
    {
        priority_queue<int> passedFuels;

        int currentFuel = startFuel;
        int stops = 0;

        for (const auto& station : stations)
        {
            int position = station[0];
            int fuel = station[1];

            while (currentFuel < position)
            {
                if (passedFuels.empty())
                {
                    return -1;
                }

                currentFuel += passedFuels.top();
                passedFuels.pop();
                ++stops;
            }

            passedFuels.push(fuel);
        }

        while (currentFuel < target)
        {
            if (passedFuels.empty())
            {
                return -1;
            }

            currentFuel += passedFuels.top();
            passedFuels.pop();
            ++stops;
        }

        return stops;
    }
};
