class Solution {
    public:
    int halveArray(vector<int>& nums) {
    sort(nums.begin(), nums.end(), greater<int>());
    double total = 0;
    for (int x : nums) {
    total += x;
    }
    double target = total / 2.0;
    double reduced = 0;
    queue<double> halves;
    int index = 0;
    int operations = 0;
    while (reduced < target) {
    double largest;
    if (index < (int)nums.size() && (halves.empty() || nums[index] >= halves.front())) {
    largest = nums[index];
    ++index;
    } else {
    largest = halves.front();
    halves.pop();
    }
    double half = largest / 2.0;
    reduced += half;
    halves.push(half);
    ++operations;
    }
    return operations;
    }
    };
