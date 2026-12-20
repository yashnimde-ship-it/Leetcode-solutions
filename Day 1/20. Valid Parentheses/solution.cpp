class Solution {
public:
    bool isValid(string s) {
        stack<char> st;                     // open brackets still waiting
        for (char c : s) {
            if (c == '(' || c == '{' || c == '[') {
                st.push(c);                 // opening bracket: wait for its partner
            } else {
                if (st.empty()) {           // closing bracket with nothing open
                    return false;
                }
                char top = st.top();
                if ((c == ')' && top != '(') ||
                    (c == '}' && top != '{') ||
                    (c == ']' && top != '[')) {
                    return false;           // wrong kind of bracket
                }
                st.pop();                   // matched pair, remove it
            }
        }
        return st.empty();                  // valid only if nothing is left open
    }
};
