class Solution {
public:
    int missingNumber(vector<int>& nums) {
        int n = (int)nums.size();
        int expected = n * (n + 1) / 2;  // sum of 0..n (n <= 10^4, fits in int)
        int actual = 0;
        for (int x : nums) actual += x;  // sum of what we have
        return expected - actual;        // the gap is the missing number
    }
};
