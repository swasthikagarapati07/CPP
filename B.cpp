#include <iostream>
#include <cstdio>
#include <vector>
#include <string>
using namespace std;

const int MAXN = 50005;

char ch[MAXN];
bool isMarker[MAXN], prot[MAXN];
int prv[MAXN], nxt[MAXN];
int cnt = 1;          // node 0 is the head sentinel
int tailA = 0;

vector<int> U;        // stack of unprotected visible chars
vector<int> markers;  // stack of marker node ids

struct Op {
    int type;             // 0 = delete/append op, 1 = lock
    int added;            // appended node (-1 if none)
    int node;             // lock target
    vector<int> del;      // deleted nodes in deletion order
};
vector<Op> hist;

int lastMarker() {
    return markers.empty() ? 0 : markers.back();
}

void unlinkNode(int x) {
    if (nxt[x] != -1) prv[nxt[x]] = prv[x];
    else tailA = prv[x];
    nxt[prv[x]] = nxt[x];
}

void relinkNode(int x) {
    nxt[prv[x]] = x;
    if (nxt[x] != -1) prv[nxt[x]] = x;
    else tailA = x;
}

int appendNode(char c, bool marker) {
    int idx = cnt++;
    ch[idx] = c;
    isMarker[idx] = marker;
    prot[idx] = false;
    prv[idx] = tailA;
    nxt[idx] = -1;
    nxt[tailA] = idx;
    tailA = idx;
    if (marker) markers.push_back(idx);
    else U.push_back(idx);
    return idx;
}

void removeAppended(int idx) {
    // idx is the current tail of the tape
    tailA = prv[idx];
    nxt[tailA] = -1;
    if (isMarker[idx]) markers.pop_back();
    else U.pop_back();
    cnt--;
}

// delete up to k rightmost unprotected visible chars of current segment
void doDelete(int k, vector<int> &del) {
    int lm = lastMarker();
    while (k > 0 && !U.empty() && U.back() > lm) {
        int x = U.back();
        U.pop_back();
        unlinkNode(x);
        del.push_back(x);
        k--;
    }
}

void restoreDeleted(vector<int> &del) {
    for (int i = (int)del.size() - 1; i >= 0; i--) {
        int x = del[i];
        relinkNode(x);
        U.push_back(x);
    }
}

int main() {
    int N;
    if (!(cin >> N)) { printf("\n"); return 0; }
    nxt[0] = -1;
    prv[0] = 0;

    for (int i = 0; i < N; i++) {
        string cmd;
        cin >> cmd;
        if (cmd == "PRINT") {
            char c;
            cin >> c;
            if (c >= 'a' && c <= 'z') {
                Op op; op.type = 0; op.node = -1;
                op.added = appendNode(c, false);
                hist.push_back(op);
            } else if (c >= 'A' && c <= 'Z') {
                Op op; op.type = 0; op.node = -1;
                doDelete(1, op.del);
                op.added = appendNode(c, false);
                hist.push_back(op);
            } else if (c == '#') {
                Op op; op.type = 0; op.node = -1;
                op.added = appendNode('#', true);
                hist.push_back(op);
            } else if (c == '~') {
                Op op; op.type = 0; op.node = -1; op.added = -1;
                doDelete(1, op.del);
                if (!op.del.empty()) hist.push_back(op);
            }
        } else if (cmd == "BACKSPACE") {
            Op op; op.type = 0; op.node = -1; op.added = -1;
            doDelete(1, op.del);
            if (!op.del.empty()) hist.push_back(op);
        } else if (cmd == "ERASE") {
            int k;
            cin >> k;
            Op op; op.type = 0; op.node = -1; op.added = -1;
            doDelete(k, op.del);
            if (!op.del.empty()) hist.push_back(op);
        } else if (cmd == "LOCK") {
            int x = tailA;
            if (x != 0 && !isMarker[x]) {
                if (!prot[x]) {      // protect: x is top of U
                    prot[x] = true;
                    U.pop_back();
                } else {             // unprotect: x becomes top of U
                    prot[x] = false;
                    U.push_back(x);
                }
                Op op; op.type = 1; op.added = -1; op.node = x;
                hist.push_back(op);
            }
        } else if (cmd == "UNDO") {
            if (!hist.empty()) {
                Op op = hist.back();
                hist.pop_back();
                if (op.type == 1) {
                    int x = op.node;
                    if (prot[x]) {   // undo a protect
                        prot[x] = false;
                        U.push_back(x);
                    } else {         // undo an unprotect
                        prot[x] = true;
                        U.pop_back();
                    }
                } else {
                    if (op.added != -1) removeAppended(op.added);
                    restoreDeleted(op.del);
                }
            }
        }
    }

    string res;
    for (int x = nxt[0]; x != -1; x = nxt[x])
        if (!isMarker[x]) res += ch[x];
    printf("%s", res.c_str());
    if (res.empty()) printf("\n");   // statement says: print an empty line if nothing is visible
    return 0;
}
