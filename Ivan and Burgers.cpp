// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/1100/F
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

struct XorBasis
{
    int sz;
    array<int , LOG> basis , closest;

    void init()
    {
        sz = 0;
        for (int i = 0; i < LOG; i++)
            basis[i] = 0 , closest[i] = -1;
    }

    void add(int x , int ix)
    {
        for (int i = LOG - 1; i >= 0; i--)
        {
            if (! ((x >> i) & 1)) continue;
            if (closest[i] < ix)
            {
                swap(closest[i], ix);
                swap(basis[i], x);
                if (x == 0) return;
            }
            x ^= basis[i];
        }
    }
};

void TC() {
    int n;
    cin >> n;
    vector<int> a(n);
    XorBasis basis;
    vector<XorBasis> pre(n);
    basis.init();
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        basis.add(a[i] , i);
        pre[i] = basis;
    }
    int q;
    cin >> q;
    while (q--)
    {
        int l ,r;
        cin >> l >> r;
        --l , --r;
        int ans = 0;
        for (int i = LOG - 1; i >= 0; i--)
        {
            if (pre[r].basis[i] == 0) continue;
            if (pre[r].closest[i] < l) continue;
            if ((ans >> i) & 1) continue;
            ans ^= pre[r].basis[i];
        }
        cout << ans << nl;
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
    while (tc--)
    {
        TC();
    }

    return 0;
}
