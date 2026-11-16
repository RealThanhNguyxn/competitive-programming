class Bitset {
public:
Bitset(int size) {
    bits = string(size, '0');
    totalSize = size;
    ones = 0;
    flipped = false;
    }

    void fix(int idx) {
        if (getBit(idx) == 0) {
            bits[idx] = flipped ? '0' : '1';
            ones++;
        }
    }

    void unfix(int idx) {
        if (getBit(idx) == 1) {
            bits[idx] = flipped ? '1' : '0';
            ones--;
        }
    }

    void flip() {
        flipped = !flipped;
        ones = totalSize - ones;
    }

    bool all() { return ones == totalSize; }

    bool one() { return ones > 0; }

    int count() { return ones; }

    string toString() {
        string result = bits;

        if (flipped) {
            for (char& bit : result) {
                bit = (bit == '0') ? '1' : '0';
            }
        }

        return result;
    }

private:
    string bits;
    int totalSize;
    int ones;
    bool flipped;

    int getBit(int idx) {
        int raw = bits[idx] - '0';
        return flipped ? 1 - raw : raw;
    }
};

/**
 * Your Bitset object will be instantiated and called as such:
 * Bitset* obj = new Bitset(size);
 * obj->fix(idx);
 * obj->unfix(idx);
 * obj->flip();
 * bool param_4 = obj->all();
 * bool param_5 = obj->one();
 * int param_6 = obj->count();
 * string param_7 = obj->toString();
 */
