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
const int N = 250, M = 1e3, LOG = 20, inf = 0x3f3f3f3f;
ll infLL = 0x3f3f3f3f3f3f3f3f;

void TC() {
    int n;
    cin >> n;
    vector<bitset<N>> a(n), basis(n, 0), used(n, 0);
    for (int i = 0; i < n; i++)
    {
        while (true)
        {
            int x;
            cin >> x;
            if (x == -1) break;
            a[i][x - 1] = 1;
        }
        bitset<N> who;
        who[i] = 1;
        for (int b = n - 1; b >= 0; b--)
        {
            if (a[i][b] == 0) continue;
            if (basis[b].none())
            {
                basis[b] = a[i];
                used[b] = who;
                break;
            }

            a[i] ^= basis[b];
            who ^= used[b];
        }
    }
    bitset<N> cur, selected;
    for (int i = n - 1; i >= 0; i--)
    {
        if (cur[i] == 1) continue;
        if (basis[i].none())
        {
            cout << "No solution" << nl;
            return;
        }
        cur ^= basis[i];
        selected ^= used[i];
    }
    for (int i = 0; i < n; i++)
    {
        if (selected[i])
            cout << i + 1 << sp;
    }
    cout << nl;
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
