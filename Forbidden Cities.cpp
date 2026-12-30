// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://cses.fi/problemset/task/1705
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
const int N = 3e5 + 5, M = 2e5 + 5, LOG = 20, inf = 0x3f3f3f3f;
ll infLL = 0x3f3f3f3f3f3f3f3f;

int n , m , q;
vector<pii> adj[N];
vector<int> adjTree[N];

int tin[N], low[N], timer = 0;
int edgeU[M], edgeV[M];
stack<int> st;
int mark[N], tot;

void dfsBridges(int u, int pe = -1)
{
    tin[u] = low[u] = ++timer;

    for (auto [v,id] : adj[u])
    {
        if (id == pe) continue;

        if (!tin[v])
        {
            st.push(id);
            dfsBridges(v, id);
            low[u] = min(low[u], low[v]);

            if (low[v] >= tin[u])
            {
                ++tot;

                while (true)
                {
                    int e = st.top();
                    st.pop();

                    for (int x : {edgeU[e], edgeV[e]})
                    {
                        if (mark[x] == tot) continue;
                        mark[x] = tot;

                        adjTree[tot].pb(x);
                        adjTree[x].pb(tot);
                    }

                    if (e == id) break;
                }
            }
        }
        else if (tin[v] < tin[u])
        {
            st.push(id);
            low[u] = min(low[u], tin[v]);
        }
    }
}

int depth[N], up[N][LOG], tout[N];
void dfs(int u, int p)
{
    tin[u] = timer++;
    for (auto v : adjTree[u])
    {
        if (v == p) continue;

        depth[v] = depth[u] + 1;
        up[v][0] = u;
        dfs(v, u);
    }
    tout[u] = timer - 1;
}
bool isAncestor(int u, int v)
{
    return tin[u] <= tin[v] && tout[u] >= tout[v];
}

int Kthancestor(int u,int k)
{
    if(k > depth[u]) return -1;
    for (int j = LOG - 1; j >= 0; --j)
    {
        if(k & (1 << j))
        {
            u = up[u][j];
        }
    }
    return u;
}
int LCA(int u, int v)
{
    if (depth[u] < depth[v])
        swap(u, v);
    int k = depth[u] - depth[v];
    u = Kthancestor(u , k);
    if (u == v)
        return u;
    for (int i = LOG - 1; i >= 0; --i)
    {
        if (up[u][i] != up[v][i])
        {
            u = up[u][i];
            v = up[v][i];
        }
    }
    return up[u][0];
}
void build()
{
    timer = 0;
    depth[1] = 0;
    dfs(1, 0);

    for (int j = 1; j < LOG; ++j)
    {
        for (int i = 1; i <= tot; ++i)
        {
            up[i][j] = up[up[i][j - 1]][j - 1];
        }
    }
}
int dist(int u, int v)
{
    int lca = LCA(u, v);
    return depth[u] + depth[v] - 2 * depth[lca];
}
void TC()
{
    cin >> n >> m >> q;
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].pb({v, i});
        adj[v].pb({u, i});
        edgeU[i] = u;
        edgeV[i] = v;
    }
    tot = n;
    for (int i = 1; i <= n; i++)
        if (!tin[i])
            dfsBridges(i);
    build();
    while (q--)
    {
        int a, b, c;
        cin >> a >> b >> c;
        if (a == c or b == c)
        {
            no;
            continue;
        }
        if (dist(a, b) == dist(a, c) + dist(c, b))
            no;
        else
            yes;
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
