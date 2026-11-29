class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        vector<bool> ans;

        for (auto& req : requests) {
            int u = req[0];
            int v = req[1];

            int ru = find(u);
            int rv = find(v);

            bool allowed = true;

            if (ru != rv) {
                for (auto& r : restrictions) {
                    int x = find(r[0]);
                    int y = find(r[1]);

                    if ((x == ru && y == rv) ||
                        (x == rv && y == ru)) {
                        allowed = false;
                        break;
                    }
                }
            }

            if (allowed) {
                unite(u, v);
            }

            ans.push_back(allowed);
        }

        return ans;
    }
};