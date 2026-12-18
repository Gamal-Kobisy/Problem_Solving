// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/2242/C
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
    int n , k;
    cin >> n >> k;
    vector<pii>a(1);
    cin >> a[0].sc;
    a[0].fr = 1;
    for (int i = 1; i < n; i++)
    {
        int x;
        cin >> x;
        if (a.back().sc == x) a.back().fr++;
        else a.pb({1 , x});
    }
    sort(allr(a));
    int ans = 0;
    int sz = n;
    int lst = 0;
    for (int i = a.size() - 1; i >= 0; --i)
    {
        int temp = a.back().fr;
        a.back().fr -= lst;
        bool flag = false;
        while (a.back().fr--)
        {
            if (!flag and sz > 0 and sz <= k and ((k - sz) % a.size()) == 0)
            {
                ans++;
                flag = true;
            }
            sz -= a.size();
        }
        lst = temp;
        a.pop_back();
    }
    cout << ans << endl;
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
