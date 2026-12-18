// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/1316/E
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
const int N = 1e5 + 5, M = 1e3, LOG = 20, inf = 0x3f3f3f3f;
ll infLL = 0x3f3f3f3f3f3f3f3f;

void TC() {
    int n , p , k;
    cin >> n >> p >> k;
    vector<int> a(n);
    for(int i = 0 ; i < n ; i++) cin >> a[i];
    vector<vector<int>> b(n , vector<int>(p));
    for (int i = 0 ; i < n ; i++)
    {
        for (int j = 0 ; j < p ; j++)
        {
            cin >> b[i][j];
        }
    }
    vector<int> order(n);
    iota(all(order), 0);
    sort(all(order), [&](int x, int y) {
        return a[x] > a[y];
    });
    vector<int> aa = a;
    vector<vector<int>> bb = b;
    for (int i = 0 ; i < n ; i++) {
        a[i] = aa[order[i]];
        b[i] = bb[order[i]];
    }
    vector<vector<ll>> memo(n , vector<ll>((1 << p), -inf));
    memo[0][0] = (k > 0 ? a[0] : 0);
    for (int pos = 0 ; pos < p ; pos++)
    {
        memo[0][(1 << pos)] = b[0][pos];
    }
    for (int idx = 1 ; idx < n ; idx++)
    {
        for (int mask = 0 ; mask < (1 << p) ; mask++)
        {
            memo[idx][mask] = memo[idx - 1][mask];

            if (memo[idx - 1][mask] != -inf && idx - Ones(mask) < k)
                memo[idx][mask] += a[idx];

            for (int pos = 0 ; pos < p ; pos++)
            {
                if (!(mask & (1 << pos))) continue;
                if (memo[idx - 1][mask ^ (1 << pos)] == -inf) continue;

                memo[idx][mask] = max(memo[idx][mask],
                                memo[idx - 1][mask ^ (1 << pos)] + b[idx][pos]);
            }
        }
    }
    cout << memo[n - 1][(1 << p) - 1] << endl;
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
