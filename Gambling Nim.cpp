// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/contest/662/problem/A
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
const int N = 2e5 + 5, M = 1e3, LOG = 60, inf = 0x3f3f3f3f;
ll infLL = 0x3f3f3f3f3f3f3f3f;

struct XorBasis
{
    int sz;
    array<int , LOG> basis;

    void init()
    {
        sz = 0;
        for (int i = 0; i < LOG; i++) basis[i] = 0;
    }

    void add(int x)
    {
        for (int i = LOG - 1; i >= 0; i--)
        {
            if (! ((x >> i) & 1)) continue;
            if (basis[i] == 0)
            {
                basis[i] = x;
                sz++;
                return;;
            }
            x ^= basis[i];
        }
    }

    bool can(int x)
    {
        for (int i = LOG - 1; i >= 0; i--)
        {
            if (!((x >> i) & 1)) continue;

            if (basis[i] == 0) return false;

            x ^= basis[i];
        }

        return true;
    }
};

ll gcd(ll a, ll b) {
    while (b != 0) {
        ll temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

ll gcd_vector(const vector<ll>& vec) {
    ll result = vec[0];
    for (size_t i = 1; i < vec.size(); ++i) {
        result = gcd(result, vec[i]);
        if (result == 1) {
            return 1;
        }
    }
    return result;
}

void TC()
{
    int n;
    cin >> n;
    vector<int>a(n) , b(n);
    int XOR = 0;
    XorBasis basis;
    basis.init();
    for (int i = 0; i < n; i++)
    {
        cin >> a[i] >> b[i];
        XOR ^= a[i];
        basis.add(a[i] ^ b[i]);
    }
    if (!basis.can(XOR))
    {
        cout << "1/1" << nl;
    }
    else
    {
        ll den = (1ll << basis.sz);
        ll nem = den - 1;

        ll g = gcd(nem, den);

        cout << nem / g << '/' << den / g << nl;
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
