# TODO

## 未解決

- `verify/copy_shared.pl` の `copy_shared` が Segmentation fault で異常終了する。
  - コピー先では同じ変数の共有を保ち、コピー先を束縛しても元の変数は未束縛のままであること。
- 同ファイルの `copy_variables` も Segmentation fault で異常終了する。
  - コピー元とコピー先の変数が独立し、元の異なる変数がコピー先でも区別されること。
  - 上記2件は `sh verify/copy_shared.sh` で別々のプロセスで確認する。異常終了の原因は未特定。
- `verify/all.pl` の `nested_findall` で、入れ子の `findall/3` が誤った解を返す。
  - 期待値は `[1-[a,b],2-[a,b]]`、実測値は `[a,b,2-[a,b]]`。
- `verify/proof_compare.sh` の `retry/1` で、選言の第1枝が失敗した後、コンパイル版だけ解が得られない。
  - `sh verify/proof_compare.sh` で、インタプリタとコンパイル版の両方が `answer(b)` を1回出力すること。
- `verify/all.pl` の `list_difference_pattern` で、差分リストの末尾を `[]` に直接照合すると失敗する。
  - 末尾を変数で受けてから確認する `list_difference` は成功する。どちらも先頭側が `[a]` になること。
  - `sh verify/all.sh` で差分リストの両ケースと `nested_findall` を確認する。

- DCG 規則の選言内にカットを置くと、コンパイル時に未定義述語のエラーが発生する。
  - 以下を `probe.pl` に保存し、`use_module(compiler).` の後に
    `compile_file('./probe.pl').` を実行すると、`branch/2` のコンパイル中に
    `undefined predicate !,var_v90=var_v103` と表示される。
  - 修正後はコンパイルが成功し、`phrase(branch, [a,b]).` と
    `phrase(branch, [c]).` が成功し、`phrase(branch, [a,c]).` が失敗することを確認する。

  ```prolog
  :- use_module(dcg).
  branch --> ([a], !, [b] ; [c]).
  ```

- インタプリタで、`dynamic` 宣言済みの述語に節がないとき、呼び出しが
  失敗せずに存在エラーになる場合がある。
  - `verify/dyn.pl` を読み込み、`test_fail_then_assert(R1, R2).` を実行すると、
    事実を追加する前に `Existence error dyn1(zzz)` が発生する。
  - 期待する結果は、追加前が `R1 = no`、追加後が `R2 = yes`。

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
