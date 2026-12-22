class MinStack {
    vector<int> st;    // all values, top is st.back()
    vector<int> mins;  // only values that were a new minimum (or equal to it)
public:
    MinStack() {}

    void push(int value) {
        st.push_back(value);
        if (mins.empty() || value <= mins.back()) mins.push_back(value);  // new (or tied) minimum
    }

    void pop() {
        if (st.back() == mins.back()) mins.pop_back();  // the minimum is leaving
        st.pop_back();
    }

    int top() {
        return st.back();
    }

    int getMin() {
        return mins.back();
    }
};
