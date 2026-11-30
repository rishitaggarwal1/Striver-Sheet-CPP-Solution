# Apply Discount Every n Orders

**LeetCode** · **Medium** · [Open the problem](https://leetcode.com/problems/apply-discount-every-n-orders/) · ✅ Solved in C++

**Contents:** [Problem](#problem) · [Hints](#hints) · [My solution](#my-solution) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
There is a supermarket that is frequented by many customers. The products sold at the supermarket are represented as two parallel integer arrays products and prices, where the i^th product has an ID of products[i] and a price of prices[i].

When a customer is paying, their bill is represented as two parallel integer arrays product and amount, where the j^th product they purchased has an ID of product[j], and amount[j] is how much of the product they bought. Their subtotal is calculated as the sum of each amount[j] * (price of the j^th product).

The supermarket decided to have a sale. Every n^th customer paying for their groceries will be given a percentage discount. The discount amount is given by discount, where they will be given discount percent off their subtotal. More formally, if their subtotal is bill, then they would actually pay bill * ((100 - discount) / 100).

Implement the Cashier class:

- Cashier(int n, int discount, int[] products, int[] prices) Initializes the object with n, the discount, and the products and their prices.

- double getBill(int[] product, int[] amount) Returns the final total of the bill with the discount applied (if any). Answers within 10^-5 of the actual value will be accepted.

Example 1:

Input
["Cashier","getBill","getBill","getBill","getBill","getBill","getBill","getBill"]
[[3,50,[1,2,3,4,5,6,7],[100,200,300,400,300,200,100]],[[1,2],[1,2]],[[3,7],[10,10]],[[1,2,3,4,5,6,7],[1,1,1,1,1,1,1]],[[4],[10]],[[7,3],[10,10]],[[7,5,3,1,6,4,2],[10,10,10,9,9,9,7]],[[2,3,5],[5,3,2]]]
Output
[null,500.0,4000.0,800.0,4000.0,4000.0,7350.0,2500.0]
Explanation
Cashier cashier = new Cashier(3,50,[1,2,3,4,5,6,7],[100,200,300,400,300,200,100]);
cashier.getBill([1,2],[1,2]);                        // return 500.0. 1^st customer, no discount.
                                                     // bill = 1 * 100 + 2 * 200 = 500.
cashier.getBill([3,7],[10,10]);                      // return 4000.0. 2^nd customer, no discount.
                                                     // bill = 10 * 300 + 10 * 100 = 4000.
cashier.getBill([1,2,3,4,5,6,7],[1,1,1,1,1,1,1]);    // return 800.0. 3^rd customer, 50% discount.
                                                     // Original bill = 1600
                                                     // Actual bill = 1600 * ((100 - 50) / 100) = 800.
cashier.getBill([4],[10]);                           // return 4000.0. 4^th customer, no discount.
cashier.getBill([7,3],[10,10]);                      // return 4000.0. 5^th customer, no discount.
cashier.getBill([7,5,3,1,6,4,2],[10,10,10,9,9,9,7]); // return 7350.0. 6^th customer, 50% discount.
                                                     // Original bill = 14700, but with
                                                     // Actual bill = 14700 * ((100 - 50) / 100) = 7350.
cashier.getBill([2,3,5],[5,3,2]);                    // return 2500.0.  7^th customer, no discount.

Constraints:

- 1 <= n <= 10^4

- 0 <= discount <= 100

- 1 <= products.length <= 200

- prices.length == products.length

- 1 <= products[i] <= 200

- 1 <= prices[i] <= 1000

- The elements in products are unique.

- 1 <= product.length <= products.length

- amount.length == product.length

- product[j] exists in products.

- 1 <= amount[j] <= 1000

- The elements of product are unique.

- At most 1000 calls will be made to getBill.

- Answers within 10^-5 of the actual value will be accepted.
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

You are building a cash register that remembers how many customers it has served. For each customer, add up quantity times unit price for every item they bought, and if this customer's position in line is a multiple of `n`, take `discount` percent off the total.

</details>

<details>
<summary>Hint 2 · Observation</summary>

The bill gives product IDs, not positions in the catalog, so you must find each product's price from its ID. Also, whether a discount applies depends only on how many customers came before, not on what they bought.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

There are at most 1000 calls, each with up to 200 items, and at most 200 catalog products. Even scanning the whole catalog for every item is only about 40 million steps, which is borderline but survivable. Looking up each price in constant time makes each call cost only as much as the bill's length, which is clearly comfortable.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is a design or simulation problem that uses a hash map (or a direct-index array) for lookups. A persistent counter tracks the periodic discount.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

Build the ID-to-price lookup once in the constructor so every bill reuses it. Then increment a customer counter on each call and apply the discount exactly when `count % n == 0`.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Store a map (or an array of size 201) from product ID to price, along with `n` and `discount`. Also keep an integer `count` of customers served so far; it persists across calls and can be reset to 0 whenever it reaches `n`.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Constructor: save `n` and `discount`, and fill the map with `products[i] -> prices[i]`.
getBill: increase `count` by 1.
Sum `amount[j] * price[product[j]]` over all items into `total`.
If `count` equals `n` (or `count % n == 0`), multiply `total` by `(100 - discount) / 100`, and reset `count` if you are using the reset style.
Return `total` as a double.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest step is the discount: compute it in floating point, for example `total * (100 - discount) / 100.0`, so integer division does not truncate the result. Handle `n = 1`, where every customer gets the discount, and `discount = 0` or `100`, which should return the full bill or 0. The largest subtotal is 200 * 1000 * 1000 = 2*10^8, which fits in a 32-bit int. Each call takes `O(k)` time for `k` items, the constructor takes `O(P)`, and space is `O(P)`.

</details>

## My solution

| Language | Runtime | Memory | Tests passed | Attempts | Hints used | Accepted on |
| --- | --- | --- | --- | --- | --- | --- |
| C++ |   |   |   | 1 | 0 of 8 | 2026-11-30 |

```cpp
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
```

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| operations = ["Cashier","getBill","getBill","getBill"]<br>values = [[2,10,[1,2],[50,30]],[[1],[2]],[[1,2],[1,1]],[[2],[3]]] | [null,100.0,72.0,90.0] | Every 2nd customer gets 10% off. |
| operations = ["Cashier","getBill","getBill","getBill","getBill"]<br>values = [[4,25,[5,9,3],[10,20,40]],[[5],[1]],[[9],[1]],[[3],[1]],[[5,9,3],[1,1,1]]] | [null,10.0,20.0,40.0,52.5] | Discount applies only on the 4th call. |
| operations = ["Cashier","getBill","getBill","getBill"]<br>values = [[1,20,[7],[15]],[[7],[3]],[[7],[1]],[[7],[10]]] | [null,36.0,12.0,120.0] | Every customer discounted when n is 1. |
| operations = ["Cashier","getBill","getBill","getBill","getBill","getBill","getBill"]<br>values = [[3,33,[1,2],[100,7]],[[1],[1]],[[2],[1]],[[1,2],[1,1]],[[2],[2]],[[1],[2]],[[2,1],[3,1]]] | [null,100.0,7.0,71.69,14.0,200.0,81.07] | Non-integer discounted results across two discount cycles. |
| operations = ["Cashier","getBill","getBill"]<br>values = [[2,75,[10,20,30],[8,12,4]],[[30,10],[5,2]],[[20,30,10],[1,2,3]]] | [null,36.0,11.0] | Unordered product IDs mapped to prices, 75% off on second call. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Full discount | operations = ["Cashier","getBill","getBill"]<br>values = [[1,100,[1],[1000]],[[1],[1000]],[[1],[5]]] | [null,0.0,0.0] | 100% off yields zero. |
| Zero discount | operations = ["Cashier","getBill","getBill"]<br>values = [[1,0,[1],[1]],[[1],[1]],[[1],[1]]] | [null,1.0,1.0] | Discounted customers pay full price. |
| Max n | operations = ["Cashier","getBill","getBill"]<br>values = [[10000,50,[1,2],[3,4]],[[1],[1]],[[2],[1]]] | [null,3.0,4.0] | Discount never reached. |
| Max values | operations = ["Cashier","getBill"]<br>values = [[1,1,[200],[1000]],[[200],[1000]]] | [null,990000.0] | Price and amount at 1000 with max product ID. |
| Repeating cycle | operations = ["Cashier","getBill","getBill","getBill","getBill"]<br>values = [[2,50,[1],[1]],[[1],[1]],[[1],[1]],[[1],[1]],[[1],[1]]] | [null,1.0,0.5,1.0,0.5] | Discount alternates every 2 calls. |
| Tiny result | operations = ["Cashier","getBill"]<br>values = [[1,99,[1],[1]],[[1],[1]]] | [null,0.01] | Precision with 99% off a bill of 1. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
