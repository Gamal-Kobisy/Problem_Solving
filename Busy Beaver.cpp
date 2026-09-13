// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/contest/2257/problem/E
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

struct Chunk {
    ll req;
    ll net;
    int floors;
};

void TC() {
    ll n, x;
    cin >> n >> x;
    vector<vector<ll>> a(n), b(n);
    vector<vector<Chunk>> chunks(n);

    for (int i = 0; i < n; i++) {
        int m;
        cin >> m;
        a[i].resize(m);
        b[i].resize(m);
        for (int j = 0; j < m; j++) cin >> a[i][j];
        for (int j = 0; j < m; j++) cin >> b[i][j];
        for (int j = 0; j < m; j++) {
            Chunk c = {a[i][j], b[i][j] - a[i][j], 1};
            while (!chunks[i].empty() && chunks[i].back().net <= 0) {
                Chunk prev = chunks[i].back();
                chunks[i].pop_back();
                c.req = max(prev.req, c.req - prev.net);
                c.net = prev.net + c.net;
                c.floors = prev.floors + c.floors;
            }
            chunks[i].push_back(c);
        }
    }
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    vector<int> ptr(n, 0);
    vector<int> mx(n, 0);

    for (int i = 0; i < n; i++) {
        if (ptr[i] < chunks[i].size() && chunks[i][ptr[i]].net > 0) {
            pq.push({chunks[i][ptr[i]].req, i});
        }
    }

    while (!pq.empty()) {
        auto [req, i] = pq.top();
        if (x < req) break;
        pq.pop();
        x += chunks[i][ptr[i]].net;
        mx[i] += chunks[i][ptr[i]].floors;
        ptr[i]++;

        if (ptr[i] < chunks[i].size() && chunks[i][ptr[i]].net > 0) {
            pq.push({chunks[i][ptr[i]].req, i});
        }
    }

    pll ans = {-1, -1};
    for (int i = 0; i < n; i++) {
        ll temp_x = x;
        int current_floors = mx[i];

        for (int j = mx[i]; j < a[i].size(); j++) {
            if (temp_x >= a[i][j]) {
                temp_x += b[i][j] - a[i][j];
                current_floors++;
            } else {
                break;
            }
        }
        ans = max(ans, {current_floors, -(i + 1)});
    }
    cout << ans.fr << sp << -ans.sc << nl;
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