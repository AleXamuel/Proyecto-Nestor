#include<bits/stdc++.h>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/assoc_container.hpp>
using namespace std;
using namespace __gnu_pbds;
template<typename T>
using ordered_set = tree<T, null_type, less<>, rb_tree_tag, tree_order_statistics_node_update>;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
#define rand(l,r) uniform_int_distribution<int>(l, r)(rng)
#define ll long long
#define ull unsigned ll
#define For(i, a, b) for (int i = a; i < b; i++)
#define Rfor(i, a, b) for (int i = a; i >= b; i--)
#define all(A) A.begin(), A.end()
#define rall(A) A.rbegin(),A.rend()
#define ln "\n"
#define sz(A) (int) A.size()
#define Pair pair<ll,ll>
#define mk(a,b) make_pair(a,b)
#define DBG(x) cerr << #x << " = " << (x) << endl
#define DBGV(V) cerr << #V << " = "; for (const auto &i : V) cerr << i << " "; cerr << endl
#define DBGA(A,l,r) cerr << #A << " = "; For(i,l,r) cerr << A[i] << " "; cerr << endl
#define DBGP(P) cerr<<#P<<" =("<<P.first<<","<<P.second<<")"<<endl
#define DBGM(M) cerr<<#M<<" = "; for(const auto &e:M) cerr<<"("<<e.first<<","<<e.second<<")"<<", ";cerr<<endl
#define RAYA cerr << " ============================ " << endl

const ll INF = 2e18;

struct node {
    ll mx = 0;
    ll mn = 0;
    ll lazy = 0;
    int left = -1;
    int right = -1;
};

struct SparseSegtree {
    vector<node> t;
    ll n;
    int timer;

    SparseSegtree(ll N, int q) {
        this->n = N;
        t.reserve(q * 120);
        t.emplace_back();
        timer = 0;
    }

    void update(ll l, ll r, int val) {
        update(0, 0, n - 1, l, r, val);
    }

    Pair query(ll l, ll r) {
        return query(0, 0, n - 1, l, r);
    }

    Pair combine(Pair l,Pair r) {
        return {max(l.first, r.first), min(l.second, r.second)};
    }

    void push(int v) {
        if (t[v].lazy != 0) {
            t[t[v].left].mx += t[v].lazy;
            t[t[v].left].mn += t[v].lazy;
            t[t[v].right].mx += t[v].lazy;
            t[t[v].right].mn += t[v].lazy;
            t[t[v].left].lazy += t[v].lazy;
            t[t[v].right].lazy += t[v].lazy;
            t[v].lazy = 0;
        }
    }

    void create(int v) {
        if (t[v].left == -1) {
            t[v].left = ++timer;
            t.emplace_back();
        }
        if (t[v].right == -1) {
            t[v].right = ++timer;
            t.emplace_back();
        }
    }

    void update(int v, ll tl, ll tr, ll l, ll r, int val) {
        if (r < tl || l > tr)
            return;
        if (l <= tl && tr <= r) {
            t[v].mx += val;
            t[v].mn += val;
            t[v].lazy += val;
        } else {
            create(v);
            push(v);
            ll mid = (tl + tr) / 2;
            update(t[v].left, tl, mid, l, r, val);
            update(t[v].right, mid + 1, tr, l, r, val);
            Pair cur = combine({t[t[v].left].mx, t[t[v].left].mn}, {t[t[v].right].mx, t[t[v].right].mn});
            t[v].mx = cur.first;
            t[v].mn = cur.second;
        }
    }

    Pair query(int v, ll tl, ll tr, ll l, ll r) {
        if (r < tl || l > tr)
            return {0, INF};
        if ((l <= tl && tr <= r) || t[v].left == -1)
            return {t[v].mx, t[v].mn};
        push(v);
        ll mid = (tl + tr) / 2;
        return combine(query(t[v].left, tl, mid, l, r), query(t[v].right, mid + 1, tr, l, r));
    }
};
