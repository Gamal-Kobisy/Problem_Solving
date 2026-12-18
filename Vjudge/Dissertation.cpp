// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://vjudge.net/problem/QOJ-7332
#include <bits/stdc++.h>
#define ll long long
#define int ll
#define nl '\n'
#define sp ' '
#define all(a) a.begin(),a.end()
#define allr(a) a.rbegin(),a.rend()
#define no cout<<"NO\n"
#define yes cout<<"YES\n"
#define imp cout<<"IMPOSSIBLE\n"
#define ENG_GAMAL ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
using namespace std;
// ————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
const int N = 2e5 + 5, M = 1e3, LOG = 20, inf = 0x3f3f3f3f;
ll infLL = 0x3f3f3f3f3f3f3f3f;
string s , t;
int n , m;
vector<vector<int>>last_idx , memo;
vector<vector<bool>>vis;
int calc(int i , int len){
    if(len == 0) return n;
    if(i == m) return -1;
    int &ret = memo[i][len];
    if(vis[i][len]) return ret;
    vis[i][len] = true;
    ret = calc(i + 1, len);
    int mxIndex = calc(i + 1, len - 1);
    if(mxIndex > 0 && last_idx[mxIndex - 1][t[i] - 'a'] != -1) {
        ret = max(ret, last_idx[mxIndex - 1][t[i] - 'a']);
    }
    return ret;
}
void solve() {
    cin >> s >> t;
    n = s.size() , m = t.size();
    memo = vector<vector<int>>(m + 1 , vector<int>(m + 1));
    vis = vector<vector<bool>>(m + 1 , vector<bool>(m + 1));
    last_idx = vector<vector<int>>(n , vector<int>(26 , -1));
    last_idx[0][s[0] - 'a'] = 0;
    for (int i = 1; i < n; ++i) {
        last_idx[i] = last_idx[i - 1];
        last_idx[i][s[i] - 'a'] = i;
    }
    for(int len = m; len >= 0; len--) {
        if(calc(0, len) >= 0) {
            cout << len << nl;
            return;
        }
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
     cin >> tc;
    while (tc--)
    {
        solve();
    }

    return 0;
}