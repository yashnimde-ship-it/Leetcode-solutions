class Solution {
public:
    bool isValid(const string& s) {
        if (s.size() % 2 != 0) return false;    // odd length can never match
        string st;                              // string used as a small stack
        for (char c : s) {
            if (c == '(') st.push_back(')');    // push the closer we expect
            else if (c == '{') st.push_back('}');
            else if (c == '[') st.push_back(']');
            else {
                if (st.empty() || st.back() != c) return false;
                st.pop_back();
                continue;
            }
            if (st.size() > s.size() / 2) return false;  // too many open to ever close
        }
        return st.empty();
    }
};
