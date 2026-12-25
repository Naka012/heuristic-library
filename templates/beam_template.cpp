// https://github.com/Naka012/heuristic-library/blob/main/templates/beam_template.cpp

// (◕ᴗ◕✿)

// #pragma GCC target("avx2")
#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#include <bits/stdc++.h>
#define rep(i, n) for (int i = 0; i < (n); ++i)
#define srep(i, s, n) for (ll i = s; i < (n); ++i)
#define len(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
using namespace std;
template<typename T> using vc = vector<T>;
template<typename T> using vv = vc<vc<T>>;
using vi = vc<int>;using vvi = vv<int>; using vvvi = vv<vi>;
using ll = long long;using vl = vc<ll>;using vvl = vv<ll>; using vvvl = vv<vl>;
using ld = long double; using vld = vc<ld>; using vvld = vc<vld>; using vvvld = vc<vvld>;
using uint = unsigned int;
using ull = unsigned long long;
const ld pi = 3.141592653589793;
const int inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;
// const ll mod = 1000000007;
const ll mod = 998244353;
inline bool inside(ll y, ll x, ll H, ll W) {return 0 <= (y) and (y) < (H) and 0 <= (x) and (x) < (W); }

#define debug(var) do { cerr << #var << " :\n"; view(var); } while(0)
template<typename T>void view(const T& e) {cerr << e;}
template<typename T1, typename T2>void view(const pair<T1, T2>& p) {cerr << "{" << p.first << ", " << p.second << "}";}
template<typename T>void view(const vc<T>& v) {for (const auto& e : v) {view(e);cerr << " ";} cerr << endl;}
template<typename T>void view(const vv<T>& vv) {for (const auto& v : vv) {view(v);} cerr << endl;}
template<typename T>void view(const set<T>& s) {for (const auto& e : s) {view(e);cerr << " ";} cerr << endl;}
template<typename T>void view(const multiset<T>& s) {for (const auto& e : s) {view(e);cerr << " ";} cerr << endl;}
template<typename T>void view(const unordered_set<T>& s) {for (const auto& e : s) {view(e);cerr << " ";} cerr << endl;}
template<typename T1, typename T2>void view(const map<T1, T2>& mp){for (const auto& e : mp) {view(e);cerr << " ";} cerr << endl;}


unsigned int randxor(){
    static unsigned int x = 123456789, y = 362436069, z = 521288629, w = 88675123;
    unsigned int t;
    t = (x ^ (x << 11)); x = y; y = z; z = w; return w = (w ^ (w >> 19)) ^ (t ^ (t >> 8));
}
int randint(int a, int b) {return(a + randxor() % (b - a));}

struct Timer {
    public:
        Timer(int limit){
            start = chrono::steady_clock::now();
            goal = start + chrono::milliseconds(limit);
        }

        inline double rate(){
            return (chrono::steady_clock::now() - start).count() / (double)(goal - start).count();
        }

        inline int get_time(){return chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - start).count();}

    private:
        chrono::steady_clock::time_point start;
        chrono::steady_clock::time_point goal;  
};

//variable
constexpr int TIME_LIMIT = 1990;
constexpr int HashMapLen = 1e7;
constexpr int N = 40;
constexpr int K = 5;
int dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};
unsigned int zobrist[N * N][K];

constexpr int WIDTH = 2000;

array<string, N> rawA;
array<char, N * N> A;

struct State {
    array<char, N * N> Grid;
    int score;
    unsigned int hash = 0;
    friend bool operator>(const State& u, const State& v){return u.score > v.score;}
    friend bool operator<(const State& u, const State& v){return u.score < v.score;}
};

struct Action {
    int xydc;
    Action(int x, int y, int d, int c) {
        xydc = x | (y << 8) | (d << 16) | (c << 24);
    }

    tuple<int, int, int, int> decode(){
        return {xydc & 255, (xydc >> 8) & 255, (xydc >> 16) & 255, xydc >> 24};
    }
};

vector Tree(1, vector<tuple<int, int, unsigned int, Action>>());

// open addressing (linear probing)
// clear() は世代を進めるだけ(255回に1回だけ全消去)。世代が違う要素は空きとして扱う
template <class Key, class T>
struct HashMap {
    public:
        explicit HashMap() {}

        // 戻り値
        // - 存在するならtrue、存在しないならfalse
        // - index
        inline pair<bool,int> get_index(Key key) const {
            Key i = key % HashMapLen;
            while (stamp_[i] == gen_) {
                if (data_[i].first == key) {
                    return {true, (int)i};
                }
                if (++i == HashMapLen) {
                    i = 0;
                }
            }
            return {false, (int)i};
        }

        // 指定したindexにkeyとvalueを格納する
        void set(int i, Key key, T value) {
            stamp_[i] = gen_;
            data_[i] = {key, value};
        }

        // 指定したindexのvalueを返す
        T get(int i) const {
            return data_[i].second;
        }

