// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/178/B3
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ld long double
#define pii pair<int,int>
#define pll pair<ll,ll>
#define PI acos(-1)
#define Ones(n) __builtin_popcountll(n)
#define MSB(n) (63 - __builtin_clzll(n))
#define LSB(n) (__builtin_ctzll(n))
#define mem(arrr, xx) memset(arrr,xx,sizeof arrr)
#define fr first
#define sc second
#define pb push_back
#define all(a) a.begin(),a.end()
#define allr(a) a.rbegin(),a.rend()
#define no cout<<"NO\n"
#define yes cout<<"YES\n"
#define imp cout<<"IMPOSSIBLE\n"
#define nl '\n'
#define sp ' '
#define ENG_GAMAL ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
using namespace std;
// ————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
const int N = 2e5 + 5, M = 1e3, LOG = 20, inf = 0x3f3f3f3f;
ll infLL = 0x3f3f3f3f3f3f3f3f;
int n , m , q;
map<pii , int>edgeIdx;
vector<int> adj[N] , adjTree[N];
vector<bool> vis(N), isCut(N) , isBridge(N);
vector<int> tin(N , -1), low(N , -1) , comp(N, -1);
int timer = 0;
vector<pair<int,int>> bridges;

void dfsBridges(int v, int p = -1) {
    vis[v] = true;
    tin[v] = low[v] = timer++;
    int children = 0;
    for (int to : adj[v]) {
        if (to == p) continue;
        if (vis[to]) {
            low[v] = min(low[v], tin[to]);
        } else {
            dfsBridges(to, v);
            low[v] = min(low[v], low[to]);
            if (low[to] > tin[v]) bridges.push_back({v, to});
            if (low[to] >= tin[v] && p != -1) isCut[v] = true;
            ++children;
        }
    }
    if (p == -1 && children > 1) isCut[v] = true;
}

void dfsComp(int u, int c)
{
    comp[u] = c;
    for (int v : adj[u])
    {
        if (isBridge[edgeIdx[{u , v}]]) continue;
        if (comp[v] == -1)
            dfsComp(v, c);
    }
}

int depth[N], up[N][LOG], tout[N] , par[N];

void dfs(int u, int p) {
    tin[u] = timer++;
    for (auto v: adjTree[u]) {
        if (v == p)continue;
        depth[v] = depth[u] + 1;
        up[v][0] = u;
        dfs(v, u);
    }
    tout[u] = timer - 1;
}

bool isAncestor(int u, int v) {
    return tin[u] <= tin[v] && tout[u] >= tout[v];
}

int Kthancestor(int u,int k){
    if(k > depth[u]) return -1;
    for (int j = LOG - 1; j >= 0; --j) {
        if(k&(1<<j)){
            u = up[u][j];
        }
    }
    return u;
}

int LCA(int u, int v) {
    if (depth[u] < depth[v])
        swap(u, v);
    int k = depth[u] - depth[v];
    u = Kthancestor(u , k);
    if (u == v)
        return u;
    for (int i = LOG - 1; i >= 0; --i) {
        if (up[u][i] != up[v][i]) {
            u = up[u][i];
            v = up[v][i];
        }
    }
    return up[u][0];
}

void build() {
    timer = 0;
    for (int i = 1; i <= n; ++i) {
        depth[i] = 0;
        tin[i] = tout[i] = 0;
    }
    depth[1] = 0;
    dfs(1, 0);
    for (int j = 1; j < LOG; ++j) {
        for (int i = 1; i <= n; ++i) {
            up[i][j] = up[up[i][j - 1]][j - 1];
        }
    }
}

void TC() {
    cin >> n >> m;
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
        edgeIdx[{u , v}] = edgeIdx[{v , u}] = i;
    }
    for (int i = 1; i <= n; i++)
        if (! vis[i])
            dfsBridges(i);
    for (auto [u , v] : bridges)
        isBridge[edgeIdx[{u , v}]] = true;
    int cnt = 0;
    for (int i = 1; i <= n; i++)
        if (comp[i] == -1)
            dfsComp(i, ++cnt);
    for (auto [u , v] : bridges)
    {
        adjTree[comp[u]].pb(comp[v]);
        adjTree[comp[v]].pb(comp[u]);
    }
    build();
    cin >> q;
    while (q--)
    {
        int u , v;
        cin >> u >> v;
        u = comp[u];
        v = comp[v];
        int lca = LCA(u , v);
        cout << depth[u] + depth[v] - 2 * depth[lca] << endl;
    }
}
void file()
{
#ifndef ONLINE_JUDGE
    freopen("Input.txt", "r", stdin);
    freopen("Output.txt", "w", stdout);
    freopen("Error.txt", "w", stderr);
#endif
}

int main() {
    file();
    ENG_GAMAL
    // test-independent code ——————————————————————
    // ————————————————————————————————————————————
    ll tc = 1;
    //     cin >> tc;
    while (tc--)
    {
        TC();
    }

    return 0;
}
