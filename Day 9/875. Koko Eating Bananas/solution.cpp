class Solution {
public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int lo = 1, hi = *max_element(piles.begin(), piles.end());  // answer lies in [1, biggest pile]
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;     // try this speed
            long long hours = 0;              // can pass 2^31, so long long
            for (int p : piles) {
                hours += (p - 1) / mid + 1;   // ceil(p / mid) without overflow
                if (hours > h) break;         // already too slow, stop counting
            }
            if (hours <= h) hi = mid;         // fast enough: try slower
            else lo = mid + 1;                // too slow: must go faster
        }
        return lo;
    }
};
