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
int n , t;
vector<int> coins;
bool found_any = false;

void solve(int idx , int sum , int mask)
{
    if (idx == n)
    {
        if (sum == t)
        {
            found_any = true;
            while (mask)
            {
                int lsb = LSB(mask);
                mask ^= (1 << lsb);
                cout << coins[lsb];
                cout << (mask ? '+' : '\n');
            }
        }
        return;
    }
    if (idx == 0 or coins[idx] != coins[idx - 1] or
        (mask & (1 << (idx - 1))))
        solve(idx + 1, sum + coins[idx], mask | (1 << idx));

    solve(idx + 1, sum, mask);
}

void TC() {
    coins.clear();
    for (int i = 0 , x ; i < n ; i++)
        cin >> x , coins.pb(x);
    sort(allr(coins));
    cout << "Sums of " << t << ":\n";
    found_any = false;
    solve(0 , 0 , 0);
    if (!found_any) {
        cout << "NONE\n";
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
    //     cin >> tc;
    while (cin >> t >> n)
    {
        if (t == n and t == 0) return 0;
        TC();
    }

    return 0;
}
