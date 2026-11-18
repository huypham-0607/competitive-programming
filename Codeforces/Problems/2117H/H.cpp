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

mt19937_64 rd(chrono::high_resolution_clock::now().time_since_epoch().count());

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
const int N = 3e5+10;
const int INF = 1e9+7;
const int MD = 1e9+7; //998244353;
const long long LLINF = 1e18+3;

const bool MULTI_TEST = true;

struct SegmentTree{
    vector<int> sum, pref, suf, ans;
    int n;

    void comb(int i, int l, int r){
        sum[i] = sum[l] + sum[r];
        pref[i] = max(pref[l], sum[l] + pref[r]);
        suf[i] = max(suf[r], sum[r] + suf[l]);
        ans[i] = max({ans[l], ans[r], suf[l] + pref[r]});
    }

    void init(int _n) {
        n = _n;
        sum.clear(); pref.clear(); suf.clear(); ans.clear();
        sum.resize(4*n+10);
        pref.resize(4*n+10);
        suf.resize(4*n+10);
        ans.resize(4*n+10);
        build(1,1,n);
    }

    void build(int idx, int l, int r){
        if (l==r){
            sum[idx] = -1;
            pref[idx] = suf[idx] = ans[idx] = 0;
            return;
        }

        int mid = (l+r)/2;
        build(idx*2,l,mid);
        build(idx*2+1,mid+1,r);
        comb(idx,idx*2,idx*2+1);
    }

    void update(int idx, int l, int r, int x, int val){
        if (r < x || x < l) return;
        if (l==r){
            sum[idx] = val;
            pref[idx] = suf[idx] = ans[idx] = max(sum[idx], 0);
            return;
        }
        int mid = (l+r)/2;
        update(idx*2,l,mid,x,val);
        update(idx*2+1,mid+1,r,x,val);
        comb(idx,idx*2,idx*2+1);
    }

    struct return_ans{
        int sum, pref, suf, ans;
        
        return_ans() {
            sum = pref = suf = ans = 0;
        }

        return_ans(int _sum, int _pref, int _suf, int _ans) {
            sum = _sum; pref = _pref; suf = _suf, ans = _ans;
        }
    };

    return_ans comb(return_ans l, return_ans r) {
        return_ans i;
        i.sum = l.sum + r.sum;
        i.pref = max(l.pref, l.sum + r.pref);
        i.suf = max(r.suf, r.sum + l.suf);
        i.ans = max({l.ans, r.ans, l.suf + r.pref});
        return i;
    }

    return_ans getVal(int idx, int l, int r, int x, int y){
        if (y < l || r < x) return return_ans();
        if (x <= l && r <= y){
            return return_ans(sum[idx], pref[idx], suf[idx], ans[idx]);
        }

        int mid = (l+r)/2;
        return comb(getVal(idx*2,l,mid,x,y),getVal(idx*2+1,mid+1,r,x,y));

    }

    int get() {
        return_ans res = getVal(1,1,n,1,n);
        return res.ans;
    }
} IT;


int n,q;
int a[N];
int ans[N];
int event_cnt = 0;
vector<int> event_value;
vector<pii> events;
multiset<int> segment_values;
vector<pii> queries[N];

void clear() {
    event_cnt = 0;
    events.clear();
    event_value.clear(); event_value.push_back(0);
    segment_values.clear();
    ffor(i,1,n) {
        queries[i].clear();
    }
    IT.init(n);
}

void add_event(int l, int r, int val) {
    if (l>r) return;
    ++event_cnt;
    event_value.push_back(val);
    events.push_back({l, event_cnt});
    events.push_back({r+1, -event_cnt});
}

void resolve_event() {
    int idx = 0;
    // cerr << "events size: " << events.size() << endl;
    sort(all(events));
    for (int i=1; i<=q; i++){
        while (idx!=events.size() && events[idx].fi == i) {
            int event_id = abs(events[idx].second);
            if (events[idx].second > 0) {
                segment_values.insert(event_value[event_id]);
            }
            else {
                segment_values.erase(segment_values.find(event_value[event_id]));
            }
            ++idx;
        }
        ans[i] = (segment_values.empty() ? 0 : ((*(--segment_values.end()))/2));
    }
}

void solve(){
    cin >> n >> q;
    
    clear();

    for (int i=1; i<=n; i++){
        cin >> a[i];
        queries[a[i]].push_back({1,i});
    }
    for (int i=1; i<=q; i++){
        int x,val; cin >> x >> val;
        queries[a[x]].push_back({i,-x});
        a[x] = val;
        queries[a[x]].push_back({i,x});
    }
    for (int i=1; i<=n; i++){
        queries[a[i]].push_back({q+1,-i});
    }
    for (int val=1; val<=n; val++) {
        // cerr << "val: " << val << endl;
        // add_event(1, queries[val][0].fi-1, IT.get());
        // queries[val].push_back({q+1, 0});
        // cerr << "query size: " << queries[val].size() << endl;
        for (int i = 0; i < (int)queries[val].size()-1; i++) {
            int pos = abs(queries[val][i].se);
            int update_val = ((queries[val][i].se > 0) ? 1 : -1);
            int l = queries[val][i].fi;
            int r = queries[val][i+1].fi-1;
            IT.update(1,1,n,pos,update_val);
            // cerr << l << " " << r << " " << IT.get() << endl;
            add_event(l,r,IT.get());
        }
        if (queries[val].size()) {
            int pos = abs(queries[val].back().se);
            int update_val = ((queries[val].back().se > 0) ? 1 : -1);
            IT.update(1,1,n,pos,update_val);
        }
    }

    resolve_event();
    for (int i=1; i<=q; i++){
        cout << ans[i] << " ";
    }
    cout << endl;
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