        // 全要素を削除する
        void clear() {
            if (++gen_ == 0) {
                memset(stamp_, 0, sizeof(stamp_));
                gen_ = 1;
            }
        }

    private:
        uint8_t gen_ = 1;
        uint8_t stamp_[HashMapLen] = {};
        pair<Key,T> data_[HashMapLen];
};

HashMap<unsigned int, int> beam_hashs;

struct Solver{

    vector<State> lasts;

    vector<Action> ans;

    void input(){
        int a; cin >> a >> a;
        rep(i, N) cin >> rawA[i];
    }

    void init(){
        rep(i, N) rep(j, N) rep(k, K) zobrist[i * N + j][k] = randxor();
        rep(i, N) rep(j, N) A[i * N + j] = rawA[i][j] - '0';

        State S;
        S.score = 0;
        S.hash = 0;
        rep(i, N * N){
            S.Grid[i] = 0;
            S.hash ^= zobrist[i][0];
            if (A[i] == 0) S.score++;
        }
        lasts.emplace_back(S);
    }

    void beam(){
        for (int turn = 1;; ++turn){
            bool fin = false;

            int threshold = -1;
            Tree.push_back({});
            auto& cands = Tree.back();
            beam_hashs.clear();  // 重複除去はターンごと(消さないと表が埋まり続け、get_index が止まらなくなる)

            for (int t = lasts.size() - 1; t >= 0; t--){
                rep(i, N) rep(j, N) if (A[i * N + j] != lasts[t].Grid[i * N + j]) rep(k, 4) if (randint(0, 3)){
                    int myscore = lasts[t].score;
                    unsigned int myhash = lasts[t].hash;
                    int xi = i - dx[k], xj = j - dy[k];
                    if (!inside(xi, xj, N, N)) continue;
                    if (inside(xi, xj, N, N) && A[i * N + j] == A[xi * N + xj] && lasts[t].Grid[i * N + j] == lasts[t].Grid[xi * N + xj]) continue;
                    rep(w, N){
                        int ni = i + dx[k] * w, nj = j + dy[k] * w;
                        if (!inside(ni, nj, N, N) || lasts[t].Grid[i * N + j] != lasts[t].Grid[ni * N + nj]) break;
                        myhash ^= zobrist[ni * N + nj][lasts[t].Grid[ni * N + nj]] ^ zobrist[ni * N + nj][A[i * N + j]];
                        if (lasts[t].Grid[ni * N + nj] == A[ni * N + nj]) myscore--;
                        if (A[ni * N + nj] == A[i * N + j]) myscore++;
                    }
                    if (myscore < threshold) continue;
                    auto [exist, id] = beam_hashs.get_index(myhash);
                    if (!exist){
                        cands.emplace_back(myscore, t, myhash, Action(i, j, k, A[i * N + j]));
                        beam_hashs.set(id, myhash, turn);
                    }

                    if (cands.size() > 2 * WIDTH){
                        partial_sort(cands.begin(), cands.begin() + WIDTH, cands.end(), [](const auto& a, const auto& b){
                            return get<0>(a) > get<0>(b);
                        });
                        cands.erase(cands.begin() + WIDTH, cands.end());
                        threshold = get<0>(cands.back());
                    }
                }
            }

            sort(cands.begin(), cands.end(), [](const auto& a, const auto& b){
                return get<0>(a) > get<0>(b);
            });
            if (cands.size() > WIDTH) cands.erase(cands.begin() + WIDTH, cands.end());

            vector<State> nws;
            rep(s, cands.size()){
                auto [myscore, t, myhash, act] = cands[s];
                State nw = lasts[t];
                nw.score = myscore;
                nw.hash = myhash;
                auto [i, j, k, c] = act.decode();
                rep(w, N){
                    int ni = i + dx[k] * w, nj = j + dy[k] * w;
                    if (!inside(ni, nj, N, N) || lasts[t].Grid[i * N + j] != lasts[t].Grid[ni * N + nj]) break;
                    nw.Grid[ni * N + nj] = A[i * N + j];
                }
                nws.emplace_back(nw);
            }

            fin = (get<0>(Tree.back()[0]) == N * N);
            if (fin) break;
            swap(nws, lasts);
        }
        
        int t = 0;
        for (int i = Tree.size() - 1; i > 0; i--){
            auto [score, last, hash, act] = Tree[i][t];
            ans.push_back(act);
            t = last;
        }
        reverse(all(ans));
    }

    void output(){
        string dir = "DRUL";
        for (auto act : ans){
            auto [x, y, d, c] = act.decode();
            cout << x << ' ' << y << ' ' << dir[d] << ' ' << c << '\n';
        }
    }

    void run(){
        Timer timer(TIME_LIMIT);
        input();
        init();
        beam();
        output();
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    Solver solver;
    solver.run();
    return 0;
}
