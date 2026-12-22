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

### 修正済み　コンパイル版の once/1 で誤答と応答停止

- [x] `jump.h` の `Sreplace()` で証明列の端を置換するとき、隣接要素が
  `NIL` ならそのリンクを書き換えないようにした。`verify/once.sh` に再現例と
  最初の解だけを返す検証を追加。修正後は両方式で下表の期待値に一致した。

`short.pl` に次の内容を保存する。前日版では組み込みの `once/1` を使うため、先頭行だけ省く。

```prolog
:- use_module(extlib).
choice(a).
choice(b).
pick(X) :- once(choice(X)).
direct :- call(choice(a)).
alone :- once(true).
```

`use_module(compiler).`、`compile_file('./short.pl').` の順でコンパイルする。
各行の検証は新しいプロセスで `reconsult('./short.o').` を実行してから、
表の問い合わせを一つずつ入力する。

| 問い合わせの順番 | 期待値 | 修正前のコンパイル結果 |
| --- | --- | --- |
| `alone.` → `pick(a).` → `alone.` | yes → yes → yes | yes → no → no |
| `direct.` → `alone.` | yes → yes | yes → 15秒でタイムアウト（2回中2回） |

当日版のインタプリタと前日版の両方式ではすべて期待どおり。
修正前に誤答した `once(member(a,[a,b]))` も修正後は成功した（`stdlib` 併用）。

### 修正済み　節末のカットで呼び出し元の解が欠落する

- [x] `library/compiler.pl` で通常のカット、選言内のカット、メタコールの
  カット後に、`pc` をカット自身に保持して `success` に進むようにした。
  以前は証明列の末尾で `pc` が `NIL` になり、呼び出し元へ遡れなかった。

  ```prolog
  choice(a).
  choice(b).
  inner(Y) :- choice(Y), !.
  outside(X,Y) :- choice(X), inner(Y).
  ```

  `outside(X,Y),write(result(X,Y)),nl,fail.` は両方式で
  `result(a,a)`、`result(b,a)` の順に返る。`verify/cut_scope.sh` で
  末尾に `, true` を加えた場合や `once(choice(Y))`、選言、再帰、`call(!)`
  についても解の順序と件数を確認した。

### call/1 と not/1 の単一ゴール制限

- [ ] コンパイル版でも `document/ISO-Differences.md` の制限が適用されるか確認する。
  次のファイルを読み込み、各述語を個別に呼ぶと、当日版のインタプリタは
  いずれも `Not callable`、コンパイル版はすべて `yes` となる。
  前日版では両方式とも `yes`。コンパイル版の挙動は以前から変わっていない。

  ```prolog
  :- use_module(stdlib).
  conj :- call((true,true)).
  disj :- call((fail;true)).
  neg :- not((true,fail)).
  forward(G) :- call(G).
  indirect :- forward((true,true)).
  ```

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

### 通過した検証

- `make all` で両版の `scbm` と `edlog` をビルド。当日版の
  `sh verify/regression.sh` は全21スイート成功（`all.pl` は74件全件成功）。
- 選言の前後に非決定性述語や失敗する分岐を置いた8,772ケースで、
  両方式とも解の内容・順序・件数が期待値と一致（各方式で計29,336解）。
- `unify_with_occurs_check/2` は生成した項の対について、独立に計算した成否と
  インタプリタで40万件、コンパイル版でそのうち4万件が一致。
- `copy_term/2` は最大100種類の変数を含むリストの成功・失敗4万件を
  インタプリタで確認。匿名変数、変数共有、再試行など追加10件は両方式で成功。
- 空の動的述語の再登録、`bagof/3`・`setof/3` の出力不一致後の次グループ探索、
  `findall/3` の空解・入れ子、`maplist` の複数解、`forall/2` の成否も確認した。
