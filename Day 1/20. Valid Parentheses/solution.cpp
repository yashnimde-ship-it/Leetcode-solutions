class Solution {
public:
    bool isValid(string s) {
        if (s.size() % 2 != 0) return false;    // odd length can never match
        string st;                              // string used as a fast stack
        st.reserve(s.size());
        for (char c : s) {
            if (c == '(') st.push_back(')');    // push the closer we expect
            else if (c == '{') st.push_back('}');
            else if (c == '[') st.push_back(']');
            else {
                if (st.empty() || st.back() != c) return false;
                st.pop_back();
            }
        }
        return st.empty();
    }
};
