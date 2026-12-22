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

## 2026-12-22 の変更検証

前日版 `3b87d2a6` と当日版 `39566e25`（11コミット分）を別々の一時ディレクトリで
GCC 13.3.0 の標準設定でビルドし、約1時間検証した。

### 前日版でも再現した問題

- [ ] `math` 単独で `injection([a:1,b:2,c:3],[1,2,3],_).` は
  `math_math_select2`、`topology([[],[a]],[a]).` は `math_member` の存在エラーになる。
- [ ] `graph` の `connected(graph([1,2,3],[e(1,2)])).` と同じグラフの
  `strongly_connected/1` は、孤立頂点がある場合に `no` を返さず再帰上限に達する。
- [ ] `double(a).` と `double(b).` をコンパイルすると、生成した C のラベル
  `double` が予約語と衝突する。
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
