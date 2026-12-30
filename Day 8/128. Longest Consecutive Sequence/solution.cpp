class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        const int n = nums.size();
        if (n == 0) return 0;                        // no numbers, no streak
        int bits = 1;
        while ((1 << bits) < 2 * n) bits++;          // table at least twice as big as n: few collisions
        const int mask = (1 << bits) - 1;
        const int EMPTY = INT_MIN;                   // never a real value (values are >= -10^9)
        vector<int> table(mask + 1, EMPTY);          // our own hash set: one flat array, no heap nodes
        auto slot = [&](int x) {                     // where x would live in the table
            int i = (int)(((unsigned)x * 2654435761u) >> (32 - bits));  // multiply, keep the top bits
            while (table[i] != EMPTY && table[i] != x) i = (i + 1) & mask;  // taken by another value: try the next
            return i;
        };
        for (int x : nums) table[slot(x)] = x;       // insert; a repeat lands on its own slot again
        int best = 0;
        for (int x : table) {                        // each distinct value exactly once
            if (x == EMPTY || table[slot(x - 1)] == x - 1) continue;  // empty slot, or x is not a run start
            int len = 1;
            while (table[slot(x + len)] == x + len) len++;  // walk the run upward
            if (len > best) best = len;
        }
        return best;
    }
};
