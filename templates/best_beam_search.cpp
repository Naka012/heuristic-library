#include <vector>
#include <algorithm>
#include <cassert>

namespace fast_beam {

// 内部で状態遷移を管理するコアクラス（ユーザーは直接触りません）
template <typename State, typename Node, typename Cand>
class BeamSearchCore {
private:
    State state;
    std::vector<Node> trace;
    std::vector<Node> tour, next_tour;
    std::vector<int> leaf, next_leaf;
    std::vector<Cand> cand, next_cand;

public:
    BeamSearchCore(const State& initial_state, const Cand& initial_cand, int max_beam_width) 
        : state(initial_state) {
        leaf = {0};
        cand = {initial_cand};
        
        // メモリ再確保を防ぐための事前割り当て（定数倍高速化）
        size_t reserve_size = max_beam_width * 15; // 経験則に基づく余裕を持ったサイズ
        trace.reserve(max_beam_width);
        tour.reserve(reserve_size);
        next_tour.reserve(reserve_size);
        leaf.reserve(max_beam_width + 1);
        next_leaf.reserve(max_beam_width + 1);
        cand.reserve(max_beam_width);
        next_cand.reserve(max_beam_width * 10); // 1状態からの平均展開数に合わせて調整
    }

    void step() {
        int turn = trace.size();
        trace.push_back(cand.back().to_node()); // 長さ調整のダミー

        if (turn == 0) {
            state.expand(cand[0], 0, next_cand);
            std::swap(cand, next_cand);
            return;
        }

        next_tour.clear();
        next_leaf.clear();
        next_cand.clear();

        int f = 0;
        int li = leaf.size() - 1;

        for (auto it = cand.rbegin(); it != cand.rend(); ++it) {
            if (!it->active) continue;

            // 1. LCAまでの距離計算
            int lca = 0;
            int current_leaf = leaf[li];
            for (int i = li - 1; i >= it->leaf_idx; --i) {
                lca = std::max(lca, current_leaf - leaf[i]);
                current_leaf = leaf[i];
            }

            // 2. revertで巻き戻し
            for (int i = turn + f - 1; i >= turn - lca; --i) {
                state.revert(trace[i]);
            }
            f = 1;

            // 3. 帰りがけ順の記録
            next_tour.insert(next_tour.end(), trace.begin() + turn - lca, trace.end());
            trace[turn] = it->to_node();

            // 4. 高速経路コピー
            int prog = 0;
            for (int i = it->leaf_idx; i < li; ++i) {
                int w0 = leaf[i];
                int w1 = leaf[i + 1];
                int rank = w1 - w0;
                if (prog < rank) {
                    std::copy(tour.begin() + w0, tour.begin() + (w1 - prog), trace.begin() + (turn - rank));
                    prog = rank;
                }
            }

            // 5. applyで状態を進める
            for (int i = turn - lca; i <= turn; ++i) {
                state.apply(trace[i]);
            }

            // 6. 次の候補を展開（State側に実装されたexpandを呼ぶ）
            state.expand(*it, next_leaf.size(), next_cand);
            next_leaf.push_back(next_tour.size());
            li = it->leaf_idx;
        }

        std::swap(tour, next_tour);
        std::swap(leaf, next_leaf);
        std::swap(cand, next_cand);
    }

    // ビーム幅の刈り込み
    void keep_top_k(int beam_width) {
        if (cand.empty()) return;

        // 全て非アクティブにリセット
        for (auto& c : cand) c.active = false;

        int k = std::min<int>(beam_width, cand.size());
        
        // スコアの高い順に上位K個を先頭に集める（完全ソートを避けて高速化）
        // ※Cand型で operator> が定義されている必要があります
        std::nth_element(cand.begin(), cand.begin() + k - 1, cand.end(), 
            [](const Cand& a, const Cand& b) { return a > b; });

        // 上位K個をアクティブ化し、不要な要素を削除
        cand.resize(k);
        for (int i = 0; i < k; ++i) {
            cand[i].active = true;
        }
    }

    // 最良候補の経路復元
    std::vector<Node> restore_best() const {
        if (cand.empty()) return {};

        // candはnth_elementにより、0番目に最大（最良）要素が来るとは限らないため探す
        auto best_it = std::max_element(cand.begin(), cand.end(), 
            [](const Cand& a, const Cand& b) { return b > a; }); // a < b (aよりbが大きい)
        
        int best_idx = std::distance(cand.begin(), best_it);

        std::vector<Node> ret(trace.begin() + 1, trace.end());
        int len = ret.size();
        int prog = 0;
        
        for (int i = cand[best_idx].leaf_idx; i < (int)leaf.size() - 1; ++i) {
            int w0 = leaf[i];
            int w1 = leaf[i + 1];
            int rank = w1 - w0;
            if (prog < rank) {
                std::copy(tour.begin() + w0, tour.begin() + (w1 - prog), ret.begin() + (len - rank));
                prog = rank;
            }
        }
        ret.push_back(cand[best_idx].to_node());
        return ret;
    }
};

// ユーザーが呼び出すメイン関数
template <typename State, typename Node, typename Cand>
std::vector<Node> run(
    int max_turn, 
    int beam_width, 
    const State& initial_state, 
    const Cand& initial_cand
) {
    BeamSearchCore<State, Node, Cand> bs(initial_state, initial_cand, beam_width);
    
    for (int turn = 0; turn < max_turn; ++turn) {
        bs.step();
        bs.keep_top_k(beam_width);
    }
    
    return bs.restore_best();
}

} // namespace fast_beam