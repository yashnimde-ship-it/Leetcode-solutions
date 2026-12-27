class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        if (nums.empty()) return 0;          // no numbers, no streak
        sort(nums.begin(), nums.end());      // in place: neighbours in value become neighbours in the array
        int best = 1, run = 1;
        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i] == nums[i - 1]) continue;              // duplicate: streak neither grows nor breaks
            if (nums[i] == nums[i - 1] + 1) run++;              // next number in the chain
            else run = 1;                                       // gap: start a new streak
            best = max(best, run);
        }
        return best;
    }
};
