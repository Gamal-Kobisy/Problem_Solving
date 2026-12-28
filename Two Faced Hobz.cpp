// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/gym/104147/problem/J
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
const int N = 2e5 + 5, M = 1e3, LOG = 30, inf = 0x3f3f3f3f;
ll infLL = 0x3f3f3f3f3f3f3f3f;

struct XorBasis
{
    int sz;
    array<int,LOG> basis;
    void init()
    {
        sz = 0;
        for(int i = 0 ; i < LOG ;i++) basis[i]=0;
    }

    void add(int x)
    {
        while (x)
        {
            int msb = MSB(x);
            if (basis[msb] == 0)
            {
                basis[msb] = x;
                sz++;
                return;
            }
            x ^= basis[msb];
        }
    }
};
void TC()
{
    int n, k;
    cin >> n >> k;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];
    int XOR = 0;
    XorBasis basis;
    basis.init();
    for (int i = 0; i < n; i++)
    {
        XOR ^= a[i];
        basis.add(a[i] ^ b[i]);
    }
    int ans = 0;
    bool ok = true;
    for (int i = LOG - 1; i >= 0; i--)
    {
        if ((k >> i) & 1)
        {
            if (!((XOR >> i) & 1) or basis.basis[i])
            {
                int temp = XOR;

                if ((temp >> i) & 1)
                    temp ^= basis.basis[i];

                for (int j = i - 1; j >= 0; j--)
                {
                    if (basis.basis[j] && !((temp >> j) & 1))
                        temp ^= basis.basis[j];
                }

                ans = max(ans, temp);
            }

            if (!((XOR >> i) & 1))
            {
                if (basis.basis[i])
                    XOR ^= basis.basis[i];
                else
                {
                    ok = false;
                    break;
                }
            }
        }
        else if ((XOR >> i) & 1)
        {
            if (basis.basis[i])
                XOR ^= basis.basis[i];
            else
            {
                ok = false;
                break;
            }
        }
    }
    if (ok)
        ans = max(ans, XOR);
    cout << ans << nl;
}
void file()
{
    freopen("salkan.in", "r", stdin);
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
