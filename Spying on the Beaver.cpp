// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/contest/2257/problem/C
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

void TC() {
    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        adj[p].pb(i);
    }

    int m;
    cin >> m;
    vector<bool> is_target(n + 1, false);
    for (int i = 0; i < m; i++) {
        int u;
        cin >> u;
        is_target[u] = true;
    }
    vector<int> cameras;
    auto dfs = [&](auto self, int u) -> bool {
        bool subtree_has_target = is_target[u];
        vector<int> target_children;
        for (int v : adj[u]) {
            if (self(self, v)) {
                target_children.push_back(v);
                subtree_has_target = true;
            }
        }
        if (is_target[u]) {
            for (int v : target_children) {
                cameras.push_back(v);
            }
        } else {
            for (int i = 1; i < (int)target_children.size(); i++) {
                cameras.push_back(target_children[i]);
            }
        }

        return subtree_has_target;
    };
    dfs(dfs, 1);
    cout << cameras.size();
    for (int v : cameras) {
        cout << " " << v;
    }
    cout << "\n";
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
