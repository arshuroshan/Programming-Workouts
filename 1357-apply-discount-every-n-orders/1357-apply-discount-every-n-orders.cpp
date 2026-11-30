
class Cashier {
private:
    int frequency;
    int discountRate;
    int customerCount;
    vector<int> priceList;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        frequency = n;
        discountRate = discount;
        customerCount = 0;
        priceList.resize(201, 0);

        for (int i = 0; i < products.size(); ++i) {
            priceList[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        double total = 0;

        for (int i = 0; i < product.size(); ++i) {
            total += priceList[product[i]] * amount[i];
        }

        customerCount = (customerCount + 1) % frequency;

        if (customerCount == 0) {
            total *= (100.0 - discountRate) / 100.0;
        }

        return total;
    }
};
