# TODO

## 保留

- AddressSanitizer（ASan）と UndefinedBehaviorSanitizer（UBSan）を有効にして
  SCBM-Prolog をビルドし、既存の回帰テスト（`verify/*.sh`、`verify/all.pl`）を実行する。
  - テストの成否に加え、メモリ操作や未定義動作に関する診断の有無を記録する。

- 変数経由の `call/1` を含むコードで、GCC の最適化レベルによって
  リンク時に未定義ラベルのエラーが発生する。原因は未特定。
  - 以下の最小例から生成した C コードを GCC 13.3.0 で検証した。
    `-O2` と `-O3` ではリンクに失敗し、`-O0` では正常に動作した。

  ```prolog
  :- dynamic(dyn1/1).
  probe(X) :- Goal = dyn1(X), call(Goal).
  ```

## 2026-12-25 の変更検証

- [x] `bench/qsort.pl` のコンパイル版を高速化した。SCBM の基本設計と
  `partition/4` の `nondet` 分類を維持し、`library/compiler.pl` の C コード生成を改善した。
  - ① 引数を直接利用して変数生成を削減。② 非空リストの先頭と末尾を直接取得。
  - ③ 比較成功後の cut を直接実行し、呼び出し元の再試行先を再帰先に引き継ぐ。
  - ④ 整数比較が可能な非空リストでは、第1節（A）と第2節（B）の末尾再帰をループ化。
    B は残る節が空リストにのみ一致する事実1つの場合に限定した。
    未束縛の末尾や浮動小数点などでは通常の処理に戻る。

### 性能と正確性

一時コピーに `:- use_module(stdlib).` を追加し、標準の `-O3 -flto` でコンパイル。
50要素を1,000回ソートする `measure(test)` を各12回実行した。
最終比較では実行時間の中央値が 0.09135秒から 0.03773秒に短縮した（58.7%減）。

| 最適化の累積段階 | 中央値（秒） |
|---|---:|
| 最適化前 | 0.09135 |
| ① 変数生成の削減（途中計測） | 0.08263 |
| ② 頭部単一化の効率化（途中計測） | 0.06130 |
| ③ cut の直接実行 | 0.05702 |
| ④-A 第1節のみループ化 | 0.05788 |
| ④-A＋B 両節をループ化 | 0.03773 |

④-A 単独では短縮せず、B との併用で③から33.8%短縮した。
SWI-Prolog の参考値は 0.032〜0.033秒。今回の qsort では未定義ラベルのリンクエラーは
再現しなかった。変数経由の `call/1` に関する保留項目は引き続き未解決。

- 50要素のソート結果を確認。④の適用前後で順方向・逆方向など計1,620件の解と順序が一致した。
  `findall(L,partition(L,3,[1],[4]),Ls)` は cut により `Ls = [[1,4]]` のみ。
- `verify/direct_args.sh` を追加。`sh verify/regression.sh` の再実行でも
  全32スイートが成功した（`verify/all.pl` の74件を含む）。

## 2026-12-23 の変更検証

1.98（`c35e464c`）から 2.00（`16d65a07`）までの10コミットを対象に、GCC 13.3.0 で検証。
2.00 の標準ビルドでは `sh verify/regression.sh` の全31スイート（`all.pl` の74件を含む）と
`python3 verify/mt.py` の1,085件が成功した。

- [ ] `library/python.pl` の `send_python/2` が、標準出力と第2引数が一致しない場合も成功する。
  `make library/python.o` 後、`print(3, end="")` だけを書いた `sum.py` を用意し、
  `use_module(python).` を実行して次の2件を比較する。

  ```prolog
  ?- send_python('sum.py',"4").       % 実際は yes、期待は no
  ?- send_python('sum.py',X),X="4".   % 期待どおり no
  ```

  `compile_file('./library/python.pl',c).` の生成結果では、`Junify` の失敗時も
  直後の `return(Jprove_all(...))` に進む。1.98 では Python モジュールの
  コンパイル自体が失敗したため、発生時期は未確定。

- [ ] `document/PARA2.md` の並列ソート例を単独で読み込み `para(X).` を実行すると、
  `append/3` の存在エラーになる。例の先頭に `:- use_module(stdlib).` を追加した
  一時ファイルでは `para(X),seq(Y),X==Y.` が成功した。

- [ ] 保留中のサニタイザ検証で、ASan 有効時に正常なソースを読み込めない問題を確認。
  新しい作業ディレクトリで以下を実行すると、1.98 と 2.00 の両方で
  `verify/all.pl` 6行目に `Syntax error expected operator call(Goal)` が出る。

  ```sh
  export SCBM_HOME="$PWD" ASAN_OPTIONS=detect_leaks=0
  make scbm CFLAGS='-O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -no-pie'
  printf "['verify/all.pl'].\nhalt.\n" | ./scbm -r
  ```

  2.00 の併用ビルドでは全31スイートが失敗し、回帰ログに ASan・UBSan の診断はなかった。
  各条件で別途ビルドし、ASan 単独でも同じ構文エラーを確認。サニタイザなしでは
  `all.pl` が完走し、UBSan 単独では全31スイートが成功した。リーク検査は未実施。

## 2026-12-22 の変更検証

前日版 `3b87d2a6` と当日版 `39566e25`（11コミット分）を別々の一時ディレクトリで
GCC 13.3.0 の標準設定でビルドし、約1時間検証した。

### 前日版でも再現した問題

- [x] `graph` の `connected(graph([1,2,3],[e(1,2)])).` と同じグラフの
  `strongly_connected/1` は、孤立頂点がある場合に `no` を返さず再帰上限に達する問題を修正。
- [ ] 上記の保留事項と同様の未定義ラベルによるリンク失敗を、次の例でも確認した。
  同じ原因かは未確認。

  ```prolog
  item(a,2).
  item(a,1).
  item(b,3).
  item(b,3).
  item(c,4).
  nested(K,L) :- groupkey(K),findall(X,item(K,X),L).
  groupkey(a).
  groupkey(b).
  groupkey(c).
  groupkey(d).
  ```
