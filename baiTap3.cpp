#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <climits>

using namespace std;

// Cấu trúc cạnh cho Kruskal
struct Edge {
    int u, v, weight;
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

// Cây Union-Find cho Kruskal
struct DSU {
    vector<int> parent, rank;

    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; ++i)
            parent[i] = i;
    }

    int find(int u) {
        if (u != parent[u])
            parent[u] = find(parent[u]);
        return parent[u];
    }

    bool unite(int u, int v) {
        int pu = find(u);
        int pv = find(v);
        if (pu == pv)
            return false;
        if (rank[pu] < rank[pv])
            parent[pu] = pv;
        else {
            parent[pv] = pu;
            if (rank[pu] == rank[pv])
                rank[pu]++;
        }
        return true;
    }
};

// Thuật toán Kruskal - MST
int kruskalMST(int n, vector<Edge>& edges) {
    sort(edges.begin(), edges.end());
    DSU dsu(n);
    int mst_weight = 0;
    cout << "\nCac canh trong cay khung nho nhat (MST):\n";
    for (Edge e : edges) {
        if (dsu.unite(e.u, e.v)) {
            cout << e.u << " - " << e.v << " : " << e.weight << "\n";
            mst_weight += e.weight;
        }
    }
    return mst_weight;
}

// Thuật toán Dijkstra - đường đi ngắn nhất từ 1 đỉnh
void dijkstra(int n, vector<vector<pair<int, int>>>& adj, int start) {
    vector<int> dist(n, INT_MAX);
    dist[start] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;

        for (auto [v, weight] : adj[u]) {
            if (dist[v] > dist[u] + weight) {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }

    cout << "\nKhoang cach tu dinh " << start << " den cac dinh khac:\n";
    for (int i = 0; i < n; ++i)
        cout << "Dinh " << i << ": " << dist[i] << "\n";
}

// Hàm chính
int main() {
    int n, m;
    cout << "Nhap so dinh và so canh: ";
    cin >> n >> m;

    vector<Edge> edges;
    vector<vector<pair<int, int>>> adj(n); // danh sách kề cho Dijkstra

    cout << "Nhap cac canh (dinh1 dinh2 trong_so):\n";
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        edges.push_back({u, v, w});
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); // nếu đồ thị vô hướng
    }

    int mst_weight = kruskalMST(n, edges);
    cout << "Tong trong so cay khung nho nhat: " << mst_weight << "\n";

    int start;
    cout << "\nNhap dinh bat dau cho Dijkstra: ";
    cin >> start;
    dijkstra(n, adj, start);

    return 0;
}
