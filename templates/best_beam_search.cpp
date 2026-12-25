// https://github.com/Naka012/heuristic-library/blob/main/templates/best_beam_search.cpp
// 参考: https://trap.jp/post/2920/

// 木上のビームサーチ (差分更新, 1ターンずつ進む)
//
// 状態は1つだけ持ち、apply / revert で前ターンの候補を順に辿りながら展開する。
// 候補の並び(親の番号の昇順)は崩さず、残す候補に active を立てるだけにする。
// 選別は展開しながら行う: 上位 W 個を残し、同じハッシュは評価の良い方だけ残す。
//
// ---- 使い方 ----
// struct Action { ... };                     // 1手。revert に要る情報も入れる。小さく保つ
// struct State {
//     void apply(const Action& a);           // 1手進める
//     void revert(const Action& a);          // apply の逆
//     void expand(auto& p);                  // 今の節点から出る手を列挙する
//         // p.score, p.hash        : 今の節点の評価値とハッシュ
//         // p.push(a, score, hash) : 子を候補に出す (score は大きいほど良い)
//         // p.push(a, score)       : 重複除去しないで出す
//         // p.finish(a, score)     : a で完成する。そのターンで打ち切り、score 最大の完成手順を返す
// };
// auto res = beam::search<Action>(state, score0, hash0, max_turn, width);
//     評価値の型は long long。別の型(operator< があればよい)なら beam::search<Action, Score>(...)
//     width : int か、(ターン番号, 前のターンに展開した節点数) -> 幅 の関数 (beam::TimeWidth など)。ターン番号 -> 幅 でもよい
//     途中で完成する問題: 完成する手だけ push の代わりに finish を呼ぶ。max_turn は手数の上限
//         完成しなければ res.finished = false で、res.path は評価最大の途中の手順。0手で完成済みなら先に処理する
//         TimeWidth の max_turn には見込みの手数(幅1で解いたときの手数など)を渡す。上限を渡すと時間を使い切らない
//     res.path     : 手順 (max_turn 手、finish で終わったときはその手数)
//     res.score    : その評価値
//     res.finished : finish で終わったか
//     res.found    : 手順が見つかったか (候補が途中で尽きると false)
//
// ---- 例: 格子を T 手歩き、初めて踏んだマスの値の和を最大化 ----
// struct Action { uint8_t d, take; };
// struct State {
//     int p; uint64_t h; vector<char> vis;
//     void apply(const Action& a) { h ^= ZP[p]; p = nb[p][a.d]; h ^= ZP[p]; if (a.take) vis[p] = 1, h ^= ZV[p]; }
//     void revert(const Action& a) { if (a.take) vis[p] = 0, h ^= ZV[p]; h ^= ZP[p]; p = nb[p][a.d ^ 1]; h ^= ZP[p]; }
//     void expand(auto& q) {
//         for (int d = 0; d < 4; d++) {
//             int np = nb[p][d]; if (np < 0) continue;
//             uint8_t take = !vis[np];
//             q.push({(uint8_t)d, take}, q.score + (take ? V[np] : 0), h ^ ZP[p] ^ ZP[np] ^ (take ? ZV[np] : 0));
//         }
//     }
// };
// auto res = beam::search<Action>(st, 0, st.h, T, beam::TimeWidth(1800, T, 100));

#include <bits/stdc++.h>

namespace beam {

using Hash = uint64_t;

// 上位 cap 個を保持する。同じハッシュは評価の良い方だけ残す
// 2*cap 個たまったら上位 cap 個に詰め、cap 番目の評価以下は以後捨てる
template<class Score>
struct Selector {
    struct E { Score s; Hash h; int cid; };
    struct Slot { Hash key; int val; uint32_t stamp; };
    int cap = 0, bits = 0, n = 0;
    bool thr_on = false;
    Score thr{};
    uint32_t gen = 0;
    std::vector<E> buf;
    std::vector<Slot> tab;      // ハッシュ -> buf の位置 (世代つき open addressing)

