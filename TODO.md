# TODO

## 未解決

- `bagof/3` と `setof/3` が第3引数の単一化に失敗しても成功する。
  - `bagof(a,true,[b]).` と `setof(a,true,[b]).` はどちらも期待値が `no`、実測値が `yes`。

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
