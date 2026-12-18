// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://cses.fi/problemset/task/1679/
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
const int N = 2e5 + 5, M = 1e3, LOG = 20, inf = 0x3f3f3f3f;
ll infLL = 0x3f3f3f3f3f3f3f3f;
vector<int>adj[N] , in_deg(N) , ans;
vector<bool>vis(N);
int n , m;

void bfs()
{
    queue<int>q;
    for(int i = 1 ; i <= n ; i++)
    {
        if(not in_deg[i])
            q.emplace(i) , vis[i] = true;
    }
    while(not q.empty())
    {
        int cur = q.front();
        q.pop();
        ans.emplace_back(cur);
        for(int u : adj[cur])
        {
            if(not vis[u])
            {
                in_deg[u]--;
                if(in_deg[u] <= 0)
                    q.emplace(u) , vis[u] = true;
            }
        }
    }
}
void solve() {
    cin >> n >> m;
    for(int i = 0 , a , b ; i < m ; i++)
    {
        cin >> a >> b;
        adj[a].emplace_back(b);
        in_deg[b]++;
    }
    bfs();
    if(ans.size() != n)
        cout << "IMPOSSIBLE" << nl;
    else
    {
        for (int i = 0; i < n; ++i) {
            cout << ans[i] << sp;
        }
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
    ll t = 1;
//     cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}