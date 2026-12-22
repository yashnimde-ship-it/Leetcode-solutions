class Solution {
public:
    int search(vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size() - 1;   // search window [lo, hi]
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;        // middle, written this way to avoid overflow
            if (nums[mid] == target) return mid; // found it
            if (nums[mid] < target) lo = mid + 1; // target is in the right half
            else hi = mid - 1;                    // target is in the left half
        }
        return -1;                                // window became empty: not present
    }
};
