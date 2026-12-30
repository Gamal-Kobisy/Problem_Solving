// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/gym/100712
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

int n, m, timer, compCnt;
vector<int> adj[N], dag[N], tin(N), low(N), comp(N, -1);
vector<bool> vis(N), isCut(N), isBridge(N), visDag(N);
vector<pii> bridges;
map<pii, int> edgeIdx;

void dfsBridges(int v, int p = -1)
{
    vis[v] = true;
    tin[v] = low[v] = timer++;
    int children = 0;
    for (int to : adj[v])
    {
        if (to == p) continue;
        if (vis[to])
        {
            low[v] = min(low[v], tin[to]);
        }
        else
        {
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
        if (isBridge[edgeIdx[{u, v}]]) continue;
        if (comp[v] == -1) dfsComp(v, c);
    }
}

// for (int i = 1; i <= n; i++)
//     if (!vis[i]) dfsBridges(i);
// for (auto [u, v] : bridges)
//     isBridge[edgeIdx[{u, v}]] = true;
// memset(comp, -1, sizeof comp);
// for (int i = 1; i <= n; i++)
//     if (comp[i] == -1) dfsComp(i, ++compCnt);
// for (auto [u, v] : bridges) {
//     dag[comp[u]].push_back(comp[v]);
//     dag[comp[v]].push_back(comp[u]);
// }

pii dfs(int u, int d)
{
    visDag[u] = true;
    pii ret = {d , u};
    for (int v : dag[u])
    {
        if (!visDag[v])
            ret = max(ret , dfs(v , d + 1));
    }
    return ret;
}

void TC() {
    int n, m;
    cin >> n >> m;
    for (int i = 0 ; i <= max(n , m) ; i++)
    {
        adj[i].clear();
        dag[i].clear();
        vis[i] = visDag[i] = low[i] = tin[i] = isCut[i] = isBridge[i] = false;
        comp[i] = -1;
    }
    bridges.clear();
    edgeIdx.clear();
    compCnt = timer = 0;
    for (int i = 1 ; i <= m ; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
        edgeIdx[{u, v}] = edgeIdx[{v , u}] = i;
    }
    for (int i = 1 ; i <= n ; i++)
        if (!vis[i])
            dfsBridges(i);
    for (auto [u , v] : bridges)
        isBridge[edgeIdx[{u , v}]] = true;
    for (int i = 1 ; i <= n ; i++)
        if (comp[i] == -1)
            dfsComp(i, compCnt++);
    for (auto [u, v] : bridges) {
        dag[comp[u]].push_back(comp[v]);
        dag[comp[v]].push_back(comp[u]);
    }
    int u = dfs(0 , 0).sc;
    for (int i = 0 ; i <= max(n , m) ; i++)
        visDag[i] = false;
    int ans = dfs(u , 0).fr;
    cout << bridges.size() - ans << nl;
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
    cin >> tc;
    while (tc--)
    {
        TC();
    }

    return 0;
}
