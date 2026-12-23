class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = (int)temperatures.size();
        vector<int> ans(n, 0);                 // ans[i] = days to wait (0 = never)
        for (int i = n - 2; i >= 0; i--) {     // go from right to left
            int j = i + 1;                     // start with tomorrow
            while (j < n && temperatures[j] <= temperatures[i]) {
                if (ans[j] == 0) { j = n; break; } // nothing warmer after j: give up
                j += ans[j];                   // jump straight to j's next warmer day
            }
            if (j < n) ans[i] = j - i;         // found a warmer day
        }
        return ans;
    }
};
