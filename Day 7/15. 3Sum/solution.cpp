class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());                         // sort in place: enables two pointers and duplicate skipping
        int n = nums.size();
        vector<vector<int>> ans;
        for (int i = 0; i < n - 2; i++) {
            if (nums[i] > 0) break;                             // smallest number positive: no sum can be 0
            if (i > 0 && nums[i] == nums[i - 1]) continue;      // same first number as before: same triplets
            if (nums[i] + nums[i + 1] + nums[i + 2] > 0) break; // even the smallest triplet is too big
            if (nums[i] + nums[n - 2] + nums[n - 1] < 0) continue; // even the biggest triplet is too small
            int lo = i + 1, hi = n - 1;
            while (lo < hi) {
                int sum = nums[i] + nums[lo] + nums[hi];
                if (sum < 0) lo++;                              // need bigger: move left pointer right
                else if (sum > 0) hi--;                         // need smaller: move right pointer left
                else {
                    ans.push_back({nums[i], nums[lo], nums[hi]});
                    while (lo < hi && nums[lo] == nums[lo + 1]) lo++; // skip repeats of the middle number
                    while (lo < hi && nums[hi] == nums[hi - 1]) hi--; // skip repeats of the last number
                    lo++;
                    hi--;
                }
            }
        }
        return ans;
    }
};
