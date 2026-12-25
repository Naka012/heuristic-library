// https://github.com/Naka012/heuristic-library/blob/main/templates/Bitboard.cpp

// (⁠◕⁠ᴗ⁠◕⁠✿⁠)

// #pragma GCC target("avx2")
#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#include <bits/stdc++.h>
#define rep(i, n) for (int i = 0; i < (n); i++)
#define srep(i, s, n) for (ll i = s; i < (n); i++)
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
inline bool inside(int y, int x, int H, int W) {return 0 <= (y) and (y) < (H) and 0 <= (x) and (x) < (W); }

#define debug(var)  do{std::cout << #var << " : \n";view(var);}while(0)
template<typename T> void view(T e){cout << e << endl;}
template<typename T> void view(const vc<T>& v){for(const auto& e : v){ cout << e << " "; } cout << endl;}
template<typename T> void view(const vv<T>& vv){ for(const auto& v : vv){ view(v); } }

//variable
constexpr int SIZE = 400;
constexpr int WORDS = 7; // 7 * 64 = 448 bits


class Bitboard {
    array<uint64_t, WORDS> bits{};
    
    public:
    Bitboard() = default;

    Bitboard(array<uint64_t, WORDS> bits_) : bits(bits_){}

    bool operator[](int i)const{
        int w = i / 64;
        int b = i % 64;
        return (bits[w] >> b) & 1;
    }

    static Bitboard zero() {
        return Bitboard();
    }

    void set(int i) {
        int w = i / 64;
        int b = i % 64;
        bits[w] |= (1ULL << b);
    }

    void flip(int i) {
        int w = i / 64;
        int b = i % 64;
        bits[w] ^= (1ULL << b);
    }

    Bitboard operator|(const Bitboard& o) const {
        Bitboard r;
        for (int i = 0; i < WORDS; ++i) r.bits[i] = bits[i] | o.bits[i];
        return r;
    }

    Bitboard operator&(const Bitboard& o) const {
        Bitboard r;
        for (int i = 0; i < WORDS; ++i) r.bits[i] = bits[i] & o.bits[i];
        return r;
    }

    Bitboard operator~() const {
        Bitboard r;
        for (int i = 0; i < WORDS; ++i) r.bits[i] = ~bits[i];
        return r;
    }

    Bitboard& operator|=(const Bitboard& o) {
        for (int i = 0; i < WORDS; ++i) bits[i] |= o.bits[i];
        return *this;
    }

    Bitboard& operator&=(const Bitboard& o) {
        for (int i = 0; i < WORDS; ++i) bits[i] &= o.bits[i];
        return *this;
    }

    Bitboard shl(int n) const {
        if (n == 0) return *this;
        Bitboard r;
        int ws = n / 64;
        int bs = n % 64;
        for (int i = WORDS - 1; i >= ws; --i) {
            uint64_t low = bits[i - ws] << bs;
            uint64_t high = (bs > 0 && i - ws > 0) ? (bits[i - ws - 1] >> (64 - bs)) : 0;
            r.bits[i] = low | high;
        }
        return r;
    }

    Bitboard shr(int n) const {
        if (n == 0) return *this;
        Bitboard r;
        int ws = n / 64;
        int bs = n % 64;
        for (int i = 0; i + ws < WORDS; ++i) {
            uint64_t high = bits[i + ws] >> bs;
            uint64_t low = (bs > 0 && i + ws + 1 < WORDS) ? (bits[i + ws + 1] << (64 - bs)) : 0;
            r.bits[i] = high | low;
        }
        return r;
    }

    bool is_empty() const {
        for (int i = 0; i < WORDS; ++i)
            if (bits[i] != 0) return false;
        return true;
    }

    void debug_print() const {
        bitset<448> b;
        for (int i = 0; i < WORDS; ++i)
            for (int j = 0; j < 64; ++j)
                if ((bits[i] >> j) & 1)
                    b.set(i * 64 + j);
        for (int i = 0; i < 20; ++i) {
            for (int j = 0; j < 20; ++j)
                cout << (b[i * 20 + j] ? '#' : '.');
            cout << endl;
        }
    }

    size_t BitBoard_hash() const{
        size_t seed = 0;
        for (auto& val : bits) {
            seed ^= hash<uint64_t>()(val) + 0x9e3779b97f4a7c + (seed << 6) + (seed >> 2);
        }
        return seed;
    }
    bool operator<(const Bitboard &other)const{return bits[0] < other.bits[0];}
    bool operator>(const Bitboard &other)const{return bits[0] > other.bits[0];}
    bool operator==(const Bitboard &other)const{
        for (int i = 0; i < 7; i++) if (bits[i] != other.bits[i]) return false;
        return true;
    }
};

namespace std {
    template <>
    struct hash<Bitboard> {
        size_t operator()(const Bitboard& b) const noexcept {
            return b.BitBoard_hash();  // ユーザー定義関数
        }
    };


