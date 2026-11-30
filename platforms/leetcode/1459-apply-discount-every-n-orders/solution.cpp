class Cashier {
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;

        for (int i = 0; i < (int)products.size(); i++) {
            price[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        double total = 0;

        for (int i = 0; i < (int)product.size(); i++) {
            total += price[product[i]] * amount[i];
        }

        customerCount++;

        if (customerCount % n == 0) {
            total *= (100.0 - discount) / 100.0;
        }

        return total;
    }

private:
    int n;
    int discount;
    int customerCount = 0;
    int price[201] = {};
};
