class FenwickTree {
    vector<int> tree;
public:
    FenwickTree(int n) : tree(n + 1, 0) {}
    void update(int i, int delta) {
        for (; i < tree.size(); i += i & -i)
            tree[i] += delta;
    }
    int query(int i) {
        int s = 0;
        for (; i > 0; i -= i & -i)
            s += tree[i];
        return s;
    }
};

class NumArray {
private:
    vector<int> nums;
    FenwickTree fenw;
public:
    NumArray(vector<int>& arr) : nums(arr), fenw(arr.size()) {
        for (int i = 0; i < arr.size(); i++)
            fenw.update(i + 1, arr[i]);
    }
    
    void update(int index, int val) {
        int delta = val - nums[index];
        nums[index] = val;
        fenw.update(index + 1, delta);
    }
    
    int sumRange(int left, int right) {
        return fenw.query(right + 1) - fenw.query(left);
    }
};
