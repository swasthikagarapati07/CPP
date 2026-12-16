#include <bits/stdc++.h>
using namespace std;

struct Tun {
    int to, tm, ox, cid;
};

int main() {
    int N, M, B, K;
    cin >> N >> M >> B >> K;

    vector<vector<Tun> > adj(N + 1);
    vector<vector<int> > eu(N + 1, vector<int>(N + 1, -1)); // index of tunnel in pair
    vector<int> U(M), V(M), T(M), O(M);
    for (int i = 0; i < M; i++) {
        cin >> U[i] >> V[i] >> T[i] >> O[i];
    }

    vector<int> workerBit(N + 1, 0);
    for (int i = 0; i < K; i++) {
        int w;
        cin >> w;
        workerBit[w] = 1 << i;
    }

    int R;
    cin >> R;
    vector<int> refill(N + 1, 0);
    for (int i = 0; i < R; i++) {
        int r;
        cin >> r;
        refill[r] = 1;
    }

    int C;
    cin >> C;
    vector<vector<int> > cidx(N + 1, vector<int>(N + 1, -1));
    for (int i = 0; i < C; i++) {
        int a, b;
        cin >> a >> b;
        cidx[a][b] = i;
        cidx[b][a] = i;
    }

    int S, D;
    cin >> S >> D;

    for (int i = 0; i < M; i++) {
        Tun a;
        a.to = V[i]; a.tm = T[i]; a.ox = O[i]; a.cid = cidx[U[i]][V[i]];
        adj[U[i]].push_back(a);
        Tun b;
        b.to = U[i]; b.tm = T[i]; b.ox = O[i]; b.cid = cidx[U[i]][V[i]];
        adj[V[i]].push_back(b);
    }

    int W = 1 << K;
    int CM = 1 << C;
    int fullMask = W - 1;
    int totalStates = (N + 1) * (B + 1) * W * CM;
    const int INF = 1000000000;
    vector<int> dist(totalStates, INF);

    // state = (((node*(B+1) + ox) * W + wm) * CM + cm)
    int startWm = workerBit[S];
    int startState = ((S * (B + 1) + B) * W + startWm) * CM + 0;
    dist[startState] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int> >, greater<pair<int, int> > > pq;
    pq.push(make_pair(0, startState));

    int answer = -1;
    while (!pq.empty()) {
        pair<int, int> top = pq.top();
        pq.pop();
        int d = top.first;
        int st = top.second;
        if (d > dist[st]) continue;

        int cm = st % CM;
        int rest = st / CM;
        int wm = rest % W;
        rest /= W;
        int ox = rest % (B + 1);
        int node = rest / (B + 1);

        if (node == D && wm == fullMask) {
            answer = d;
            break;
        }

        for (int i = 0; i < (int)adj[node].size(); i++) {
            Tun &e = adj[node][i];
            if (ox < e.ox) continue;
            if (e.cid >= 0 && (cm & (1 << e.cid))) continue;

            int nox = ox - e.ox;
            int v = e.to;
            if (refill[v]) nox = B;
            int nwm = wm | workerBit[v];
            int ncm = cm;
            if (e.cid >= 0) ncm |= (1 << e.cid);

            int ns = ((v * (B + 1) + nox) * W + nwm) * CM + ncm;
            int nd = d + e.tm;
            if (nd < dist[ns]) {
                dist[ns] = nd;
                pq.push(make_pair(nd, ns));
            }
        }
    }

    cout << answer;
    return 0;
}
