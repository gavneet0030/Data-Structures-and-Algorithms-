 class Solution {
public:

    vector<int> topologicalSort(
        int n,
        vector<vector<int>>& adj,
        vector<int>& indegree,
        vector<int>& nodes
    ) {
        queue<int> q;

        for (int node : nodes) {
            if (indegree[node] == 0) {
                q.push(node);
            }
        }

        vector<int> result;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            result.push_back(u);

            for (int v : adj[u]) {
                indegree[v]--;

                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (result.size() != nodes.size()) {
            return {};
        }

        return result;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {


        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }


        vector<vector<int>> groupAdj(m);
        vector<vector<int>> itemAdj(n);

        vector<int> groupIndegree(m, 0);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupItems(m);


        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }


        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                if (group[prev] == group[i]) {


                    itemAdj[prev].push_back(i);
                    itemIndegree[i]++;

                } else {


                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }


        vector<int> allGroups;

        for (int i = 0; i < m; i++) {
            allGroups.push_back(i);
        }

        vector<int> sortedGroups = topologicalSort(
            m, groupAdj, groupIndegree, allGroups
        );

        if (sortedGroups.empty()) {
            return {};
        }

        vector<int> answer;

        for (int g : sortedGroups) {

            vector<int> sortedItems = topologicalSort(
                n, itemAdj, itemIndegree, groupItems[g]
            );

            if (sortedItems.size() != groupItems[g].size()) {
                return {};
            }

            for (int item : sortedItems) {
                answer.push_back(item);
            }
        }

        return answer;
    }
};
