// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/contest/2257/problem/D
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
    ll s, q;
    cin >> s >> q;
    vector<ll> d;
    d.push_back(0);
    for (ll i = 1; i * i <= s; i++) {
        if (s % i == 0) {
            d.push_back(i);
            if (i * i != s) d.push_back(s / i);
        }
    }
    sort(d.begin(), d.end());
    d.push_back(2e18);
    int k = d.size() - 2;
    vector<ll> h(k + 2, 0);
    for (int i = 1; i <= k; i++) {
        h[i] = s / d[i];
    }
    vector<ll> pref(k + 2, 0);
    for (int i = 1; i <= k; i++) {
        pref[i] = pref[i - 1] + (d[i] - d[i - 1]) * h[i];
    }
    while (q--) {
        ll x, y;
        cin >> x >> y;
        int pos_x = upper_bound(d.begin(), d.end(), x) - d.begin() - 1;
        int pos_y = upper_bound(d.begin(), d.end(), s / y) - d.begin() - 1;
        if (pos_x < pos_y) {
            cout << x * y << '\n';
        } else {
            ll ans = d[pos_y] * y;
            ans += pref[pos_x] - pref[pos_y];
            ans += (x - d[pos_x]) * h[pos_x + 1];
            cout << ans << '\n';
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
    ll tc = 1;
    cin >> tc;
    while (tc--)
    {
        TC();
    }

    return 0;
}
