# heuristic-library

ヒューリスティックコンテスト（AHC 等）用の解法テンプレート。

## templates/

提出する解法の土台。使いたいものをコピーして、問題ごとの入出力と評価関数を埋める。

| ファイル | 用途 |
| --- | --- |
| `norm_tamplate.cpp` | 素の解法テンプレート。`Timer` と `Solver` だけの最小構成 |
| `AI_template.cpp` | ゲーム系・ターン制問題用の最小テンプレート |
| `simulated_annealing.cpp` | 焼きなまし。`Config` / `Action` / `State` を埋めて使う |
| `beam_template.cpp` | ビームサーチ。`Action` / `State` / `Node` と重複除去用の `HashMap` 付き |
| `dff_update_beam_search.cpp` | 差分更新ビームサーチ。線形探索の open addressing な連想配列を内蔵（[参考記事](https://eijirou-kyopro.hatenablog.com/entry/2024/02/01/115639)を改造） |
| `best_beam_search.cpp` | 木上の差分更新ビームサーチ（[参考記事](https://trap.jp/post/2920/)）。`State` に `apply` / `revert` / `expand` を書いて `beam::search` を呼ぶ。重複除去・完成時の打ち切り・時間で幅を決める `TimeWidth` 付き |
| `Bitboard.cpp` | 幅 20 列想定のビットボード。`std` に特殊化を追加してハッシュ等に載せられる |
| `MyArray.cpp` | 固定長配列などの自作コンテナ（[参考記事](https://topcoder-tomerun.hatenablog.jp/entry/2021/06/12/134643)を改造） |

## ビルド

`templates/` 側は `#pragma GCC target("avx2")` や `-O3` を前提にしているものがあるので、必要に応じて有効化する。

生成されるバイナリと入出力ファイル（`input/`, `outputs/`, `output.txt` 等）は `.gitignore` で除外している。
