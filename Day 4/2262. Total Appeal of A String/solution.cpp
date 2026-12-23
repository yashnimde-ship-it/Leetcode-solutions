class Solution {
public:
    long long appealSum(string s) {
        int last[26];                          // last index where each letter appeared
        fill(last, last + 26, -1);             // -1 = not seen yet
        int n = (int)s.size();
        long long total = 0;
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            // s[i] is the first copy of its letter in substrings that start in (last[c], i]
            // and end anywhere in [i, n-1]
            total += (long long)(i - last[c]) * (n - i);
            last[c] = i;
        }
        return total;
    }
};
