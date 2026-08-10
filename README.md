# heuristic-library

ヒューリスティックコンテスト（AHC 等）用のツールと解法テンプレート。

## テンプレート（`templates/`）

| ファイル | 用途 |
| --- | --- |
| `norm_tamplate.cpp` | 素の解法テンプレート。`Timer` と `Solver` だけの最小構成 |
| `AI_template.cpp` | ゲーム系・ターン制問題用の最小テンプレート |
| `simulated_annealing.cpp` | 焼きなまし。`Config` / `Action` / `State` を埋めて使う |
| `beam_template.cpp` | ビームサーチ。`Action` / `State` / `Node` と重複除去用の `HashMap` 付き |
| `dff_update_beam_search.cpp` | 差分更新ビームサーチ。線形探索の open addressing な連想配列を内蔵（[参考記事](https://eijirou-kyopro.hatenablog.com/entry/2024/02/01/115639)を改造） |
| `best_beam_search.cpp` | ビームサーチを `fast_beam` 名前空間に閉じ込めた版。`BeamSearchCore` を隠して呼び出し口だけ公開 |
| `Bitboard.cpp` | 幅 20 列想定のビットボード。`std` に特殊化を追加してハッシュ等に載せられる |
| `MyArray.cpp` | 固定長配列などの自作コンテナ（[参考記事](https://topcoder-tomerun.hatenablog.jp/entry/2021/06/12/134643)を改造） |

## ツール

| ファイル | 用途 |
| --- | --- |
| `anneal_parameter.cpp` | 焼きなましでパラメータ自体を探索するテンプレート。`multitest` で複数ケースのスコア和を目的関数にする |
| `annealing_temperature.cpp` | 温度スケジュールの数列を出力する。線形／等比を切り替えて使う |
| `can_del.cpp` | 3x3 の周囲状況から、連結性を保ったまま中心マスを削除できるパターンを全列挙する |
| `make_testcase.cpp` | ローカル用テストケースを `input/inputNN.txt` に生成する |
| `multi_execution.cpp` | 複数ケースを連続実行し、スコアの平均と標準偏差を集計する |

## ビルド

```sh
g++ -std=c++20 -O2 -o make_testcase make_testcase.cpp
```

生成されるバイナリと入出力ファイル（`input/`, `outputs/`, `output.txt` 等）は `.gitignore` で除外している。
