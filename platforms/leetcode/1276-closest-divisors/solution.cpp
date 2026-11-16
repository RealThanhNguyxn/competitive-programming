class Solution {
    public:
    vector<int> closestDivisors(int num) {
    vector<int> best;
    int bestDifference = INT_MAX;
    for (int target : {num + 1, num + 2}) {
    int root = int(sqrt(target));
    while ((long long)(root + 1) * (root + 1) <= target) {
    ++root;
    }
    while ((long long)root * root > target) {
    --root;
    }
    for (int divisor = root; divisor > 0; --divisor) {
    if (target % divisor == 0) {
    int other = target / divisor;
    if (other - divisor < bestDifference) {
    bestDifference = other - divisor;
    best = {divisor, other};
    }
    break;
    }
    }
    }
    return best;
    }
    };
