#include <iostream>
#include <vector>
#include <queue>
#include <cstring>

using namespace std;

const int MAXN = 105;
const int INF = 1e9;

struct Edge {
    int to, w;
};

vector<Edge> graph[MAXN];
bool vis[MAXN];
int min_edge[MAXN];
int pre[MAXN];

int prim(int n, vector<pair<int, int>>& mst_edges) {
    memset(vis, false, sizeof(vis));
    for (int i = 1; i <= n; ++i) min_edge[i] = INF, pre[i] = -1;
    min_edge[1] = 0; // 从1号点出发
    int total_weight = 0;

    for (int i = 1; i <= n; ++i) {
        int u = -1;
        for (int v = 1; v <= n; ++v) {
            if (!vis[v] && (u == -1 || min_edge[v] < min_edge[u])) u = v;
        }
        if (min_edge[u] == INF) return -1; // 图不连通
        vis[u] = true;
        total_weight += min_edge[u];
        if (pre[u] != -1) {
            mst_edges.push_back({pre[u], u});
        }
        for (auto& e : graph[u]) {
            if (!vis[e.to] && e.w < min_edge[e.to]) {
                min_edge[e.to] = e.w;
                pre[e.to] = u;
            }
        }
    }
    return total_weight;
}

int main() {
    int n, m;
    cout << "请输入点数 n 和边数 m：" << endl;
    cin >> n >> m;
    cout << "请输入每条边 u v w：" << endl;
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }
    vector<pair<int, int>> mst_edges;
    int total_weight = prim(n, mst_edges);
    cout << "Prim 最小生成树权值之和: " << total_weight << endl;
    cout << "包含的边：" << endl;
    for (auto& e : mst_edges) {
        cout << e.first << " - " << e.second << endl;
    }
    return 0;
}
