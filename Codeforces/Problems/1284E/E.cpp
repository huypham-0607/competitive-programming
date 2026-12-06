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
#define int long long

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
const int N = 2e5+10;
const int INF = 1e9+7;
const int MD = 1e9+7; //998244353;
const long long LLINF = 1e18+3;

const bool MULTI_TEST = false;

//Starts here

struct Point {
    int x,y;

    Point (int _x, int _y) : x(_x), y(_y) {};

    int operator * (const Point& other) const {
        return x*other.x + y*other.y;
    }

    ld operator ()() const{
        return sqrt(x*x+y*y);
    }

    bool operator <(const Point& other) const {
        return (x*other.y - y*other.x > 0);
    }
};

int n;
vector<Point> v;
vector<Point> tmp;

int nC1(int x) {
    if (x < 1) return 0;
    return x;
}

int nC2(int x) {
    if (x < 2) return 0;
    return x * (x-1) / 2;
}

int nC3(int x) {
    if (x < 3) return 0;
    return x * (x-1) * (x-2) / 6;
}

int compute(vector<Point>& v) {
    int res = 0;
    int upper_count = 0;
    vector<pair<Point,int>> stamp;
    for (auto pts:v) {
        if (pts.y > 0 || (pts.y == 0 && pts.x > 0)) {
            upper_count++;
            stamp.push_back({pts,-1});
        }
        else {
            stamp.push_back({Point(-pts.x, -pts.y), 1});
        }
    }
    int flag = 0;
    sort(all(stamp));
    int respos = 0, resneg = 0;
    for (auto [pts,contrib]:stamp) {
        // if (upper_count == 0 || upper_count == v.size()) flag = 1;
        // dbg(pts.x, pts.y, ((contrib == -1) ? "up" : "down"));
        if (contrib == -1) {
            respos += nC1(upper_count - 1) * nC2(v.size() - upper_count);
            resneg -= nC3(upper_count - 1);
        }
        else {
            respos += nC2(upper_count) * nC1(v.size() - upper_count - 1);
            resneg -= nC3(v.size() - upper_count - 1);
        }
        upper_count += contrib;
    }
    // dbg(respos, resneg);
    return respos + resneg;
}

void solve(){
    cin >> n;
    for (int i=0; i<n; i++){
        int x,y ; cin >> x >> y;
        v.push_back(Point(x,y));
    }

    int ans = 0;

    for (int i=0; i<n; i++) {
        tmp.clear();
        for (int idx=0; idx<n; idx++) {
            if (idx == i) continue;
            tmp.push_back(Point(v[idx].x - v[i].x, v[idx].y - v[i].y));
        }
        // dbg("pivot:",v[i].x,v[i].y);
        ans += compute(tmp);
    }
    cout << ans/2 << endl;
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

