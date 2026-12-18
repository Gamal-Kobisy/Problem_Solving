// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/contest/2256/problem/B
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
    int n;
    string s;
    cin >> n >> s;
    int ans = 0;
    for (char c1 : {'0' , '1'})
    {
        if (c1 != s[0] and s[0] != '?') continue;
        for (char c2 : {'0' , '1'})
        {
            if (c2 != s[1] and s[1] != '?') continue;
            string temp = s;
            temp[0] = c1;
            temp[1] = c2;
            bool ok = true;
            for (int i = 2; i < n; i += 2)
            {
                if (temp[i] == '?')
                {
                    temp[i] = temp[i - 2] ^ 1;
                }
                if (temp[i] == temp[i - 2])
                {
                    ok = false;
                }
            }
            for (int i = 3; i < n; i += 2)
            {
                if (temp[i] == '?')
                {
                    temp[i] = temp[i - 2] ^ 1;
                }
                if (temp[i] == temp[i - 2])
                {
                    ok = false;
                }
            }
            if (ok)
                ans++;
        }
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
