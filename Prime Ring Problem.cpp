// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK :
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
int n;

bool isPrime(int x)
{
    if (x < 2) return false;

    for (int i = 2; i * i <= x; i++)
        if (x % i == 0) return false;
    return true;
}

void solve(int lst , int mask , vector<int> ans)
{
    if (ans.size() == n)
    {
        if (isPrime(ans.front() + ans.back()))
        {
            for (int i = 0; i < ans.size(); i++)
            {
                if (i) cout << sp;
                cout << ans[i];
            }
            cout << nl;
        }
        return;
    }

    for (int i = 1 ; i <= n ; i++)
    {
        if (mask & (1 << i)) continue;
        if (isPrime(lst + i))
        {
            ans.pb(i);
            solve(i, mask | (1 << i), ans);
            ans.pop_back();
        }
    }
}

void TC(int tc) {
    if (tc > 1) cout << nl;
    cout << "Case " << tc << ":\n";
    solve(1, 2, {1});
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
    while (cin >> n)
    {
        TC(tc++);
    }

    return 0;
}
