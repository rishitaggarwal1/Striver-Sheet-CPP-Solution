// Apply Discount Every n Orders (LeetCode, Medium)
// https://leetcode.com/problems/apply-discount-every-n-orders/
// My accepted solution · 2026-11-30

class Cashier {
public:
    int n;
    int temp;
    int d;
    unordered_map<int,int> m;
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->temp = n;
        this->d = discount;
        for(int i=0;i<products.size();i++)
        {
            m[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        double ans=0.0;
        for(int i=0;i<product.size(); i++)
        {
            ans += m[product[i]] * amount[i];
        }
        temp--;
        if(temp==0)
        {
            temp = n;
            double dis = (100.0-d)/100.0;
            ans = ans*dis;
        }
        return ans;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */
