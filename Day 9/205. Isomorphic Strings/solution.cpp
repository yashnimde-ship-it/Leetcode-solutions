class Solution {
public:
    bool isIsomorphic(string s, string t) {
        int lastS[256] = {}, lastT[256] = {};  // last position (+1) each char was seen, 0 = never
        for (int i = 0, n = s.size(); i < n; ++i) {
            unsigned char a = s[i], b = t[i];  // unsigned so the index is never negative
            if (lastS[a] != lastT[b]) return false;  // the pair's histories differ
            lastS[a] = lastT[b] = i + 1;       // both seen together here
        }
        return true;
    }
};
