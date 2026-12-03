
class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& graph,
                         vector<int>& indegree,
                         int n) {
        queue<int> q;
        vector<int> order;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            order.push_back(node);

            for (int next : graph[node]) {
                indegree[next]--;

                if (indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        if (order.size() != n)
            return {};

        return order;
    }

    vector<int> sortItems(int n, int m,
                         vector<int>& group,
                         vector<vector<int>>& beforeItems) {

        // Assign new groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Create item and group graphs
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build dependencies
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sorting
        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree, n);

        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree, m);

        // Check for cycles
        if (itemOrder.empty() || groupOrder.empty())
            return {};

        // Store sorted items according to groups
        vector<vector<int>> groupedItems(m);

        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        // Construct final answer
        vector<int> result;

        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                result.push_back(item);
            }
        }

        return result;
    }
};
