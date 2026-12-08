
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int bfs(vector<vector<int>>& capacity, int s, int t, vector<int>& parent) {
    int n = capacity.size();
    fill(parent.begin(), parent.end(), -1);

    queue<int> q;
    q.push(s);
    parent[s] = s;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 0; v < n; v++) {
            if (parent[v] == -1 && capacity[u][v] > 0) {
                parent[v] = u;
                q.push(v);

                if (v == t)
                    return 1;
            }
        }
    }

    return 0;
}

int maxFlow(vector<vector<int>>& capacity, int s, int t) {
    int n = capacity.size();
    vector<int> parent(n);
    int flow = 0;

    while (bfs(capacity, s, t, parent)) {
        int pathFlow = 1000000000;

        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            pathFlow = min(pathFlow, capacity[u][v]);
        }

        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            capacity[u][v] -= pathFlow;
            capacity[v][u] += pathFlow;
        }

        flow += pathFlow;
    }

    return flow;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> capacity(n, vector<int>(n, 0));

    for (int i = 0; i < m; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        capacity[u][v] += c;
    }

    int s, t;
    cin >> s >> t;

    cout << "Maximum flow: " << maxFlow(capacity, s, t) << endl;

    return 0;
}
