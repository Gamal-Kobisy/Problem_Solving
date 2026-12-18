// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/2276/E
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
    string s;
    cin >> n >> s;
    vector<int> pos2, pos0, pos5, pos6;
    for (int i = 0; i < n; i++)
    {
        if (s[i] == '0') pos0.pb(i);
        if (s[i] == '2') pos2.pb(i);
        if (s[i] == '5') pos5.pb(i);
        if (s[i] == '6') pos6.pb(i);
    }
    vector<ll> ans(n), pre(n + 1), pre2(n + 1);
    for (int idx = 0; idx < n; idx++)
    {
        auto it = lower_bound(all(pos2), idx);
        if (it == pos2.end()) continue;

        it = lower_bound(all(pos0), *it + 1);
        if (it == pos0.end()) continue;

        it = lower_bound(all(pos2), *it + 1);
        if (it == pos2.end()) continue;

        auto it5 = lower_bound(all(pos5), *it + 1);
        if (it5 == pos5.end()) continue;

        auto it6 = lower_bound(all(pos6), *it + 1);

        int p5 = *it5;
        int p6 = (it6 == pos6.end() ? n : *it6);

        if (p6 <= p5) continue;

        pre[idx] += p6 - p5;
        pre[p5 + 1] -= p6 - p5;

        pre[p5 + 1] += p6;
        pre[p6] -= p6;

        pre2[p5 + 1]--;
        pre2[p6]++;
    }

    for (int i = 1; i < n; i++)
    {
        pre[i] += pre[i - 1];
        pre2[i] += pre2[i - 1];
    }

    for (int idx = 0; idx < n; idx++)
    {
        ll bad = pre[idx] + pre2[idx] * idx;
        ans[idx] = 1LL * (idx + 1) * (n - idx) - bad;
        cout << ans[idx] << sp;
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
