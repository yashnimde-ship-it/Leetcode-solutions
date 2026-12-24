class MyQueue {
    vector<int> in, out;                 // two stacks: new items go to in, old items leave from out

    void refill() {                      // only when out is empty, pour in into out (reverses order)
        if (out.empty()) {
            while (!in.empty()) {
                out.push_back(in.back());
                in.pop_back();
            }
        }
    }

public:
    MyQueue() {}

    void push(int x) {
        in.push_back(x);                 // O(1)
    }

    int pop() {
        refill();
        int x = out.back();              // top of out = oldest item
        out.pop_back();
        return x;
    }

    int peek() {
        refill();
        return out.back();
    }

    bool empty() {
        return in.empty() && out.empty();
    }
};
