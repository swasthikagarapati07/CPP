#include <iostream>
#include <cstdio>
#include <vector>
#include <queue>
#include <string>
using namespace std;

struct State {
    int t, r, c, o, m;
};

struct Cmp {
    bool operator()(const State &a, const State &b) const {
        return a.t > b.t;
    }
};

int N, M, B, K, MASKS;

int getId(int r, int c, int o, int m) {
    return ((r * M + c) * (B + 1) + o) * MASKS + m;
}

int main() {
    cin >> N >> M >> B >> K;
    vector<string> g(N);
    for (int i = 0; i < N; i++) cin >> g[i];

    int sr = 0, sc = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            if (g[i][j] == 'S') { sr = i; sc = j; }

    const int INF = 1000000000;
    MASKS = 1 << K;
    vector<int> dist(N * M * (B + 1) * MASKS, INF);

    priority_queue<State, vector<State>, Cmp> pq;
    State start;
    start.t = 0; start.r = sr; start.c = sc; start.o = B; start.m = 0;
    dist[getId(sr, sc, B, 0)] = 0;
    pq.push(start);

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    while (!pq.empty()) {
        State cur = pq.top();
        pq.pop();
        int t = cur.t, r = cur.r, c = cur.c, o = cur.o, m = cur.m;

        if (t > dist[getId(r, c, o, m)]) continue;
        if (g[r][c] == 'X') {
            printf("%d", t);      // no trailing newline
            return 0;
        }

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= N || nc < 0 || nc >= M) continue;
            char ch = g[nr][nc];
            if (ch == '#') continue;

            int cost = 1, no = o, nm = m;

            if (ch == 'M') {
                cost = 3;
            } else if (ch == 'F') {
                if (o < 1) continue;
                cost = 2;
                no = o - 1;
            } else if (ch == 'O') {
                cost = 1;
                no = B;
            } else if (ch >= 'a' && ch <= 'e') {
                int idx = ch - 'a';
                if (idx < K) nm = m | (1 << idx);
                cost = 1;
            } else if (ch >= 'A' && ch <= 'E') {
                int idx = ch - 'A';
                if (idx < K && !(m & (1 << idx))) continue;
                cost = 1;
            } else {
                cost = 1;
            }

            int nt = t + cost;
            int nid = getId(nr, nc, no, nm);
            if (nt < dist[nid]) {
                dist[nid] = nt;
                State ns;
                ns.t = nt; ns.r = nr; ns.c = nc; ns.o = no; ns.m = nm;
                pq.push(ns);
            }
        }
    }

    printf("-1");                 // no trailing newline
    return 0;
}
