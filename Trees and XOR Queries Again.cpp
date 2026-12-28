// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/1902/F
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
struct XorBasis
{
    int sz;
    array<int , LOG> basis , closest;

    XorBasis()
    {
        sz = 0;
        for (int i = 0; i < LOG; i++)
            basis[i] = 0 , closest[i] = -1;
    }

    void add(int x , int ix)
    {
        for (int i = LOG - 1; i >= 0; i--)
        {
            if (! ((x >> i) & 1)) continue;
            if (closest[i] < ix)
            {
                swap(closest[i], ix);
                swap(basis[i], x);
                if (x == 0) return;
            }
            x ^= basis[i];
        }
    }

    bool can(int x, int d)
    {
        for (int i = LOG - 1; i >= 0; i--)
        {
            if (!((x >> i) & 1)) continue;

            if (closest[i] < d) return false;

            x ^= basis[i];
        }

        return x == 0;
    }
};
vector<XorBasis> basis(N);
vector<int> vals(N) , adj[N];
int n, q, depth[N], up[N][LOG], timer, tin[N], tout[N];

void dfs(int u, int p){
    tin[u] = timer++;
    basis[u] = basis[p];
    basis[u].add(vals[u] , depth[u]);
    for (auto v: adj[u]) {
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
// void dfs(int u , int par , int depth , int XOR)
// {
//     basis[u] = basis[par];
//     basis[u].add(vals[u] , depth);
//     XORS[u] = XOR;
//     for (int v : adj[u])
//     {
//         if (v == par) continue;
//         dfs(v , u , depth + 1 , XOR ^ vals[u]);
//     }
// }

void TC() {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> vals[i];
    for (int i = 0 ; i < n - 1 ; i++)
    {
        int u ,v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    build();
    cin >> q;
    while (q--)
    {
        int x , y , k;
        cin >> x >> y >> k;
        int z = LCA(x, y);
        XorBasis cur;
        for (int i = 0; i < LOG; i++)
        {
            if (basis[x].basis[i])
                cur.add(basis[x].basis[i], basis[x].closest[i]);
        }
        for (int i = 0; i < LOG; i++)
        {
            if (basis[y].basis[i])
                cur.add(basis[y].basis[i], basis[y].closest[i]);
        }
        (cur.can(k, depth[z])) ? yes : no;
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