    void clear(int w) {
        cap = std::max(w, 1);
        if ((int)buf.size() < 2 * cap) {
            buf.resize(2 * cap);
            for (bits = 1; (1 << bits) < 4 * cap; bits++) {}
            tab.assign(1 << bits, Slot{0, 0, 0}), gen = 0;
        }
        n = 0, thr_on = false;
        next_gen();
    }
    void next_gen() {
        if (++gen == 0) { for (auto& t : tab) t.stamp = 0; gen = 1; }
    }
    int pos(Hash h) const { return (h * 0x9E3779B97F4A7C15ULL) >> (64 - bits); }
    void shrink() {     // 上位 cap 個に詰める
        if (n <= cap) return;
        std::nth_element(buf.begin(), buf.begin() + cap - 1, buf.begin() + n, [](const E& a, const E& b) { return b.s < a.s; });
        n = cap, thr = buf[cap - 1].s, thr_on = true;
        next_gen();
        int m = (1 << bits) - 1;
        for (int j = 0; j < n; j++) {
            int p = pos(buf[j].h);
            while (tab[p].stamp == gen) p = (p + 1) & m;
            tab[p] = {buf[j].h, j, gen};
        }
    }
    // 評価 s, ハッシュ h の候補(番号 cid)を入れる。入れたら true
    bool push(const Score& s, Hash h, int cid) {
        if (thr_on && !(thr < s)) return false;
        int m = (1 << bits) - 1, p = pos(h);
        for (; tab[p].stamp == gen; p = (p + 1) & m) {
            if (tab[p].key != h) continue;
            E& e = buf[tab[p].val];
            if (!(e.s < s)) return false;
            e.s = s, e.cid = cid;
            return true;
        }
        buf[n] = {s, h, cid};
        tab[p] = {h, n, gen};
        if (++n == 2 * cap) shrink();
        return true;
    }
};

template<class Action, class Score>
struct Result {
    std::vector<Action> path;
    Score score{};
    bool found = false, finished = false;
};

template<class State, class Action, class Score>
struct Searcher {
    struct Cand {
        Action act;
        int leaf;
        Score score;
        Hash hash;
        bool active;
    };
    struct Best {
        Action act{};
        Score score{};
        bool found = false, dirty = false;
        std::vector<Action> path;
    };
    State st;
    std::vector<Action> trace, tour, next_tour;     // trace[1..turn]: 根から今の節点までの手 (trace[0] は番兵)
    std::vector<int> leaf, next_leaf;               // leaf[k]: k 番目に展開した節点までの tour の長さ
    std::vector<Cand> cand, next_cand;
    Selector<Score> sel;
    int turn = 0;
    bool last = false;
    Hash uniq = 0;
    Best best, fin;

    struct Pusher {
        Searcher& bs;
        const Score& score;
        Hash hash;
        int leaf;
        void push(const Action& a, const Score& s, Hash h) {
            if (bs.last) bs.note(bs.best, a, s);
            else if (bs.sel.push(s, h, bs.next_cand.size())) bs.next_cand.push_back({a, leaf, s, h, false});
        }
        void push(const Action& a, const Score& s) {
            Hash h = ++bs.uniq * 0x9E3779B97F4A7C15ULL;
            h = (h ^ (h >> 31)) * 0xBF58476D1CE4E5B9ULL;
            push(a, s, h ^ (h >> 29));
        }
        void finish(const Action& a, const Score& s) { bs.note(bs.fin, a, s); }
    };

    explicit Searcher(const State& s) : st(s) {}

    void note(Best& b, const Action& a, const Score& s) {
        if (b.found && !(b.score < s)) return;
        b.act = a, b.score = s, b.found = b.dirty = true;
    }
    void expand(const Score& score, Hash hash) {    // 今の節点を展開し、更新された最良手順だけ写す
        Pusher p{*this, score, hash, (int)next_leaf.size()};
        st.expand(p);
        for (Best* b : {&best, &fin}) {
            if (!b->dirty) continue;
            b->path.assign(trace.begin() + 1, trace.begin() + turn + 1);
            b->path.push_back(b->act);
            b->dirty = false;
        }
    }
    Result<Action, Score> result(Best& b, bool finished) {
        return {std::move(b.path), b.score, b.found, finished};
    }

