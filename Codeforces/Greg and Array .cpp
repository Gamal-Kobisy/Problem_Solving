// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/296/C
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
    int n , m , k;
    cin >> n >> m >> k;
    vector<ll> a(n) , preOps(m + 2) , ans(n + 2);
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<array<int , 3>> ops(m + 1);
    for (int i = 1; i <= m; i++)
    {
        auto &[l , r , val] = ops[i];
        cin >> l >> r >> val;
    }
    for (int i = 0; i < k; i++)
    {
        int x , y;
        cin >> x >> y;
        preOps[x]++;
        preOps[y + 1]--;
    }
    for (int i = 1; i <= m + 1; i++) preOps[i] += preOps[i - 1];
    for (int i = 1 ; i <= m ; i++)
    {
        auto &[l , r , val] = ops[i];
        ans[l] += val * preOps[i];
        ans[r + 1] -= val * preOps[i];
    }
    for (int i = 1; i <= n; i++) ans[i] += ans[i - 1];
    for (int i = 0 ; i < n ; i++) cout << a[i] + ans[i + 1] << sp;
    cout << endl;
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
