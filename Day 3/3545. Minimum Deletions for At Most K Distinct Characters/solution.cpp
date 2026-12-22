class Solution {
public:
    int minDeletion(string s, int k) {
        int cnt[26] = {};                 // how many times each letter appears
        for (char c : s) cnt[c - 'a']++;
        sort(cnt, cnt + 26, greater<int>());   // biggest counts first
        int del = 0;
        for (int i = k; i < 26; i++) del += cnt[i];   // delete every letter beyond the k biggest
        return del;
    }
};
