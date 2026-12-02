#include <algorithm>
#include <numeric>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
private:
    class DSU {
    public:
        vector<int> parent, rank;
        DSU(int n) : parent(n), rank(n, 0) {
            iota(parent.begin(), parent.end(), 0);
        }

        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        }

        void unite(int a, int b) {
            int ra = find(a);
            int rb = find(b);
            if (ra == rb) return;

            if (rank[ra] < rank[rb]) {
                parent[ra] = rb;
            } else if (rank[ra] > rank[rb]) {
                parent[rb] = ra;
            } else {
                parent[rb] = ra;
                rank[ra]++;
            }
        }
    };

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = static_cast<int>(s.size());
        DSU dsu(n);

        for (const auto& p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        // Map root -> list of indices in increasing order
        unordered_map<int, vector<int>> idx_groups;
        // Map root -> characters at those indices
        unordered_map<int, vector<char>> char_groups;

        for (int i = 0; i < n; ++i) {
            int root = dsu.find(i);
            idx_groups[root].push_back(i);
            char_groups[root].push_back(s[i]);
        }

        string ans = s;
        for (auto& [root, indices] : idx_groups) {
            auto& chars = char_groups[root];
            sort(chars.begin(), chars.end());
            for (size_t k = 0; k < indices.size(); ++k) {
                ans[indices[k]] = chars[k];
            }
        }

        return ans;
    }
};