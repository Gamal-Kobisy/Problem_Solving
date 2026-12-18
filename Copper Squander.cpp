// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/2275/G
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

struct DSU{
    vector<int>par , sz;

    DSU(int n) : par(n) , sz(n , 1) {iota(all(par) , 0);}

    int find(int x){
        if(x == par[x]) return x;
        else return par[x] = find(par[x]);
    }

    bool same(int x , int y){
        return find(x) == find(y);
    }

    bool merge(int x , int y){
        x = find(x);
        y = find(y);
        if(same(x , y)) return false;
        if(sz[x] > sz[y]) swap(x , y);
        sz[y] += sz[x];
        par[x] = y;
        return true;
    }
};


void TC() {
    int n, m, q;
    cin >> n >> m >> q;

    vector<array<int, 3>> edges(m);
    for (auto &[w, u, v] : edges)
    {
        cin >> u >> v >> w;
    }

    sort(all(edges));

    DSU dsu(n + 1);
    ll fixed = 0;
    vector<ll> pre;
    for (auto &[w, u, v] : edges)
    {
        if (dsu.merge(u, v))
        {
            pre.pb(w);
        }
        else
        {
            fixed += w;
        }
    }
    reverse(all(pre));
    for (int i = 1; i < pre.size(); i++)
        pre[i] += pre[i - 1];
    int cnt = 0;
    for (int i = 1; i <= n; i++)
    {
        if (dsu.find(i) == i) cnt++;
    }
    cnt--;
    auto calc = [&](ll l, ll r)
    {
        ll lf = l * (l - 1) / 2;
        ll rf = r * (r + 1) / 2;
        return rf - lf;
    };
    while (q--)
    {
        ll x;
        cin >> x;
        ll cost = fixed - calc(1, cnt) * x;
        int lo = 0, hi = (int)pre.size() - 1;
        int ans = -1;
        while (lo <= hi)
        {
            int md = (lo + hi) / 2;
            ll w = pre[md] - (md ? pre[md - 1] : 0);
            if (w >= 1ll * (cnt + md + 1) * x)
            {
                lo = md + 1;
                ans = md;
            }
            else
            {
                hi = md - 1;
            }
        }
        if (ans >= 0)
        {
            cost += pre[ans] - calc(cnt + 1, cnt + ans + 1) * x;
        }
        cout << cost << sp;
    }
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
