class Solution {
public:
    int climbStairs(int n) {
        int a = 1, b = 1;          // ways to reach step 0 and step 1
        for (int i = 2; i <= n; i++) {
            int c = a + b;         // ways(i) = ways(i - 2) + ways(i - 1)
            a = b;                 // slide the window one step up
            b = c;
        }
        return b;                  // ways to reach step n
    }
};