    template <>
    struct hash<std::pair<Bitboard, int>> {
        size_t operator()(const std::pair<Bitboard, int> p) const {
            size_t seed = 0;
            seed ^= hash<Bitboard>()(p.first) + 0x9e3779b97f4a7c + (seed << 6) + (seed >> 2);
            seed ^= hash<int>()(p.second) + 0x9e3779b97f4a7c + (seed << 6) + (seed >> 2);
            return seed;
        }
    };
}

// 列 c (0 ≤ c < 20) に対応するビットを立てた Bitboard を生成
Bitboard gen_col(int c) {
    Bitboard b;
    for (int row = 0; row < N; ++row) {
        b.set(row * N + c);
    }
    return b;
}

unordered_map<pair<Bitboard, int>, int> cache;

constexpr int N = 20;
/*
高速に距離だけ求める
blocks : 通れない -> 1
start -> targetまでの距離を求める。
できるのは、上下左右移動+障害物まで滑る
*/

int shortest_moves(const Bitboard& blocks, int start, int target) {
    if (start == target) {
        return 0;
    }
    if (cache.count({blocks, start * N * N + target})) return cache[{blocks, start * N * N + target}];
    // 事前準備
    const Bitboard BOARD_MASK = Bitboard({
        ULLONG_MAX, ULLONG_MAX, ULLONG_MAX, ULLONG_MAX, ULLONG_MAX, ULLONG_MAX, 0xFFFF
    });

    // ブロックがないセルかつ盤内セル
    Bitboard free = ~blocks & BOARD_MASK;

    // 列境界マスク
    Bitboard not_col0 = ~gen_col(0);  // 左端
    Bitboard not_col19 = ~gen_col(19);  // 右端

    // BFS 用ビットボード
    Bitboard visited = Bitboard::zero();
    Bitboard frontier = Bitboard::zero();
    frontier.set(start);

    // BFS ループ
    for (int dist = 1; dist < 50; ++dist) {
        // 現在の前線を訪問済みに追加
        visited |= frontier;

        Bitboard next = Bitboard::zero();

        // --- 移動操作 ---
        // 左右（列境界マスク）
        next |= (frontier.shl(1) & not_col0 & free);  // 左移動
        next |= (frontier.shr(1) & not_col19 & free);  // 右移動

        // 上下
        next |= (frontier.shl(N) & free);  // 下移動
        next |= (frontier.shr(N) & free);  // 上移動

        // ゴール判定
        if (next[target]) {
            return cache[{blocks, start * N * N + target}] = dist;
        }

        // --- 滑走操作 ---
        // 右に滑走
        {
            Bitboard cur = frontier;
            Bitboard ends = Bitboard::zero();
            while (true) {
                Bitboard tmp = cur.shl(1) & not_col0 & free;
                Bitboard moved = tmp.shr(1) & cur;
                Bitboard stopped = cur & ~moved;
                ends |= (stopped);
                if (tmp.is_empty()) {
                    break;
                }
                cur = tmp;
            }
            next |= (ends);
            // ゴール判定
            if (next[target]) {
                return cache[{blocks, start * N * N + target}] = dist;
            }
        }

        // 左に滑走
        {
            Bitboard cur = frontier;
            Bitboard ends = Bitboard::zero();
            while (true) {
                Bitboard tmp = cur.shr(1) & not_col19 & free;
                Bitboard moved = tmp.shl(1) & cur;
                Bitboard stopped = cur & ~moved;
                ends |= (stopped);
                if (tmp.is_empty()) {
                    break;
                }
                cur = tmp;
            }
            next |= (ends);
            // ゴール判定
            if (next[target]) {
                return cache[{blocks, start * N * N + target}] = dist;
            }
        }

        // 下に滑走
        {
            Bitboard cur = frontier;
            Bitboard ends = Bitboard::zero();
            while (true) {
                Bitboard tmp = cur.shl(N) & free;
                Bitboard moved = tmp.shr(N) & cur;
                Bitboard stopped = cur & ~moved;
                ends |= (stopped);
                if (tmp.is_empty()) {
                    break;
                }
                cur = tmp;
            }
            next |= (ends);
            // ゴール判定
            if (next[target]) {
                return cache[{blocks, start * N * N + target}] = dist;
            }
        }

        // 上に滑走
        {
            Bitboard cur = frontier;
            Bitboard ends = Bitboard::zero();
            while (true) {
                Bitboard tmp = cur.shr(N) & free;
                Bitboard moved = tmp.shl(N) & cur;
                Bitboard stopped = cur & ~moved;
                ends |= (stopped);
                if (tmp.is_empty()) {
                    break;
                }
                cur = tmp;
            }
            next |= (ends);
            // ゴール判定
            if (next[target]) {
                return cache[{blocks, start * N * N + target}] = dist;
            }
        }

        // 訪問済み除外
        next &= ~visited;
        if (next.is_empty()) {
            return cache[{blocks, start * N * N + target}] = inf;  // 到達できない
        }
        frontier = next;
    }

    return cache[{blocks, start * N * N + target}] = inf;  // ゴールに到達できなかった場合
}

