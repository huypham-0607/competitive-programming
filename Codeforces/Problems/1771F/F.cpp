/* What's the difference between a baby boomer and a matter baby? */
#include <bits/stdc++.h>

#define TEXT ""

using namespace std;

#define pb push_back
#define mkpr make_pair
#define eb emplace_back
#define endl "\n"
#define ffor(i, a, b) for(int i = a; i <= (b); ++i)
#define rfor(i, a, b) for(int i = a; i >= (b); --i)
#define frep(i, a, b) for(int i = a; i < (b); ++i)
#define rrep(i, a, b) for(int i = a; i > (b); --i)
#define feach(x, a) for (auto& x : (a))
#define all(x) (x).begin(),(x).end()
#define fi first
#define se second

typedef int int2;
// #define int long long

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll,ll> pll;
typedef pair<double,double> pdd;

mt19937_64 mt(chrono::high_resolution_clock::now().time_since_epoch().count());

ll rd(ll l, ll r) {
    return uniform_int_distribution<ll>(l,r)(mt);
}

void prans(bool answer = true) { cout << (answer ? "YES\n" : "NO\n"); }
void prno() { cout << "NO\n"; }
void pryes() { cout << "YES\n"; }

template<class T, class U> bool minimize(T& a, const U& b) { return b < a ? (a = b, true) : false; }
template<class T, class U> bool maximize(T& a, const U& b) { return a < b ? (a = b, true) : false; }

namespace dbg_ {
    template<class> inline constexpr bool always_false_v = false;

    template<class T, class = void> struct streamable_ : std::false_type {};
    template<class T> struct streamable_<T, std::void_t<decltype(std::declval<std::ostream&>() << std::declval<const T&>())>> : std::true_type {};

    template<class T> struct is_pair_ : std::false_type {};
    template<class A, class B> struct is_pair_<std::pair<A, B>> : std::true_type {};

    template<class T, class = void> struct iterable_ : std::false_type {};
    template<class T> struct iterable_<T, std::void_t<decltype(std::begin(std::declval<const T&>())), decltype(std::end(std::declval<const T&>()))>> : std::true_type {};

    template<class T, class = void> struct derefable_ : std::false_type {};
    template<class T> struct derefable_<T, std::void_t<decltype(*std::declval<const T&>()), decltype(++std::declval<T&>())>> : std::true_type {};

    // types that consume the NEXT argument as their end: raw pointers (except char*) and iterators
    template<class T> inline constexpr bool wants_end_v =
        (std::is_pointer_v<T> && !std::is_same_v<std::remove_cv_t<std::remove_pointer_t<T>>, char>) ||
        (derefable_<T>::value && !streamable_<T>::value && !iterable_<T>::value);

    template<class T> void pr(const T& x);

    template<class A, class B> void pr_rng(A f, B l) {
        std::cerr << '[';
        bool sep = false;
        for (A it = f; it != l; ++it) { if (sep) std::cerr << ", "; sep = true; pr(*it); }
        std::cerr << ']';
    }

    template<class T> void pr(const T& x) {
        if constexpr (is_pair_<T>::value) { std::cerr << '('; pr(x.first); std::cerr << ", "; pr(x.second); std::cerr << ')'; }
        else if constexpr (std::is_array_v<T> && !std::is_same_v<std::remove_extent_t<T>, char>) pr_rng(std::begin(x), std::end(x));
        else if constexpr (streamable_<T>::value) std::cerr << x;
        else if constexpr (iterable_<T>::value) pr_rng(std::begin(x), std::end(x));
        else static_assert(always_false_v<T>, "dbg: type is not printable");
    }

    inline void go() { std::cerr << '\n'; }
    template<class T, class... R> void go(const T& x, const R&... r);

    template<class P, class Q, class... R> void go_rng(const P& f, const Q& l, const R&... r) {
        static_assert(wants_end_v<Q>, "dbg: a pointer/iterator must be followed by the matching end pointer/iterator");
        pr_rng(f, l);
        if constexpr (sizeof...(R)) std::cerr << ' ';
        go(r...);
    }

    template<class T, class... R> void go(const T& x, const R&... r) {
        if constexpr (std::is_array_v<T>) go(+x, r...);              // decay arrays to pointers
        else if constexpr (wants_end_v<T>) {
            static_assert(sizeof...(R) >= 1, "dbg: a pointer/iterator must be followed by the matching end pointer/iterator");
            if constexpr (sizeof...(R) >= 1) go_rng(x, r...);
        } else {
            pr(x);
            if constexpr (sizeof...(R)) std::cerr << ' ';
            go(r...);
        }
    }
} // namespace dbg_

