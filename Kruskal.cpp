#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int u, v, w;
    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

vector<int> parent;

int find(int x) {
    if (parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
}

bool unite(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx == fy) return false;
    parent[fy] = fx;
    return true;
}

int kruskal(int n, vector<Edge>& edges, vector<Edge>& mst) {
    sort(edges.begin(), edges.end());
    parent.resize(n + 1);
    for (int i = 1; i <= n; ++i) parent[i] = i;
    int total_weight = 0;
    for (auto& e : edges) {
        if (unite(e.u, e.v)) {
            mst.push_back(e);
            total_weight += e.w;
        }
    }
    return total_weight;
}

int main() {
    int n, m;
    cout << "请输入点数 n 和边数 m：" << endl;
    cin >> n >> m;
    vector<Edge> edges(m);
    cout << "请输入每条边 u v w：" << endl;
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }
    vector<Edge> mst;
    int total_weight = kruskal(n, edges, mst);
    cout << "Kruskal 最小生成树权值之和: " << total_weight << endl;
    cout << "包含的边：" << endl;
    for (auto& e : mst) {
        cout << e.u << " - " << e.v << " 权值: " << e.w << endl;
    }
    return 0;
}
