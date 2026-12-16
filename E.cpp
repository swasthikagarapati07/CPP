#include <bits/stdc++.h>
using namespace std;

struct Orient {
    int w, h;
    vector<unsigned> rows; // rows[r] = bitmask of cells in row r (bit 0 = leftmost)
};

struct Child {
    int h;
    vector<unsigned> g;
};

bool cmpChild(const Child &a, const Child &b) {
    return a.h < b.h;
}

int H, W, K;
int best, lowerBound;
vector<vector<Orient> > opts;
vector<set<vector<unsigned> > > seen;

bool collides(const vector<unsigned> &g, const Orient &o, int x, int y) {
    for (int r = 0; r < o.h; r++) {
        int row = y + r;
        if (row >= H) continue;
        if (g[row] & (o.rows[r] << x)) return true;
    }
    return false;
}

void dfs(int idx, const vector<unsigned> &g, int curH) {
    if (best <= lowerBound) return;
    if (curH >= best) return;
    if (idx == K) {
        best = curH;
        return;
    }
    if (!seen[idx].insert(g).second) return;

    vector<Child> kids;
    for (size_t oi = 0; oi < opts[idx].size(); oi++) {
        const Orient &o = opts[idx][oi];
        for (int x = 0; x + o.w <= W; x++) {
            int y = H;
            while (y - 1 >= 0 && !collides(g, o, x, y - 1)) y--;
            int top = y + o.h;
            if (top > H) continue;
            Child c;
            c.g = g;
            for (int r = 0; r < o.h; r++) c.g[y + r] |= (o.rows[r] << x);
            c.h = max(curH, top);
            kids.push_back(c);
        }
    }
    sort(kids.begin(), kids.end(), cmpChild);
    for (size_t i = 0; i < kids.size(); i++) {
        if (kids[i].h >= best) break;
        dfs(idx + 1, kids[i].g, kids[i].h);
        if (best <= lowerBound) return;
    }
}

int main() {
    cin >> H >> W >> K;
    opts.assign(K, vector<Orient>());
    seen.assign(K, set<vector<unsigned> >());
    long long totalArea = 0;

    for (int b = 0; b < K; b++) {
        string s;
        cin >> s;
        // parse instructions
        vector<int> vx, vylo, vyhi;
        int cx = 0, cy = 0;
        size_t p = 0;
        while (p < s.size()) {
            char d = s[p++];
            int n = 0;
            while (p < s.size() && isdigit((unsigned char)s[p])) {
                n = n * 10 + (s[p] - '0');
                p++;
            }
            int nx = cx, ny = cy;
            if (d == 'N') ny += n;
            else if (d == 'S') ny -= n;
            else if (d == 'E') nx += n;
            else nx -= n;
            if (nx == cx && n > 0) {
                vx.push_back(cx);
                vylo.push_back(min(cy, ny));
                vyhi.push_back(max(cy, ny));
            }
            cx = nx; cy = ny;
        }
        int minX = INT_MAX, maxX = INT_MIN, minY = INT_MAX, maxY = INT_MIN;
        // bounding box from vertical edges and horizontal extents
        {
            int px = 0, py = 0;
            minX = maxX = 0; minY = maxY = 0;
            size_t q = 0;
            while (q < s.size()) {
                char d = s[q++];
                int n = 0;
                while (q < s.size() && isdigit((unsigned char)s[q])) {
                    n = n * 10 + (s[q] - '0');
                    q++;
                }
                if (d == 'N') py += n;
                else if (d == 'S') py -= n;
                else if (d == 'E') px += n;
                else px -= n;
                minX = min(minX, px); maxX = max(maxX, px);
                minY = min(minY, py); maxY = max(maxY, py);
            }
        }
        vector<pair<int, int> > cells;
        for (int i = minX; i < maxX; i++) {
            for (int j = minY; j < maxY; j++) {
                int cnt = 0;
                for (size_t e = 0; e < vx.size(); e++) {
                    if (vx[e] >= i + 1 && vylo[e] <= j && vyhi[e] > j) cnt++;
                }
                if (cnt % 2 == 1) cells.push_back(make_pair(i - minX, j - minY));
            }
        }
        totalArea += (long long)cells.size();

        vector<vector<unsigned> > usedShapes;
        vector<pair<int, int> > cur = cells;
        for (int rot = 0; rot < 4; rot++) {
            // normalize
            int mx = INT_MAX, my = INT_MAX, Mx = INT_MIN, My = INT_MIN;
            for (size_t i = 0; i < cur.size(); i++) {
                mx = min(mx, cur[i].first);
                my = min(my, cur[i].second);
                Mx = max(Mx, cur[i].first);
                My = max(My, cur[i].second);
            }
            Orient o;
            o.w = Mx - mx + 1;
            o.h = My - my + 1;
            o.rows.assign(o.h, 0);
            for (size_t i = 0; i < cur.size(); i++) {
                o.rows[cur[i].second - my] |= (1u << (cur[i].first - mx));
            }
            bool dup = false;
            vector<unsigned> key = o.rows;
            key.push_back((unsigned)o.w);
            for (size_t i = 0; i < usedShapes.size(); i++)
                if (usedShapes[i] == key) dup = true;
            if (!dup) {
                usedShapes.push_back(key);
                if (o.w <= W && o.h <= H) opts[b].push_back(o);
            }
            // rotate clockwise: (x,y) -> (y,-x)
            for (size_t i = 0; i < cur.size(); i++) {
                int x = cur[i].first, y = cur[i].second;
                cur[i].first = y;
                cur[i].second = -x;
            }
        }
    }

    lowerBound = (int)((totalArea + W - 1) / W);
    best = H + 1;
    vector<unsigned> g(H, 0);
    dfs(0, g, 0);

    if (best > H) cout << "GAME OVER!";
    else cout << best;
    return 0;
}
