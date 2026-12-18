// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/contest/2257/problem/F2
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
ll n , cnt , q;

struct SEG {
    ll base;
    int dp[10][10];

    SEG() {
        base = 0;
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                dp[i][j] = (i == j ? 0 : inf);
            }
        }
    }

    SEG(ll d, ll s) {
        ll min_val = infLL;
        for (int i = 0; i < cnt; i++) {
            if (i >= d) {
                if (i - d < cnt) min_val = min(min_val, 0ll);
            } else {
                for (int j = 0; j < cnt; j++) {
                    ll dist = d - i + j;
                    ll jumps = (dist + cnt - 1) / cnt;
                    min_val = min(min_val, (jumps - 1) * s);
                }
            }
        }

        this->base = min_val;
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                dp[i][j] = inf;
            }
        }

        for (int i = 0; i < cnt; i++) {
            if (i >= d) {
                if (i - d < cnt) dp[i][i - d] = (int)(0 - min_val);
            } else {
                for (int j = 0; j < cnt; j++) {
                    ll dist = d - i + j;
                    ll jumps = (dist + cnt - 1) / cnt;
                    dp[i][j] = (int)((jumps - 1) * s - min_val);
                }
            }
        }
    }
};

struct segTree {

#define LF 2*x+1
#define RT 2*x+2
#define md (lx+rx)/2

    int n;
    int sz = 1;
    vector<SEG> seg;

    segTree(int n){
        this->n = n;

        while(sz < n)
            sz *= 2;

        seg.assign(2 * sz , SEG());
    }

    // الدمج باستخدام الـ Base Offset Trick
    SEG merge(const SEG &lf , const SEG &rt){
        SEG ret;
        ll combined_base = lf.base + rt.base;

        for (int i = 0; i < cnt; i++) {
            for (int j = 0; j < cnt; j++) {
                ret.dp[i][j] = inf;
            }
        }

        int min_offset = inf;
        for (int i = 0; i < cnt; i++) {
            for (int k = 0; k < cnt; k++) {
                if (lf.dp[i][k] != inf) {
                    for (int j = 0; j < cnt; j++) {
                        if (rt.dp[k][j] != inf) {
                            int val = lf.dp[i][k] + rt.dp[k][j];
                            if (val < ret.dp[i][j]) {
                                ret.dp[i][j] = val;
                            }
                        }
                    }
                }
            }
        }
        for (int i = 0; i < cnt; i++) {
            for (int j = 0; j < cnt; j++) {
                if (ret.dp[i][j] < min_offset) {
                    min_offset = ret.dp[i][j];
                }
            }
        }
        if (min_offset != inf && min_offset > 0) {
            ret.base = combined_base + min_offset;
            for (int i = 0; i < cnt; i++) {
                for (int j = 0; j < cnt; j++) {
                    if (ret.dp[i][j] != inf) {
                        ret.dp[i][j] -= min_offset;
                    }
                }
            }
        } else {
            ret.base = combined_base;
        }

        return ret;
    }

    void build(vector<pll> &v , int x , int lx , int rx){
        if(lx == rx){
            if(lx < n)
                seg[x] = SEG(v[lx].fr , v[lx].sc);
            return;
        }

        build(v , LF , lx , md);
        build(v , RT , md + 1 , rx);

        seg[x] = merge(seg[LF] , seg[RT]);
    }

    void build(vector<pll> &v){
        build(v , 0 , 0 , sz - 1);
    }

    void update(int i , pll val , int x , int lx , int rx){
        if(lx == rx){
            seg[x] = SEG(val.fr , val.sc);
            return;
        }

        if(i <= md)
            update(i , val , LF , lx , md);
        else
            update(i , val , RT , md + 1 , rx);

        seg[x] = merge(seg[LF] , seg[RT]);
    }

    void update(int i , pll val){
        update(i , val , 0 , 0 , sz - 1);
    }

    SEG query(int l , int r , int x , int lx , int rx){
        if(l <= lx && rx <= r)
            return seg[x];

        if(rx < l || lx > r)
            return SEG();

        return merge(
            query(l , r , LF , lx , md),
            query(l , r , RT , md + 1 , rx)
        );
    }

    SEG query(int l , int r){
        return query(l , r , 0 , 0 , sz - 1);
    }

#undef LF
#undef RT
#undef md
};

void TC() {
    cin >> n >> q >> cnt;
    vector<pll>a(n);
    for (int i = 0 ; i < n ; i++) cin >> a[i].fr;
    for (int i = 0 ; i < n ; i++) cin >> a[i].sc;

    segTree tree(n);
    tree.build(a);

    while (q--) {
        char ty;
        cin >> ty;
        if (ty == '?') {
            int l, r;
            cin >> l >> r;
            --l; --r;

            if (l == r) {
                ll dist = a[l].fr - 1;
                ll ans = 0;
                if (dist > 0) {
                    ll jumps = (dist + cnt - 1) / cnt;
                    ans = jumps * a[l].sc;
                }
                cout << ans << nl;
            } else {
                SEG res = tree.query(l, r - 1);
                ll ans = infLL;
                for (int i = 0; i < min(cnt, a[r].fr); i++) {
                    if (res.dp[0][i] == inf) continue;

                    ll dist = a[r].fr - 1 - i;
                    ll cand = 0;
                    if (dist > 0) {
                        ll jumps = (dist + cnt - 1) / cnt;
                        cand = jumps * a[r].sc;
                    }
                    ll real_dp_val = res.base + res.dp[0][i];
                    ans = min(ans, real_dp_val + cand);
                }
                cout << ans << nl;
            }
        } else if (ty == '1') {
            int idx; ll val;
            cin >> idx >> val;
            --idx;
            a[idx].fr = val;
            tree.update(idx, a[idx]);
        } else {
            int idx; ll val;
            cin >> idx >> val;
            --idx;
            a[idx].sc = val;
            tree.update(idx, a[idx]);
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