    template<class F>
    Result<Action, Score> run(const Score& score0, Hash hash0, int max_turn, F&& width) {
        trace.assign(1, Action{}), tour.clear(), leaf.assign(1, 0), cand.clear();
        for (turn = 0; turn < max_turn; turn++) {
            last = turn == max_turn - 1;
            next_tour.clear(), next_leaf.clear(), next_cand.clear();
            if constexpr (std::is_invocable_v<F&, int, int>) sel.clear(width(turn, turn ? (int)leaf.size() : 0));
            else sel.clear(width(turn));
            if (turn == 0) {
                expand(score0, hash0);
                next_leaf.push_back(0);
            } else {
                trace.push_back(Action{});
                int f = 0, li = (int)leaf.size() - 1;      // li: 今いる節点(前ターンに最後に展開した節点)
                for (int ci = (int)cand.size() - 1; ci >= 0; ci--) {
                    const Cand& c = cand[ci];
                    if (!c.active) continue;
                    // li と c の親との LCA までの深さ
                    int lca = 0;
                    for (int i = li - 1; i >= c.leaf; i--) lca = std::max(lca, leaf[i + 1] - leaf[i]);
                    for (int i = turn + f - 1; i >= turn - lca; i--) st.revert(trace[i]);
                    f = 1;
                    next_tour.insert(next_tour.end(), trace.begin() + turn - lca, trace.end());
                    trace[turn] = c.act;
                    for (int i = c.leaf, prog = 0; i < li; i++) {   // c の親の手順のうち LCA より下を写す
                        int rank = leaf[i + 1] - leaf[i];
                        if (prog < rank) {
                            std::copy(tour.begin() + leaf[i], tour.begin() + leaf[i + 1] - prog, trace.begin() + turn - rank);
                            prog = rank;
                        }
                    }
                    for (int i = turn - lca; i <= turn; i++) st.apply(trace[i]);
                    expand(c.score, c.hash);
                    next_leaf.push_back(next_tour.size());
                    li = c.leaf;
                }
            }
            if (fin.found) return result(fin, true);
            if (last || sel.n == 0) break;
            sel.shrink();
            for (int j = 0; j < sel.n; j++) next_cand[sel.buf[j].cid].active = true;
            std::swap(tour, next_tour), std::swap(leaf, next_leaf), std::swap(cand, next_cand);
        }
        return result(best, false);
    }
};

template<class Action, class Score = long long, class State, class W>
Result<Action, Score> search(const State& st, std::type_identity_t<Score> score0, Hash hash0, int max_turn, W width) {
    Searcher<State, Action, Score> s(st);
    if constexpr (std::is_integral_v<W>) return s.run(score0, hash0, max_turn, [width](int) { return (int)width; });
    else return s.run(score0, hash0, max_turn, width);
}

// 残り時間を max_turn までの残りターンに均等に配るように幅を決める
// 直前のターンの時間と展開した節点数から、1ターンが配分に収まる節点数を次の幅にする (1回の変化は 0.5〜2 倍)
// 幅でなく実際の節点数で測るので、重複除去などで候補が幅に満たないうちも幅が膨らまない
// max_turn は見込みでよい。超えたあとは幅を増やさない (時間が尽きたら半分ずつ減らす)
struct TimeWidth {
    using clk = std::chrono::steady_clock;
    clk::time_point start = clk::now(), prev = start;
    double limit_ms;
    int max_turn, w, wmin, wmax;
    TimeWidth(double limit_ms, int max_turn, int w0, int wmin = 1, int wmax = 1 << 20)
        : limit_ms(limit_ms), max_turn(max_turn), w(w0), wmin(wmin), wmax(wmax) {}
    int operator()(int turn, int n) {     // n: 前のターンに展開した節点数
        auto now = clk::now();
        double el = std::chrono::duration<double, std::milli>(now - start).count();
        double dt = std::chrono::duration<double, std::milli>(now - prev).count();
        prev = now;
        if (turn > 0 && dt > 1e-3) {
            double per_turn = (limit_ms - el) / std::max(1, max_turn - turn);
            double hi = turn < max_turn ? w * 2.0 + 1 : w;
            w = (int)std::clamp(n * per_turn / dt, w * 0.5, hi);
        }
        return w = std::clamp(w, wmin, wmax);
    }
};

} // namespace beam
