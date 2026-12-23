class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size();     // answer is somewhere in [lo, hi]
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;      // middle, overflow-safe
            if (nums[mid] < target) lo = mid + 1; // mid is too small: answer is to the right
            else hi = mid;                     // mid could be the answer: keep it
        }
        return lo;                             // first index with nums[i] >= target
    }
};
