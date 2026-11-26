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
const int N = 8193;
const int INF = 1e9+7;
const int MD = 1e9+7; //998244353;
const long long LLINF = 1e18+3;

const bool MULTI_TEST = true;

//Starts here

int n, max_val;
int a[N];
int cnt[N];
bool reachable[N][N];
bool visited_mex[N][N];

void update_reachable(int target, int source, int x) {
    for (int val=0; val<max_val; val++) {
        if (!reachable[source][val]) continue;
        int new_val = val^x;
        reachable[target][new_val] = true;
    }
}


void solve(){
    cin >> n;
    max_val = (1<< (64 - __builtin_clzll(n+1)));
    for (int i=1; i<=n; i++){
        cin >> a[i];
    }
    // for (int i=1; i<=n; i++){
    //     int cur_mex = 0;
    //     for (int j=i; j<=n; j++){
    //         cnt[a[j]]++;
    //         while (cnt[cur_mex]) ++cur_mex;
    //         mex[i][j] = cur_mex;
    //     }
    //     ffor(j,i,n) --cnt[a[j]];
    // }

    ffor(i,0,n) {
        frep(mex,0,max_val) {
            visited_mex[i][mex] = 0;
            reachable[i][mex] = 0;
        }
    }

    reachable[0][0] = 1;
    for (int idx=1; idx<=n; idx++){
        update_reachable(idx,idx-1,0);
        visited_mex[idx][0] = true;
        int cur_mex = 0;
        for (int i=idx; i>0; i--) {
            cnt[a[i]]++;
            while(cnt[cur_mex]) ++cur_mex;
            // cerr << i << " " << idx << " " << cur_mex << endl;
            // dbg(cnt, cnt+n+1);
            if (!visited_mex[i][cur_mex]) {
                update_reachable(idx,i-1,cur_mex);
                int j = i;
                while (j >= 0 && !visited_mex[j][cur_mex]) {
                    visited_mex[j][cur_mex] = true;
                    --j;
                }
            }
        }
        for(int i=idx; i>0; i--) {
            --cnt[a[i]];
        }
    }
    // for (int idx=1; idx<=n; idx++) {
    //     for (int i=0; i<max_val; i++) {
    //         cerr << visited_mex[idx][i] << " ";
    //     }
    //     cerr << endl;
    // }
    // cerr << endl;
    // for (int idx=1; idx<=n; idx++) {
    //     for (int i=0; i<max_val; i++) {
    //         cerr << reachable[idx][i] << " ";
    //     }
    //     cerr  << endl;
    // }
    int ans = 0;
    frep(i,0,max_val) {
        if (reachable[n][i]) ans = i;
    }
    cout << ans << endl;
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