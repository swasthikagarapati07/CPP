#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int N, M, S, D, E, K, P;
int U[25], V[25], C[25], R[25];
int keyRoom[10], swRoom[10];
vector<int> swUnlock[10], swDisable[10];
int specIdx[105];
vector<int> adj[105];

struct State {
    int d, room, vmask, dmask;
};
struct Cmp {
    bool operator()(const State &a, const State &b) const { return a.d > b.d; }
};

static ull packState(int room, int vmask, int dmask) {
    return (ull)room | ((ull)vmask << 8) | ((ull)dmask << 28);
}

int main() {
    if (scanf("%d %d %d %d %d %d %d", &N, &M, &S, &D, &E, &K, &P) != 7) return 0;
    for (int i = 0; i < M; i++) {
        scanf("%d %d %d %d", &U[i], &V[i], &C[i], &R[i]);
        adj[U[i]].push_back(i);
        adj[V[i]].push_back(i);
    }
    for (int i = 0; i < K; i++) scanf("%d", &keyRoom[i]);
    for (int i = 0; i < P; i++) {
        int L, B;
        scanf("%d %d", &swRoom[i], &L);
        for (int j = 0; j < L; j++) { int a; scanf("%d", &a); swUnlock[i].push_back(a - 1); }
        scanf("%d", &B);
        for (int j = 0; j < B; j++) { int x; scanf("%d", &x); swDisable[i].push_back(x - 1); }
    }
    if (S == D) { printf("0"); return 0; }

    for (int i = 0; i < 105; i++) specIdx[i] = -1;
    int cnt = 0;
    for (int i = 0; i < K; i++) if (specIdx[keyRoom[i]] == -1) specIdx[keyRoom[i]] = cnt++;
    for (int i = 0; i < P; i++) if (specIdx[swRoom[i]] == -1) specIdx[swRoom[i]] = cnt++;

    priority_queue<State, vector<State>, Cmp> pq;
    map<ull, int> best;

    int v0 = 0;
    if (specIdx[S] != -1) v0 |= (1 << specIdx[S]);
    State st; st.d = 0; st.room = S; st.vmask = v0; st.dmask = 0;
    best[packState(S, v0, 0)] = 0;
    pq.push(st);

    while (!pq.empty()) {
        State cur = pq.top(); pq.pop();
        int d = cur.d, room = cur.room, vmask = cur.vmask, dmask = cur.dmask;
        map<ull, int>::iterator it = best.find(packState(room, vmask, dmask));
        if (it != best.end() && it->second < d) continue;
        if (room == D) { printf("%d", d); return 0; }

        int disabledMask = 0, unlockedMask = 0;
        for (int i = 0; i < P; i++) {
            int idx = specIdx[swRoom[i]];
            if (vmask & (1 << idx)) {
                for (size_t t = 0; t < swUnlock[i].size(); t++) unlockedMask |= (1 << swUnlock[i][t]);
                for (size_t t = 0; t < swDisable[i].size(); t++) disabledMask |= (1 << swDisable[i][t]);
            }
        }
        int consumed = 0;
        for (int j = 0; j < M; j++)
            if ((dmask & (1 << j)) && R[j] > 0) consumed |= (1 << (R[j] - 1));

        for (size_t e = 0; e < adj[room].size(); e++) {
            int j = adj[room][e];
            if (disabledMask & (1 << j)) continue;
            int nd = d + C[j];
            if (nd > E) continue;
            int ndmask = dmask;
            if (R[j] == 0 || (unlockedMask & (1 << j)) || (dmask & (1 << j))) {
                // free pass
            } else {
                int k = R[j] - 1;
                if (k < 0 || k >= K) continue;
                int idx = specIdx[keyRoom[k]];
                bool have = (vmask & (1 << idx)) && !(consumed & (1 << k));
                if (!have) continue;
                ndmask |= (1 << j);
            }
            int w = (U[j] == room) ? V[j] : U[j];
            int nv = vmask;
            if (specIdx[w] != -1) nv |= (1 << specIdx[w]);
            ull nk = packState(w, nv, ndmask);
            map<ull, int>::iterator f = best.find(nk);
            if (f == best.end() || f->second > nd) {
                best[nk] = nd;
                State ns; ns.d = nd; ns.room = w; ns.vmask = nv; ns.dmask = ndmask;
                pq.push(ns);
            }
        }
    }
    printf("-1");
    return 0;
}
