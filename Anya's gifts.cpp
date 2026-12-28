// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/gym/103708/problem/A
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
    array<int,LOG> base;
    void init()
    {
        sz = 0;
        for(int i=0;i<LOG;i++) base[i] = 0;
    }

    bool add(int x)
    {
        for (int i = LOG-1; i >= 0; i--)
        {
            if (! ((x >> i) & 1)) continue;
            if (base[i] == 0)
            {
                base[i] = x;
                sz++;
                return true;
            }

            x ^= base[i];
        }
        return false;
    }

    int getMax(int x = 0)
    {
        for (int i = LOG-1; i >= 0; i--)
        {
            if (base[i] == 0) continue;
            if (! ((x >> i) & 1))
            {
                x ^= base[i];
            }
        }
        return x;
    }

};

void TC() {
    int n;
    cin >> n;
    vector<int>a(n);
    XorBasis b;
    b.init();
    int XOR = 0;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        XOR ^= a[i];
    }
    for (int i = 0; i < n; i++) b.add(a[i] & (~XOR));
    cout << XOR  + 2 * b.getMax(0) << endl;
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
