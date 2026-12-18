// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK :
#include <bits/stdc++.h>
#define ll long long
#define int ll
#define nl '\n'
#define sp ' '
#define all(a) a.begin(),a.end()
#define allr(a) a.rbegin(),a.rend()
#define no cout<<"NO\n"
#define yes cout<<"YES\n"
#define imp cout<<"IMPOSSIBLE\n"
#define ENG_GAMAL ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
using namespace std;
// ————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
const int N = 1e4 + 5, M = 1e3, LOG = 20, inf = 0x3f3f3f3f;
ll infLL = 0x3f3f3f3f3f3f3f3f;
int n , k , a[N];
bool dp[N][105] , vis[N][105];

bool solve(int idx, int rem) {
    rem = ((rem % k) + k) % k;
    if (idx == n) return rem == 0;
    if (vis[idx][rem]) return dp[idx][rem];
    vis[idx][rem] = true;
    if (solve(idx + 1, (rem + a[idx]) % k))
        return dp[idx][rem] = true;
    if (solve(idx + 1, (rem - a[idx]) % k))
        return dp[idx][rem] = true;
    return dp[idx][rem] = false;
}
void file()
{
#ifndef ONLINE_JUDGE
    freopen("Input.txt", "r", stdin);
    freopen("Output.txt", "w", stdout);
    freopen("Error.txt", "w", stderr);
#endif
}

signed main() {
    file();
    ENG_GAMAL
// test-independent code ——————————————————————
// ————————————————————————————————————————————
    ll t = 1;
     cin >> t;
    while (t--)
    {
        cin >> n >> k;
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < 105; ++j) {
                vis[i][j] = false;
            }
        }
        if(solve(0 , 0))
            cout << "Divisible" << nl;
        else
            cout << "Not divisible" << nl;
    }

    return 0;
}