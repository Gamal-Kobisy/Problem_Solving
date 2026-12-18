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
int n , m;
string words[105] , rules[1005];

void solve(int idx1 , int idx2 , string res)
{
    if (idx1 == m) return;
    if (idx2 == rules[idx1].size())
    {
        cout << res << nl;
        solve(idx1 + 1, 0, "");
        return;
    }
    if (rules[idx1][idx2] == '0')
    {
        for (int i = 0; i <= 9; ++i)
        {
            solve(idx1 , idx2 + 1, res + to_string(i));
        }
    }else
    {
        for (int i = 0; i < n; ++i)
        {
            solve(idx1 , idx2 + 1, res + words[i]);
        }
    }
}

void TC() {
    for (int i = 0 ; i < n ; i++)
    {
        cin >> words[i];
    }
    cin >> m;
    for (int i = 0 ; i < m ; i++)
    {
        cin >> rules[i];
    }
    cout << "--\n";
    for (int i = 0 ; i < m ; i++)
    {
        solve(i, 0 , "");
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
    while (cin >> n)
    {
        TC();
    }

    return 0;
}
