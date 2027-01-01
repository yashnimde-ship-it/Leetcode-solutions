class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int best = nums[0];                     // best sum found so far (at least one number)
        int cur = 0;                            // best sum of a subarray ending at the current number
        for (int x : nums) {
            cur = max(cur + x, x);              // extend the running subarray, or start fresh at x
            best = max(best, cur);              // remember the best ending anywhere
        }
        return best;
    }
};
