// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/2248/D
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
    cin >> n >> q;
    string s, t;
    cin >> s >> t;
    vector<vector<int>> freq1(n + 1, {0, 0});
    vector<vector<int>> freq2(n + 1, {0, 0});
    vector<int> same(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        same[i] = same[i - 1] + (s[i - 1] == t[i - 1]);

        freq1[i][0] = freq1[i - 1][0] + (s[i - 1] == '0');
        freq1[i][1] = freq1[i - 1][1] + (s[i - 1] == '1');

        freq2[i][0] = freq2[i - 1][0] + (t[i - 1] == '0');
        freq2[i][1] = freq2[i - 1][1] + (t[i - 1] == '1');
    }
    while (q--) {
        int l, r;
        cin >> l >> r;
        int cnt1 = freq1[r][0] - freq1[l - 1][0];
        int cnt3 = freq2[r][0] - freq2[l - 1][0];
        int matches = same[r] - same[l - 1];

        if (matches >= abs(cnt1 - cnt3)) yes;
        else no;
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
