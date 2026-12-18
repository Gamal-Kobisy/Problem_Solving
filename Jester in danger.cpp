// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/gym/104603/problem/J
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
int n , m , k;
vector<int> adj[N] , minPathAdj[N];
vector<bool> criticalEdge(M);
map<pii , int>EdgeId;

void dfs(int u)
{
    for(int v : minPathAdj[u])
    {
        criticalEdge[EdgeId[{u , v}]] = true;
        dfs(v);
    }
}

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
    cin >> n >> m >> k;
    for (int i = 0 ; i < m ; i++)
    {
        int u , v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
        EdgeId[{u , v}] = EdgeId[{v , u}] = i;
    }
    vector<ll>dist(n + 1 , infLL);
    queue<int> q;
    dist[1] = 0;
    q.push(1);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int v : adj[u])
        {
            if (dist[v] == infLL)
            {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
            if (dist[v] == dist[u] + 1)
            {
                minPathAdj[v].pb(u);
            }
        }
    }
    dfs(n);
    // for (int i = 0 ; i < m ; i++)
    // {
    //     cout << i << sp << criticalEdge[i] << endl;
    // }
    vector<int>toDel(k);
    vector<bool>keep(n + 1 , true);
    for (int i = 0 ; i < k ; i++)
    {
        cin >> toDel[i];
        keep[toDel[i]] = false;
    }
    DSU dsu(n + 1);
    int critical = -1;
    map<pii , bool>used;
    for (int i = 1 ; i <= n ; i++)
    {
        if (keep[i])
        {
            for (int j : adj[i])
            {
                if (not keep[j]) continue;
                if (not criticalEdge[EdgeId[{i , j}]]) continue;
                used[{i , j}] = used[{j , i}] = true;
                if (dsu.merge(i, j))
                {
                    if (dsu.same(1, n))
                    {
                        critical = dist[n] - 1;
                    }
                }else if (not used[{i , j}])
                {
                    critical--;
                }
            }
        }
    }
    reverse(all(toDel));
    vector<int>ans{critical};
    for (int i : toDel)
    {
        keep[i] = true;
        for (int j : adj[i])
        {
            if (not keep[j]) continue;
            if (not criticalEdge[EdgeId[{i , j}]]) continue;
            if (dsu.merge(i, j))
            {
                if (dsu.same(1, n))
                {
                    critical = dist[n] - 1;
                }
            }else
            {
                critical--;
            }
        }
        ans.pb(critical);
    }
    reverse(all(ans));
    for (int i : ans) cout << i << sp;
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
    //     cin >> tc;
    while (tc--)
    {
        TC();
    }

    return 0;
}
