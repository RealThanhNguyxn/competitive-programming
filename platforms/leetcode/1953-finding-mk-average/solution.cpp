class MKAverage {
    public:
    MKAverage(int m, int k) {
    windowSize = m;
    trim = k;
    countTree.assign(100002, 0);
    sumTree.assign(100002, 0);
    }
    void addElement(int num) {
    stream.push(num);
    windowSum += num;
    ++totalAdded;
    addCount(num, 1);
    addSum(num, num);
    if (int(stream.size()) > windowSize) {
    int oldest = stream.front();
    stream.pop();
    windowSum -= oldest;
    addCount(oldest, -1);
    addSum(oldest, -oldest);
    }
    }
    int calculateMKAverage() {
    if (totalAdded < windowSize) {
    return -1;
    }
    long long smallest = sumOfSmallest(trim);
    long long smallestWithoutLargest = sumOfSmallest(windowSize - trim);
    long long largest = windowSum - smallestWithoutLargest;
    long long middle = windowSum - smallest - largest;
    return int(middle / (windowSize - 2 * trim));
    }
    private:
    int windowSize;
    int trim;
    int totalAdded = 0;
    long long windowSum = 0;
    queue<int> stream;
    vector<int> countTree;
    vector<long long> sumTree;
    void addCount(int index, int delta) {
    for (; index < int(countTree.size()); index += index & -index) {
    countTree[index] += delta;
    }
    }
    void addSum(int index, long long delta) {
    for (; index < int(sumTree.size()); index += index & -index) {
    sumTree[index] += delta;
    }
    }
    int prefixCount(int index) {
    int total = 0;
    for (; index > 0; index -= index & -index) {
    total += countTree[index];
    }
    return total;
    }
    long long prefixSum(int index) {
    long long total = 0;
    for (; index > 0; index -= index & -index) {
    total += sumTree[index];
    }
    return total;
    }
    int findKth(int target) {
    int index = 0;
    int step = 1;
    while (step < int(countTree.size())) {
    step <<= 1;
    }
    for (; step > 0; step >>= 1) {
    int next = index + step;
    if (next < int(countTree.size()) && countTree[next] < target) {
    target -= countTree[next];
    index = next;
    }
    }
    return index + 1;
    }
    long long sumOfSmallest(int target) {
    if (target <= 0) {
    return 0;
    }
    int value = findKth(target);
    long long countBefore = prefixCount(value - 1);
    long long sumBefore = prefixSum(value - 1);
    return sumBefore + (target - countBefore) * value;
    }
    };
