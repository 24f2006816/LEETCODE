class Solution {
public:
    vector<int> parent, size;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB)
            return;

        if (size[rootA] < size[rootB])
            swap(rootA, rootB);

        parent[rootB] = rootA;
        size[rootA] += size[rootB];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        size.assign(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        // Step 1: Connect indices
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 2: Group characters by component
        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++) {
            int root = find(i);
            groups[root].push_back(i);
        }

        // Step 3: Sort characters in each component
        for (auto &g : groups) {
            vector<int> indices = g.second;
            vector<char> chars;

            for (int idx : indices)
                chars.push_back(s[idx]);

            sort(indices.begin(), indices.end());
            sort(chars.begin(), chars.end());

            // Step 4: Place smallest characters first
            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};