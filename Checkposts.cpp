// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/contest/427/problem/C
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
int n , m;
vector<int> adj[N] , revAdj[N] , vis(N) , vals(N) , comp(N , -1) , order;

void dfs1(int u)
{
    vis[u] = true;
    for (int v : adj[u])
        if (!vis[v])
            dfs1(v);
    order.pb(u);
}

void dfs2(int u , int c)
{
    comp[u] = c;
    for (int v : revAdj[u])
        if (comp[v] == -1)
            dfs2(v,c);
}

const ll MOD = 1e9 + 7;

ll add(ll a, ll b)
{
    return ((a % MOD) + (b % MOD)) % MOD;
}

ll sub(ll a, ll b)
{
    return ((a % MOD) - (b % MOD) + MOD) % MOD;
}

ll mul(ll a, ll b)
{
    return ((a % MOD) * (b % MOD)) % MOD;
}

void TC() {
    cin >> n;
    for (int i = 1 ; i <= n ; ++ i)
        cin >> vals[i];
    cin >> m;
    for (int i = 1 ; i <= m ; ++ i)
    {
        int u , v;
        cin >> u >> v;
        adj[u].pb(v);
        revAdj[v].pb(u);
    }
    for (int i = 1 ; i <= n ; ++ i)
        if (!vis[i])
            dfs1(i);
    int cnt = 0;
    reverse(all(order));
    for (int i = 0 ; i < n ; ++ i)
        if (comp[order[i]] == -1)
            dfs2(order[i],cnt++);
    vector<vector<int>> comps(cnt);
    for (int i = 1 ; i <= n ; ++ i)
        comps[comp[i]].pb(i);
    ll sum = 0 , numWays = 1;
    for (auto c : comps)
    {
        int mn = inf;
        for (int i : c)
            mn = min(mn,vals[i]);
        int freq = 0;
        for (int i : c)
            freq += vals[i] == mn;
        sum += mn;
        numWays = mul(numWays , freq);
    }
    cout << sum << sp << numWays << nl;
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
