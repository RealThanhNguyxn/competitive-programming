class ProductOfNumbers {
public:
    ProductOfNumbers() {
        prefixProducts.reserve(40001);
        prefixProducts.push_back(1);
    }

    void add(int num) {
        if (num == 0) {
            prefixProducts.clear();
            prefixProducts.push_back(1);
            return;
        }

        prefixProducts.push_back(prefixProducts.back() * num);
    }

    int getProduct(int k) {
        if (k >= static_cast<int>(prefixProducts.size())) {
            return 0;
        }

        int lastIndex = static_cast<int>(prefixProducts.size()) - 1;
        return prefixProducts[lastIndex] / prefixProducts[lastIndex - k];
    }

private:
    vector<int> prefixProducts;
};
