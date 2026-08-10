# heuristic-library

ヒューリスティックコンテスト（AHC 等）用のツール集。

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
