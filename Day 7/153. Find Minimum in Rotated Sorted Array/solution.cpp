class Solution {
public:
    int findMin(vector<int>& nums) {
        int lo = 0, hi = nums.size() - 1;
        while (lo < hi) {                    // stop when one candidate is left
            int mid = lo + (hi - lo) / 2;    // middle, written so it can't overflow
            if (nums[mid] > nums[hi])
                lo = mid + 1;                // mid is in the left (higher) part: minimum is to the right
            else
                hi = mid;                    // mid is in the right (lower) part: mid could be the minimum
        }
        return nums[lo];
    }
};
