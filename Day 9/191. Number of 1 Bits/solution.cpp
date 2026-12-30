class Solution {
public:
    int hammingWeight(int n) {
        int count = 0;
        while (n) {
            n &= n - 1;  // clears the lowest 1 bit
            ++count;     // one loop per 1 bit
        }
        return count;
    }
};
