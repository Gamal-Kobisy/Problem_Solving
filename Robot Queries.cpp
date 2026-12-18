// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/1902/D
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
    int n, q;
    string s;
    cin >> n >> q >> s;
    vector<pii> pos(n + 1);
    map<pii, vector<int>> mp;
    mp[{0, 0}].pb(0);
    for (int i = 1; i <= n; i++) {
        pos[i] = pos[i - 1];
        if (s[i - 1] == 'U') pos[i].sc++;
        if (s[i - 1] == 'D') pos[i].sc--;
        if (s[i - 1] == 'R') pos[i].fr++;
        if (s[i - 1] == 'L') pos[i].fr--;
        mp[pos[i]].pb(i);
    }

    auto check = [&](int x, int y, int l, int r) {
        pii p = {x, y};

        if (!mp.count(p)) return false;

        auto &v = mp[p];
        auto it = lower_bound(all(v), l);

        return it != v.end() && *it <= r;
    };

    while (q--) {
        int x, y, l, r;
        cin >> x >> y >> l >> r;

        bool ok = false;
        if (check(x, y, 0, l - 1))
            ok = true;
        if (check(x, y, r, n))
            ok = true;
        int xx = pos[l - 1].fr + pos[r].fr - x;
        int yy = pos[l - 1].sc + pos[r].sc - y;
        if (check(xx, yy, l - 1, r))
            ok = true;

        ok ? yes : no;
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
    ll tc = 1;
    // cin >> tc;
    while (tc--)
    {
        TC();
    }

    return 0;
}
