class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        int n = arr.size();
        vector<int> code(n);                  // each string as one number
        for (int i = 0; i < n; ++i)
            for (char c : arr[i]) code[i] = code[i] * 27 + (c - 'a' + 1);  // 'a'=1 ... 'z'=26
        vector<int> sorted = code;
        sort(sorted.begin(), sorted.end());   // equal strings now sit together
        for (int i = 0; i < n; ++i) {
            auto [lo, hi] = equal_range(sorted.begin(), sorted.end(), code[i]);  // all copies of it
            if (hi - lo == 1 && --k == 0) return arr[i];  // appears once, and it's the k-th such
        }
        return "";
    }
};
