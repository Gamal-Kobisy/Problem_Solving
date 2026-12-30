// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/1777/E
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

int n, m, compCnt;
vector<int> adj[N], revAdj[N], vis(N), comp(N, -1), order;

void dfs1(int u)
{
    vis[u] = true;
    for (int v : adj[u])
        if (!vis[v])
            dfs1(v);
    order.pb(u);
}

void dfs2(int u, int c)
{
    comp[u] = c;
    for (int v : revAdj[u])
        if (comp[v] == -1)
            dfs2(v, c);
}

// for (int i = 1 ; i <= n ; ++ i)
//     if (!vis[i])
//         dfs1(i);
// compCnt = 0;
// reverse(all(order));
// for (int i = 0 ; i < n ; ++ i)
//     if (comp[order[i]] == -1)
//         dfs2(order[i],compCnt++);



void TC() {
    cin >> n >> m;
    vector<array<int , 3>> g(m);
    int mx = 0;
    for (auto &[u , v , w] : g)
        cin >> u >> v >> w , mx = max(mx, w);
    int lo = 0, hi = mx, ans = -1;
    while (lo <= hi)
    {
        int md = (lo + hi) / 2;
        for (int i = 1; i <= n; i++)
        {
            adj[i].clear();
            revAdj[i].clear();
            vis[i] = false;
            comp[i] = -1;
        }
        order.clear();
        compCnt = 0;
        for (auto [u , v , w] : g)
        {
            adj[u].pb(v);
            revAdj[v].pb(u);

            if (w <= md)
            {
                adj[v].pb(u);
                revAdj[u].pb(v);
            }
        }
        for (int i = 1; i <= n; i++)
            if (!vis[i])
                dfs1(i);
        reverse(all(order));
        for (int u : order)
            if (comp[u] == -1)
                dfs2(u , compCnt++);
        vector<int> in(compCnt);
        for (int u = 1; u <= n; u++)
            for (int v : adj[u])
                if (comp[u] != comp[v])
                    in[comp[v]]++;
        int cnt = 0;
        for (int i = 0; i < compCnt; i++)
            if (in[i] == 0)
                cnt++;
        if (cnt == 1)
        {
            ans = md;
            hi = md - 1;
        }
        else
        {
            lo = md + 1;
        }
    }
    cout << ans << nl;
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
