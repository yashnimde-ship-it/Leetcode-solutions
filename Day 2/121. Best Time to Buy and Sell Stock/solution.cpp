class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int minPrice = INT_MAX;  // cheapest buy price seen so far
        int best = 0;            // best profit so far (0 = don't trade)
        for (int price : prices) {
            if (price < minPrice) minPrice = price;               // better day to buy
            else if (price - minPrice > best) best = price - minPrice;  // better day to sell
        }
        return best;
    }
};
