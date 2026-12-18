// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/1849/E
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
    vector<int>a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    set<pii> cur;
    cur.insert({-1, 0});
    cur.insert({-1, 1});
    stack<pii> minSt, maxSt;
    minSt.push({-1, -1});
    maxSt.push({n, -1});
    ll len = 0, ans = 0;
    for (int r = 0; r < n; ++r) {
        int x = a[r];
        while (minSt.top().fr > x) {
            int pos = minSt.top().sc;
            auto me  = cur.lower_bound({pos, 0});
            auto prv = prev(me);
            auto nxt = next(me);
            len -= me->fr - prv->fr;
            if (nxt != cur.end() && nxt->sc == 0)
                len += nxt->fr - prv->fr;
            cur.erase(me);
            minSt.pop();
        }
        len += r - cur.rbegin()->fr;
        cur.insert({r, 0});
        minSt.push({x, r});
        while (maxSt.top().fr < x) {
            int pos = maxSt.top().sc;
            auto me  = cur.lower_bound({pos, 1});
            auto prv = prev(me);
            auto nxt = next(me);
            if (nxt != cur.end() && nxt->sc == 0)
                len += me->fr - prv->fr;
            cur.erase(me);
            maxSt.pop();
        }
        cur.insert({r, 1});
        maxSt.push({x, r});
        ans += len;
    }
    cout << ans - n << nl;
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