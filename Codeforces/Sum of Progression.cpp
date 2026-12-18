// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/1921/F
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
const int SQ = 317;
vector<vector<ll>>pre;
vector<vector<ll>>pre_poly;
vector<ll>a;
int n , q;
void build(){
    pre.assign(n + 1 , vector<ll>(SQ , 0));
    pre_poly.assign(n + 1 , vector<ll>(SQ  , 0));
    for (int d = 1; d < SQ; ++d) {
        for (int i = 0; i < n; ++i) {
            pre[i][d] = a[i];
            pre_poly[i][d] = a[i] * (i / d);
            if(i >= d){
                pre[i][d] += pre[i - d][d];
                pre_poly[i][d] += pre_poly[i - d][d];
            }
        }
    }
}

ll query(int idx , int d , int k){
    if(d >= SQ){
        ll ans = 0;
        for(int i = 0 ; i < k ; i++){
            ans += a[idx  + (i) * d] * (i + 1);
        }
        return ans;
    }else{
        int r = idx + (k - 1) * d;
        ll sum_val = pre[r][d];
        ll mult_val = pre_poly[r][d];
        if (idx >= d) {
            sum_val -= pre[idx - d][d];
            mult_val -= pre_poly[idx - d][d];
        }
        ll ans = mult_val - sum_val * (idx / d - 1);
        return ans;
    }
}

void TC() {
    cin >> n >> q;
    a.assign(n , 0);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    build();
    while(q--){
        int idx , d , k;
        cin >> idx >> d >> k;
        cout << query(--idx , d , k) << sp;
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
     cin >> tc;
    while (tc--)
    {
        TC();
    }

    return 0;
}