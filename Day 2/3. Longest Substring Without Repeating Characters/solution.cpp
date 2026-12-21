class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int lastSeen[128] = {0};  // lastSeen[c] = (last index of c) + 1, 0 = not seen
        int best = 0, start = 0;  // window is s[start..i]
        for (int i = 0; i < (int)s.size(); i++) {
            unsigned char c = s[i];
            if (lastSeen[c] > start) start = lastSeen[c];  // jump past the old copy
            lastSeen[c] = i + 1;                           // record this position
            if (i - start + 1 > best) best = i - start + 1;  // window length
        }
        return best;
    }
};
