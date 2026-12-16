#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    long long cap;
};

struct Road {
    int u, v, c, t, k;
};

vector<Edge> E;
vector<vector<int> > g;
vector<int> level_, it_;
int H;

void addEdge(int u, int v, long long c) {
    Edge a; a.to = v; a.cap = c;
    Edge b; b.to = u; b.cap = 0;
    g[u].push_back((int)E.size()); E.push_back(a);
    g[v].push_back((int)E.size()); E.push_back(b);
}

bool bfs(int s, int t) {
    fill(level_.begin(), level_.end(), -1);
    queue<int> q;
    q.push(s);
    level_[s] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int i = 0; i < (int)g[u].size(); i++) {
            int eid = g[u][i];
            if (E[eid].cap > 0 && level_[E[eid].to] < 0) {
                level_[E[eid].to] = level_[u] + 1;
                q.push(E[eid].to);
            }
        }
    }
    return level_[t] >= 0;
}

long long dfs(int u, int t, long long f) {
    if (u == t) return f;
    for (int &i = it_[u]; i < (int)g[u].size(); i++) {
        int eid = g[u][i];
        int v = E[eid].to;
        if (E[eid].cap > 0 && level_[v] == level_[u] + 1) {
            long long d = dfs(v, t, min(f, E[eid].cap));
            if (d > 0) {
                E[eid].cap -= d;
                E[eid ^ 1].cap += d;
                return d;
            }
        }
    }
    return 0;
}

int nodeId(int z, int t) {
    return (z - 1) * (H + 1) + t;
}

int main() {
    int N, M, S, D;
    cin >> N >> M >> S >> D;

    vector<int> res(N + 1);
    for (int i = 1; i <= N; i++) cin >> res[i];

    vector<Road> roads(M);
    for (int i = 0; i < M; i++)
        cin >> roads[i].u >> roads[i].v >> roads[i].c >> roads[i].t >> roads[i].k;

    vector<long long> cap(N + 1, 0);
    for (int i = 0; i < D; i++) {
        int z, c;
        cin >> z >> c;
        cap[z] += c;
    }
    cin >> H;

    int total = N * (H + 1);
    int SRC = total, SNK = total + 1;
    g.assign(total + 2, vector<int>());
    level_.assign(total + 2, 0);
    it_.assign(total + 2, 0);
    const long long INF = 1000000000LL;

    for (int z = 1; z <= N; z++) {
        if (res[z] > 0) addEdge(SRC, nodeId(z, 0), res[z]);
        for (int t = 0; t < H; t++)
            addEdge(nodeId(z, t), nodeId(z, t + 1), INF);
        if (cap[z] > 0) addEdge(nodeId(z, H), SNK, cap[z]);
    }

    for (int i = 0; i < M; i++) {
        Road &r = roads[i];
        for (int t = 0; t < r.k && t + r.t <= H; t++)
            addEdge(nodeId(r.u, t), nodeId(r.v, t + r.t), r.c);
    }

    long long flow = 0;
    while (bfs(SRC, SNK)) {
        fill(it_.begin(), it_.end(), 0);
        long long f;
        while ((f = dfs(SRC, SNK, INF)) > 0) flow += f;
    }

    cout << flow;
    return 0;
}