template<class... Args> void dbg(const Args&... args) { dbg_::go(args...); }
#define dbgl(...) (std::cerr << "[" #__VA_ARGS__ "] = ", dbg(__VA_ARGS__))

// Constants
const int N = 2e5+10;
const int INF = 1e9+7;
const int MD = 1e9+7; //998244353;
const long long LLINF = 1e18+3;

const bool MULTI_TEST = false;

//Starts here

int n,m,q;
vector<int> nen;
ll hash_value[N];
vector<int> breakpoints[N];
int a[N];

struct SegmentTree{
    int n;
    vector<vector<pair<int,ll>>> IT;

    void init(int _n) {
        n = _n;
        IT.clear();
        IT.resize(n*4+10, vector<pair<int,ll>>());
        build(1,1,n);
    }

    bool query(int idx, int left_bound, int right_bound) {
        auto it_left = upper_bound(all(IT[idx]), make_pair(left_bound-1, (1LL<<62)));
        auto it_right = upper_bound(all(IT[idx]), make_pair(right_bound, (1LL<<62)));

        ll l = (--it_left) -> se;
        ll r = (--it_right) -> se;

        return ((l^r)); 
    }

    void build(int idx, int l, int r){
        vector<pair<int,ll>> events;
        for (int i=l; i<=r; i++){
            for (auto pos:breakpoints[i]) {
                events.push_back({pos, hash_value[i]});
            }
        }

        sort(all(events));
        ll prefix = 0;
        
        // cerr << idx << " " << l << " " << r << endl;

        IT[idx].push_back({0,0LL});
        for (auto [pos,val]:events) {
            prefix ^= val;
            IT[idx].push_back(make_pair(pos, prefix));
            // cerr << pos << " " << prefix << endl;
        }
        
        if (l==r){
            return;
        }
        
        int mid = (l+r)/2;
        build(idx*2,l,mid);
        build(idx*2+1,mid+1,r);
    }

    int getVal(int idx, int l, int r, int left_range, int right_range){
        // cerr << l << " " << r << " " << left_range << " " << right_range << endl;
        if (l==r) {
            if (query(idx, left_range, right_range)) return l;
            return 0;
        }

        int mid = (l+r)/2;
        // cerr << query(idx*2, left_range, right_range) << endl;
        if (query(idx*2, left_range, right_range)) return getVal(idx*2, l, mid, left_range, right_range);
        return getVal(idx*2+1, mid+1, r, left_range, right_range);        
    }
} IT;



void solve(){
    cin >> n;
    nen.clear(); nen.push_back(0);
    for (int i=1; i<=n; i++){
        cin >> a[i];
        nen.push_back(a[i]);
    }
    sort(all(nen)); nen.resize(unique(all(nen)) - nen.begin());
    m = nen.size()-1;
    for (int i=1; i<=n; i++){
        a[i] = lower_bound(all(nen), a[i]) - nen.begin();
        breakpoints[a[i]].push_back(i);
    }

    // for (auto x:nen) {
    //     cerr << x << " ";
    // }
    // cerr << endl;

    for (int i=1; i<=m; i++){
        hash_value[i] = rd(1LL,(1LL<<62)-1);
    }
    // ffor(i,1,m) cerr << hash_value[i] << " "; cerr << endl;
    IT.init(m);
    
    cin >> q;
    int prev_ans = 0;
    for (int i=1; i<=q; i++){
        int x,y; cin >> x >> y;
        int l = (prev_ans ^ x);
        int r = (prev_ans ^ y);
        // cerr << l << " " << r << endl;
        if (l <= 0 || n < l || r <= 0 || n < r) return;
        if (l > r) return;
        int ans = nen[IT.getVal(1,1,m,l,r)];
        cout << ans << endl;
        prev_ans = ans;
    }
}

/* Cat memes */
signed main(){
    cin.tie(0) -> sync_with_stdio(0);
    if (fopen(TEXT".inp","r")){ freopen(TEXT".inp","r",stdin); freopen(TEXT".out","w",stdout); }

    int test_count = 1;
    
    if (MULTI_TEST) cin >> test_count;
    while (test_count--){ solve(); }

    return 0;
}

