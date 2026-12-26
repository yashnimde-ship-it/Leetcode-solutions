class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ans = 0;                  // XOR of nothing is 0
        for (int x : nums) ans ^= x;  // pairs cancel out (a ^ a = 0), the lonely number stays
        return ans;
    }
};
