// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://cses.fi/problemset/task/1678
#include <bits/stdc++.h>
#define ll long long
#define nl '\n'
#define sp ' '
#define all(a) a.begin(),a.end()
#define allr(a) a.rbegin(),a.rend()
#define no cout<<"NO\n"
#define yes cout<<"YES\n"
#define ENG_GAMAL ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
using namespace std;
// ————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
const int N = 1e5 + 5, M = 1e3, LOG = 20, inf = 0x3f3f3f3f;
ll infLL = 0x3f3f3f3f3f3f3f3f;
int n , m;
vector<int>adj[N] , parent(N);
vector<bool>vis(N) , ancs(N);

void dfs(int v , int par)
{
    vis[v] = true;
    ancs[v] = true;
    parent[v] = par;
    for(int u : adj[v])
    {
        if(ancs[u])
        {
            vector<int>ans{u};
            ll curr = v;
            while(curr != u)
            {
                ans.emplace_back(curr);
                curr = parent[curr];
            }
            cout << ans.size() + 1 << nl;
            cout << ans[0] << sp;
            for (int i = ans.size() - 1; i >= 0; i--) {
                cout << ans[i] << sp;
            }
            exit(0);
        }
        if(!vis[u])
            dfs(u , v);
    }
    ancs[v] = false;
}
void solve() {
    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int a , b;
        cin >> a >> b;
        adj[a].emplace_back(b);
    }
    for (int i = 1; i <= n; ++i) {
        if(!vis[i])
            dfs(i , -1);
    }
    cout << "IMPOSSIBLE" << nl;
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
    ll t = 1;
//     cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}