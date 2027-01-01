// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int lo = 1, hi = n;                     // the answer is somewhere in [lo, hi]
        while (lo < hi) {                       // stop when the window is one version
            int mid = lo + (hi - lo) / 2;       // middle, written so it can't overflow int
            if (isBadVersion(mid)) hi = mid;    // mid is bad: the first bad is mid or earlier
            else lo = mid + 1;                  // mid is good: the first bad is after mid
        }
        return lo;                              // lo == hi: the first bad version
    }
};
