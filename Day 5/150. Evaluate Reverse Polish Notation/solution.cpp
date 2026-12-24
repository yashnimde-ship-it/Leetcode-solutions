class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        vector<int> st;                              // vector used as a stack
        st.reserve(tokens.size() / 2 + 1);           // the stack never holds more than this
        for (const string& t : tokens) {
            if (t.size() == 1 && !isdigit(t[0])) {   // "+", "-", "*" or "/"
                int b = st.back();                   // right operand is on top
                st.pop_back();
                int& a = st.back();                  // left operand: change it in place
                switch (t[0]) {
                    case '+': a += b; break;
                    case '-': a -= b; break;
                    case '*': a *= b; break;
                    default:  a /= b; break;         // C++ division already truncates toward zero
                }
            } else {
                st.push_back(stoi(t));               // a number, maybe negative like "-11"
            }
        }
        return st.back();
    }
};
