// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://cses.fi/problemset/task/1686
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
vector<int> adj[N], revAdj[N] , dag[N], vis(N) , visDag(N), comp(N, -1), order;
vector<ll> compSum(N) , vals(N);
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

ll dp[N];

ll dfs3(int u)
{
    if (dp[u] != -1)
        return dp[u];

    dp[u] = compSum[u];

    for (int v : dag[u])
        dp[u] = max(dp[u], compSum[u] + dfs3(v));

    return dp[u];
}

void TC() {
    cin >> n >> m;
    for (int i = 1 ; i <= n ; i++) cin >> vals[i];
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        revAdj[v].pb(u);
    }
    for (int i = 1 ; i <= n ; ++ i)
        if (!vis[i])
            dfs1(i);
    compCnt = 0;
    reverse(all(order));
    for (int i = 0 ; i < n ; ++ i)
        if (comp[order[i]] == -1)
            dfs2(order[i],compCnt++);
    for (int i = 1 ; i <= n ; ++ i)
    {
        compSum[comp[i]] += vals[i];

        for (int v : adj[i])
        {
            if (comp[i] != comp[v])
                dag[comp[i]].pb(comp[v]);
        }
    }
    mem(dp, -1);
    ll ans = 0;
    for (int i = 0 ; i < compCnt ; ++ i)
        ans = max(ans , dfs3(i));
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
    //     cin >> tc;
    while (tc--)
    {
        TC();
    }

    return 0;
}
