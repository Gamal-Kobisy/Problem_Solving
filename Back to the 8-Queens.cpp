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
const int N = 8, M = 1e3, LOG = 20, inf = 0x3f3f3f3f;
ll infLL = 0x3f3f3f3f3f3f3f3f;

int grid[N][N];

int solve(int row , int colMask , int downDiagMask , int upDiagMask , int sum)
{
    if (row == 8) return sum;

    int res = -inf;

    for (int i = 0; i < 8; i++)
    {
        int col = i;
        int downDiag = row - col + 7;
        int upDiag = row + col;

        bool ok = !((1 << col) & colMask)
                and !((1 << downDiag) & downDiagMask)
                and !((1 << upDiag) & upDiagMask);

        if (ok)
        {
            res = max(res,
                solve(row + 1,
                    (1 << col) | colMask,
                    (1 << downDiag) | downDiagMask,
                    (1 << upDiag) | upDiagMask,
                    sum + grid[row][col]));
        }
    }

    return res;
}

void TC(int x , ll tc)
{
    mem(grid, 0);
    grid[x - 1][0] = 1;

    for (int i = 1; i < 8; i++)
    {
        cin >> x;
        grid[x - 1][i] = 1;
    }

    cout << "Case " << tc << ": "
         << 8 - solve(0, 0, 0, 0, 0) << nl;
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
    ll tc = 0;
    int x;
    while (cin >> x)
    {
        TC(x, ++tc);
    }

    return 0;
}
