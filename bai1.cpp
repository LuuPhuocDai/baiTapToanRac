#include <bits/stdc++.h>
using namespace std;

class Graph {
    int V; // số đỉnh
    int E; // số cạnh
    vector<vector<int>> adj;   // ma trận kề
    vector<vector<int>> inc;   // ma trận liên thuộc
    vector<vector<int>> weight; // ma trận trọng số
    vector<pair<int,int>> edges; // danh sách cạnh
public:
    Graph(int v) : V(v), E(0) {
        adj.assign(V, vector<int>(V, 0));
        weight.assign(V, vector<int>(V, INT_MAX)); // trọng số = vô cùng
        for (int i = 0; i < V; i++) weight[i][i] = 0;
    }

    void addEdge(int u, int v, int w=1) {
        adj[u][v] = adj[v][u] = 1;
        weight[u][v] = weight[v][u] = w;
        edges.push_back({u,v});
        E++;
    }

    void buildIncMatrix() {
        inc.assign(V, vector<int>(E, 0));
        for (int j = 0; j < E; j++) {
            int u = edges[j].first, v = edges[j].second;
            inc[u][j] = 1;
            inc[v][j] = 1;
        }
    }

    void printMatrix(const vector<vector<int>>& M) {
        for (auto &row : M) {
            for (auto x : row) {
                if (x == INT_MAX) cout << "∞ ";
                else cout << x << " ";
            }
            cout << "\n";
        }
    }

    void printAdj() { cout << "Ma tran ke:\n"; printMatrix(adj); }
    void printWeight() { cout << "Ma tran trong so:\n"; printMatrix(weight); }
    void printInc() {
        cout << "Ma tran lien thuoc:\n";
        buildIncMatrix();
        printMatrix(inc);
    }

    // BFS kiểm tra liên thông
    bool isConnected() {
        vector<bool> visited(V, false);
        queue<int> q;
        q.push(0); visited[0] = true;
        int cnt = 1;
        while(!q.empty()) {
            int u = q.front(); q.pop();
            for (int v = 0; v < V; v++) {
                if (adj[u][v] && !visited[v]) {
                    visited[v] = true;
                    q.push(v);
                    cnt++;
                }
            }
        }
        return cnt == V;
    }

    // Kiểm tra Euler
    void checkEuler() {
        if (!isConnected()) {
            cout << "Do thi khong lien thong -> khong la Euler\n";
            return;
        }
        int odd = 0;
        for (int i = 0; i < V; i++) {
            int deg = 0;
            for (int j = 0; j < V; j++) deg += adj[i][j];
            if (deg % 2) odd++;
        }
        if (odd == 0) cout << "Do thi co chu trinh Euler\n";
        else if (odd == 2) cout << "Do thi co duong di Euler\n";
        else cout << "Do thi khong la Euler\n";
    }

    // Kiểm tra Hamilton (backtracking)
    bool hamCycleUtil(vector<int>& path, vector<bool>& visited, int pos) {
        if (pos == V) {
            return adj[path[pos-1]][path[0]] == 1;
        }
        for (int v = 1; v < V; v++) {
            if (adj[path[pos-1]][v] && !visited[v]) {
                path[pos] = v;
                visited[v] = true;
                if (hamCycleUtil(path, visited, pos+1)) return true;
                visited[v] = false;
            }
        }
        return false;
    }

    void checkHamilton() {
        vector<int> path(V, -1);
        vector<bool> visited(V, false);
        path[0] = 0; visited[0] = true;
        if (hamCycleUtil(path, visited, 1))
            cout << "Do thi co chu trinh Hamilton\n";
        else
            cout << "Do thi khong co chu trinh Hamilton\n";
    }
};

// ==================
int main() {
    int V, E;
    cout << "Nhap so dinh va so canh: ";
    cin >> V >> E;
    Graph g(V);

    cout << "Nhap cac canh (u v w):\n";
    for (int i = 0; i < E; i++) {
        int u,v,w;
        cin >> u >> v >> w;
        g.addEdge(u,v,w);
    }

    g.printAdj();
    g.printWeight();
    g.printInc();

    cout << (g.isConnected() ? "Do thi lien thong\n" : "Do thi khong lien thong\n");

    g.checkEuler();
    g.checkHamilton();
}
