// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/edu/course/2/lesson/5/2/practice/contest/279653/problem/C
#include <bits/stdc++.h>
#define ll long long
#define nl '\n'
#define sp ' '
#define all(a) a.begin(),a.end()
#define allr(a) a.rbegin(),a.rend()
#define no cout<<"NO\n"
#define yes cout<<"YES\n"
#define ENG_GAMAL ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
using namespace std;
// ————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
const int N = 2e5 + 5, M = 1e3, LOG = 20, inf = 0x3f3f3f3f;
ll infLL = 0x3f3f3f3f3f3f3f3f;
struct SegTree {
#define LF (x*2+1)
#define RT (x*2+2)
#define md ((lx+rx) >> 1)
    vector<int> seg, lazy;
    int sz;

    SegTree(int n) {
        sz = n;
        seg.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
    }

    void propegate(int x, int lx, int rx) {
        if (!lazy[x])return;
        if (lx != rx) {
            lazy[LF] |= lazy[x];
            lazy[RT] |= lazy[x];
        }
        seg[x] |= lazy[x];
        lazy[x] = 0;
    }

    void update(int l, int r, int val, int x = 0, int lx = 0, int rx = -1) {
        if (rx == -1) rx = sz - 1;
        propegate(x, lx, rx);
        if (r < lx or rx < l)return;
        if (l <= lx and rx <= r) {
            lazy[x] = val;
            propegate(x, lx, rx);
            return;
        }
        update(l, r, val, LF, lx, md);
        update(l, r, val, RT, md + 1, rx);
        seg[x] = (seg[LF] & seg[RT]);
    }


    int query(int l, int r, int x = 0, int lx = 0, int rx = -1) {
        if (rx == -1)rx = sz - 1;
        propegate(x, lx, rx);
        if (r < lx or rx < l) return -1;
        if (l <= lx and rx <= r) return seg[x];
        return (query(l, r, LF, lx, md) & query(l, r, RT, md + 1, rx));
    }

#undef md
#undef LF
#undef RT
};

void solve() {
    int n , m;
    cin >> n >> m;
    SegTree tree(n);
    while(m--)
    {
        int op ;
        cin >> op;
        if(op == 1)
        {
            ll l , r , val;
            cin >> l >> r >> val;
            tree.update(l , r - 1 , val);
        }
        else
        {
            int l , r;
            cin >> l >> r;
            cout << tree.query(l , r - 1) << nl;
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
    ll t = 1;
//     cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}