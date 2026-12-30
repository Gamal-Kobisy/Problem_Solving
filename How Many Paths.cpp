// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/1547/G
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
const int N = 4e5 + 5, M = 1e3, LOG = 20, inf = 0x3f3f3f3f;
ll infLL = 0x3f3f3f3f3f3f3f3f;

int n , m;
vector<int> adj[N] , revAdj[N] , hasCyc(N) , hasSelf(N) , vis(N) , comp(N , -1), ans(N) , order;

void dfs1(int u)
{
    vis[u] = true;
    for (int v : adj[u])
        if (!vis[v])
            dfs1(v);
    order.pb(u);
}

int dfs2(int u , int c)
{
    comp[u] = c;
    int sz = 1;
    for (int v : revAdj[u])
        if (comp[v] == -1 and vis[v])
            sz += dfs2(v,c);
    return sz;
}

void dfs3(int u)
{
    ans[u] = -1;
    for (int v : adj[u])
    {
        if (ans[v] != -1)
            dfs3(v);
    }
}

void dfs4(int u)
{
    if (ans[u] == 2 || ans[u] == -1) return;
    ans[u]++;
    for (int v : adj[u])
        dfs4(v);
}

void TC() {
    cin >> n >> m;
    for (int i = 1 ; i <= n ; i++)
    {
        adj[i].clear();
        revAdj[i].clear();
        vis[i] = false;
        hasCyc[i] = false;
        hasSelf[i] = false;
        ans[i] = 0;
        comp[i] = -1;
    }
    order.clear();
    for (int i = 1 ; i <= m ; i++)
    {
        int u , v;
        cin >> u >> v;
        adj[u].pb(v);
        revAdj[v].pb(u);
        if (u == v) hasSelf[u] = true;
    }
    dfs1(1);
    for (int i = 1 ; i <= n;  i++)
    {
        if (!vis[i])
            ans[i] = 0;
    }
    reverse(all(order));
    int cnt = 0;
    for (int i = 0 ; i < order.size() ; ++i)
    {
        if (comp[order[i]] == -1 and vis[order[i]])
        {
            if (dfs2(order[i],cnt++) > 1 or hasSelf[order[i]])
                hasCyc[order[i]] = true;
        }
    }
    for (int i = 1 ; i <= n; i++)
    {
        if (hasCyc[i])
        {
            dfs3(i);
        }
    }
    dfs4(1);
    for (int i = 1; i <= n; i++) cout << ans[i] << sp;
    cout << nl;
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
