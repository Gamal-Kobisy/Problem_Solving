// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://cses.fi/problemset/task/3192
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define int ll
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

    int Kth(int k)
    {
        if (k > (1 << sz)) return -1;
        int ans = 0 , c = sz;
        for (int i = LOG - 1 ; i >= 0 ; i--)
        {
            if (basis[i] == 0) continue;
            --c;
            if ((ans >> i) & 1)
            {
                if ((1ll << c) >= k) ans ^= basis[i];
                else k -= (1ll << c);
            }else if ((1ll << c) < k)
            {
                k -= (1ll << c);
                ans ^= basis[i];
            }
        }
        return ans;
    }
};

void TC()
{
    int n , k;
    cin >> n >> k;
    XorBasis basis;
    basis.init();
    for (int i = 0 , x ; i < n ; i++)
    {
        cin >> x;
        basis.add(x);
    }
    int useless = n - basis.sz;
    int freq = 1;
    while (useless)
    {
        if (2ll * freq < k)
        {
            freq *= 2;
            useless--;
        }else
        {
            freq = k;
            break;
        }
    }
    int itr = 1;
    while (k > 0)
    {
        int out = basis.Kth(itr);
        for (int i = 0 ; i < min(freq , k) ; i++) cout << out << sp;
        k -= freq;
        itr++;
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

signed main() {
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
