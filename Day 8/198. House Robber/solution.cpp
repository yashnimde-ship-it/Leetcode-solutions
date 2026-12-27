class Solution {
public:
    int rob(vector<int>& nums) {
        int prev2 = 0, prev1 = 0;  // best total up to two houses back, and up to the last house
        for (int x : nums) {
            int cur = max(prev1, prev2 + x);  // skip this house, or rob it on top of prev2
            prev2 = prev1;                    // slide the window one house forward
            prev1 = cur;
        }
        return prev1;
    }
};
