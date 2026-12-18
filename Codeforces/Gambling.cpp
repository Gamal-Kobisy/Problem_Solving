// "ولا تقولن لشيء إني فاعل ذلك غدا"
// "إلا أن يشاء الله واذكر ربك إذا نسيت وقل عسى أن يهديني ربي لأقرب من هذا رشدا"

// LINK : https://codeforces.com/problemset/problem/1692/H
#pragma GCC optimize("O3")
#pragma GCC optimize ("unroll-loops")
#pragma GCC optimize ("Ofast")
#include <bits/stdc++.h>
#pragma GCC target("avx2")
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
#define fi first
#define se second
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

struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        // http://xorshift.di.unimi.it/splitmix64.c
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

struct range{
    ll sum;
    int l , r;
    range(ll s = -infLL, int L = -1, int R = -1) : sum(s), l(L), r(R) {}
    bool operator<(const range& other) const{
        return sum < other.sum;
    }
};

struct segTree{
#define LF 2*x+1
#define RT 2*x+2
#define mid (lx+rx)/2



    struct Node{
        ll sum;
        range ans , pre , suf;
        Node(): sum(0), ans(range()), pre(range()), suf(range()) {}
        Node(ll a, int pos) {
            sum = a;
            ans = pre = suf = range(a, pos, pos);
        }
    };
    int sz;
    vector<Node>seg;


    Node merge(Node lf, Node rt) {
        Node ret;
        ret.sum = lf.sum + rt.sum;

        range candPre = range(lf.sum + rt.pre.sum, lf.pre.l, rt.pre.r);
        ret.pre = max(lf.pre, candPre);

        range candSuf = range(rt.sum + lf.suf.sum, lf.suf.l, rt.suf.r);
        ret.suf = max(rt.suf, candSuf);

        range cross = range(lf.suf.sum + rt.pre.sum, lf.suf.l, rt.pre.r);
        ret.ans = max({lf.ans, rt.ans, cross});

        return ret;
    }

    segTree(int n){
        sz = n;
        seg = vector<Node>(4 * sz + 1);
    }

    void update(int i , int val , int x = 0 , int lx = 0 , int rx = -1){
        if(rx == -1) rx = sz - 1;

        if(lx == rx){
            seg[x] = Node(val , i);
            return;
        }

        if(i <= mid){
            update(i , val , LF , lx , mid);
        }else{
            update(i , val , RT , mid + 1 , rx);
        }
        seg[x] = merge(seg[LF] , seg[RT]);
    }

    Node query(int l , int r , int x = 0 , int lx = 0 , int rx = -1){
        if(rx == -1) rx = sz - 1;
        if(rx < l or lx > r) return Node();
        if(lx >= l and rx <= r) return seg[x];
        return merge(query(l , r , LF , lx , mid) ,
                     query(l , r , RT , mid + 1 , rx));
    }


};


void TC() {
    int n;
    cin >> n;
    vector<int>v(n);
    unordered_map<int , vector<int> , custom_hash>pos;
    for (int i = 0; i < n; ++i) {
        cin >> v[i];
        pos[v[i]].pb(i);
    }
    segTree seg(n);
    for (int i = 0; i < n; ++i) {
        seg.update(i , -1);
    }
    ll ans;
    range ran;
    for(auto [x , arr] : pos){
        for(auto i : arr) seg.update(i , 1);
        range cand = seg.query(0 , n - 1).ans;
        if(ran < cand){
            ans = x;
            ran = cand;
        }
        for(auto i : arr) seg.update(i , -1);
    }
    cout << ans << sp << ran.l + 1 << sp << ran.r + 1 << nl;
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