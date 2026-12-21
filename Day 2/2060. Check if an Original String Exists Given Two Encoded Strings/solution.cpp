class Solution {
    string a, b;               // the two encoded strings
    int n1 = 0, n2 = 0;
    vector<bool> failed;       // failed[(i, j, diff)] = already proved impossible

    // diff = (letters s1 has covered) - (letters s2 has covered), in [-999, 999]
    int key(int i, int j, int diff) const {
        return (i * (n2 + 1) + j) * 1999 + (diff + 999);
    }

    bool dfs(int i, int j, int diff) {
        if (i == n1 && j == n2) return diff == 0;   // both finished: lengths must agree
        int k = key(i, j, diff);
        if (failed[k]) return false;                // seen this state, it failed
        failed[k] = true;                           // mark now; a true answer ends the search anyway

        if (i < n1 && isdigit(a[i])) {              // s1 has a number: try 1, 2 or 3 digits of it
            for (int p = i, val = 0; p < n1 && isdigit(a[p]); p++) {
                val = val * 10 + (a[p] - '0');
                if (dfs(p + 1, j, diff + val)) return true;
            }
            return false;
        }
        if (j < n2 && isdigit(b[j])) {              // s2 has a number: same idea
            for (int p = j, val = 0; p < n2 && isdigit(b[p]); p++) {
                val = val * 10 + (b[p] - '0');
                if (dfs(i, p + 1, diff - val)) return true;
            }
            return false;
        }
        // both sides are at a letter (or at the end)
        if (diff > 0) return j < n2 && dfs(i, j + 1, diff - 1);  // s2's letter fills s1's gap
        if (diff < 0) return i < n1 && dfs(i + 1, j, diff + 1);  // s1's letter fills s2's gap
        return i < n1 && j < n2 && a[i] == b[j] && dfs(i + 1, j + 1, 0);  // letters must match
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = move(s1);
        b = move(s2);
        n1 = (int)a.size();
        n2 = (int)b.size();
        failed.assign((size_t)(n1 + 1) * (n2 + 1) * 1999, false);  // exactly the states we need
        return dfs(0, 0, 0);
    }
};
