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
const int N = 401;
const int INF = 1e9+7;
const int MD = 1e9+7; //998244353;
const long long LLINF = 1e18+3;

const bool MULTI_TEST = false;

//Starts here

int n,m;
short a[N][N];
bool valid_vert[2][N][N][N]; // (2,i1,i2,j)
short single_height[2][N][N];
short max_valid_hor[2][N]; // (2,i1,i2,j);

int get_ans(int l, int r, int x, int y) {
    // cerr << l << " " << r << " " << x << " " << y << endl;
    return (r-l+1)*2 + (y-x-1);
}

void solve(){
    cin >> n >> m;
    for (int i=1; i<=n; i++){
        ffor(j,1,m) {
            char c; cin >> c;
            if (c == '.') a[i][j] = 0;
            if (c == 'm') a[i][j] = 1;
            if (c == '#') a[i][j] = 2;
        }
    }
    for (int j=1; j<=m; j++) {
        for (int i1=1; i1<=n; i1++){
            int running_sum = 0;
            for (int i2=i1; i2<=n; i2++) {
                running_sum += a[i2][j];
                if (running_sum < 1) valid_vert[0][i1][i2][j] = 1; 
                if (running_sum < 2) valid_vert[1][i1][i2][j] = 1; 
            }
        }
    }


    for (int j=1; j<=m; j++) {
        for (int i=1; i<=n; i++){
            if (a[i][j] == 2) {
                single_height[0][i][j] = single_height[0][i][j] = 0;
            }
            if (a[i][j] == 1) {
                single_height[0][i][j] = 0;
                single_height[1][i][j] = single_height[0][i][j-1] + 1;
            }
            if (a[i][j] == 0){
                single_height[0][i][j] = single_height[0][i][j-1] + 1;
                single_height[1][i][j] = single_height[1][i][j-1] + 1;
            }
        }
    }

    // frep(x,0,2) {
    //     ffor(i,1,n) {
    //         ffor(j,1,m) {
    //             cerr << single_height[x][i][j] << " ";
    //         }
    //         cerr << endl;
    //     }
    //     cerr << endl;
    // }

    // not allowed a horizontal piece at two endpoints of vert pieces

    int ans = 0;
    vector<deque<int>> dq(3,deque<int>());
    vector<int> max_reach(2,0);
    // dq[0]: 0 horizontal + 0 vertical
    // dq[1]: 0 horizontal + 1 vertical
    // dq[2]: 1 horizontal + 0 vertical

    for (int l=1; l<=n; l++) {
        ffor(j,0,m) {
            max_valid_hor[0][j] = max_valid_hor[1][j] = 0;
        }
        for (int r=l+2; r<=n; r++) {
            for (int j=1; j<=m; j++){
                max_valid_hor[0][j] = max(max_valid_hor[0][j], single_height[0][r-1][j]);
                max_valid_hor[1][j] = max(max_valid_hor[1][j], single_height[1][r-1][j]);
            }
            frep(x,0,3) {
                dq[x].clear();
            }
            frep(x,0,2) {
                max_reach[x] = 0;
            }
            for (int j=1; j<=m; j++){
                if (j > 2) {
                    if (valid_vert[0][l][r][j-2]) {
                        dq[0].push_back(j-2);
                        dq[2].push_back(j-2);
                    }
                    if (valid_vert[1][l][r][j-2]) {
                        dq[1].push_back(j-2);
                    }
                }
                for (int x = 0; x < 2; x++) {
                    max_reach[x] = j-max_valid_hor[x][j-1]-1;
                }
                while (!dq[0].empty() && dq[0].front() < max_reach[0]) dq[0].pop_front();
                while (!dq[1].empty() && dq[1].front() < max_reach[0]) dq[1].pop_front();
                while (!dq[2].empty() && dq[2].front() < max_reach[1]) dq[2].pop_front();
                // if (l == 2 && r == 6) {
                //     cerr << max_reach[0] << " " << max_reach[1] << endl;
                //     frep(x,0,3) {
                //         cerr << ((dq[x].empty())? -1 : dq[x].front()) << " ";
                //     }
                //     cerr << endl;
                // }
                if (valid_vert[0][l][r][j]) {
                    if (dq[1].size()) ans = max(ans,get_ans(l,r,dq[1].front(),j));
                    if (dq[2].size()) ans = max(ans,get_ans(l,r,dq[2].front(),j));
                }
                if (valid_vert[1][l][r][j]) {
                    if (dq[0].size()) ans = max(ans,get_ans(l,r,dq[0].front(),j));
                }
            }
        }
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

