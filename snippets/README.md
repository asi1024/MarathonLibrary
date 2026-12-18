# スニペット索引

日本語、英語、略語のどれでも、ページ内検索（Ctrl+F）で探せます。

## big_integer

| ファイル | 検索語 |
|---|---|
| [big_integer](big_integer/big_integer.h) | 多倍長整数, 任意精度整数, 大きな整数の四則演算, 10進, 16進, BigInt, bignum, big integer |

## common

| ファイル | 検索語 |
|---|---|
| [prelude](common/prelude.h) | ヒューリスティック用の前置き, マクロ, タイマー, 時間計測, 乱数, デバッグ出力, REP, LOG, Timer, XorShift, random, get_param |

## convolution

| ファイル | 検索語 |
|---|---|
| [bitwise_transform](convolution/bitwise_transform.h) | 高速ゼータ変換, 高速メビウス変換, アダマール変換, AND畳み込み, OR畳み込み, XOR畳み込み, 部分集合の和, 上位集合の和, 包除原理, and convolution, or convolution, xor convolution, zeta, Mobius, Walsh-Hadamard, FWHT, SOS DP |
| [convolution_arbitrary_mod](convolution/convolution_arbitrary_mod.h) | 任意modの畳み込み, 畳み込み, 1000000007, 10^9+7, mod 2^64, Garner, CRT, NTT, FFT, arbitrary mod convolution |
| [convolution_f2_64](convolution/convolution_f2_64.h) | GF(2^64)の畳み込み, 標数2の多項式の積, キャリーなし乗算, 加法的FFT, carry-less product, CLMUL, additive FFT |
| [convolution_large](convolution/convolution_large.h) | 長い畳み込み, 長さ2^23超の畳み込み, 998244353, NTT, FFT, large convolution |
| [divisor_transform](convolution/divisor_transform.h) | 約数のゼータ変換, 倍数のゼータ変換, 約数のメビウス変換, 倍数のメビウス変換, 約数系包除, GCD畳み込み, LCM畳み込み, gcd convolution, lcm convolution, Mobius |
| [min_plus_convolution](convolution/min_plus_convolution.h) | min-plus畳み込み, max-plus畳み込み, 凸関数の畳み込み, 凹関数の畳み込み, ミンコフスキー和, min plus convolution, monotone minima, Minkowski sum |
| [multiplicative_convolution](convolution/multiplicative_convolution.h) | 添字の積の畳み込み, 積がmod pでkになる組, mod 2^nの積, 原始根, multiplicative convolution |
| [multivariate_convolution](convolution/multivariate_convolution.h) | 多変数畳み込み, 多変数多項式の積, 多次元の畳み込み, 打ち切り積, multivariate convolution, truncated, multidimensional convolution |
| [multivariate_cyclic_convolution](convolution/multivariate_cyclic_convolution.h) | 多変数巡回畳み込み, 多次元の巡回畳み込み, 多次元DFT, multivariate cyclic convolution, multidimensional convolution |

## data_structure

| ファイル | 検索語 |
|---|---|
| [binary_trie](data_structure/binary_trie.h) | 二分トライ, XORの最小値, XORの最大値, XORしたk番目, 整数の多重集合, binary trie, multiset, xor min, xor max |
| [deque](data_structure/deque.h) | 両端キュー, 固定長のキュー, リングバッファ, ring buffer, circular buffer |
| [fast_set](data_structure/fast_set.h) | 整数の集合, 次の要素, 前の要素, 64分木, ビット集合, mex, fast set, std::set, predecessor, successor, van Emde Boas |
| [fenwick_tree_2d](data_structure/fenwick_tree_2d.h) | 二次元BIT, 2次元BIT, 二次元フェニック木, 矩形和, 矩形加算, 点加算, 2D BIT, 2D Fenwick tree, binary indexed tree, rectangle sum |
| [foldable_deque](data_structure/foldable_deque.h) | SWAG, スライド最小値, スライド最大値, 尺取り法, 両端キュー, 区間の総積, sliding window |
| [hash_map](data_structure/hash_map.h) | ハッシュ表, ハッシュテーブル, 連想配列, 置換表, hash map, hash table, unordered_map, transposition table, associative array |
| [implicit_treap](data_structure/implicit_treap.h) | 平衡二分木, 平衡二分探索木, 列への挿入, 列からの削除, 区間反転, 区間作用, 遅延伝播, implicit treap, BBST, balanced binary search tree, reverse, split, merge |
| [interval_heap](data_structure/interval_heap.h) | 両端優先度付きキュー, 最小値と最大値の取り出し, DEPQ, interval heap, min-max heap, double-ended priority queue |
| [kd_tree](data_structure/kd_tree.h) | k-d木, kd木, 矩形作用, 矩形加算, 矩形和, 矩形の総積, 遅延伝播, k-d tree, kd tree, rectangle |
| [li_chao_tree](data_structure/li_chao_tree.h) | 直線の追加, 線分の追加, 直線群の最小値, 凸包トリック, CHT, convex hull trick, Li Chao tree |
| [mo](data_structure/mo.h) | Moのアルゴリズム, 区間の種類数, 区間の転倒数, 区間クエリのオフライン処理, 平方分割, Mo's algorithm, distinct values, sqrt decomposition |
| [persistent_lazy_segment_tree](data_structure/persistent_lazy_segment_tree.h) | 永続セグメント木, 永続遅延セグメント木, 永続配列, 区間コピー, 区間作用, 永続データ構造, persistent segment tree, range copy |
| [persistent_queue](data_structure/persistent_queue.h) | 永続キュー, 永続データ構造, persistent queue |
| [potentialized_union_find](data_structure/potentialized_union_find.h) | 重み付きUnion-Find, ポテンシャル付きUnion-Find, 重み付きUF, 差の管理, 二部グラフ判定, 素集合データ構造, DSU, weighted union find |
| [range_linear_add_range_min](data_structure/range_linear_add_range_min.h) | 一次関数の区間加算, 等差数列の区間加算, 区間最小値, RMQ, range linear add |
| [range_parallel_union_find](data_structure/range_parallel_union_find.h) | 区間どうしの併合, 平行な併合, ダブリング, 素集合データ構造, Union-Find, DSU |
| [reset_array](data_structure/reset_array.h) | 一括初期化, O(1)での初期化, 訪問済み配列, 世代番号, visited, timestamp |
| [rollback_union_find](data_structure/rollback_union_find.h) | 巻き戻し, 併合の取り消し, undo, オフライン動的連結性, 永続Union-Find, 素集合データ構造, Union-Find, DSU, dynamic connectivity |
| [segment_tree_beats](data_structure/segment_tree_beats.h) | 区間chmin, 区間chmax, 区間加算, 区間和, segment tree beats |
| [sortable_segment_tree](data_structure/sortable_segment_tree.h) | 区間ソート, 一点更新, 区間の総積, range sort |
| [sparse_table](data_structure/sparse_table.h) | スパーステーブル, 疎テーブル, 静的RMQ, 区間最小値, 区間最大値, 区間gcd, 冪等, sparse table, range minimum query |
| [static_range_lis](data_structure/static_range_lis.h) | 区間LIS, 最長増加部分列, range LIS, longest increasing subsequence, seaweed |
| [static_range_mode](data_structure/static_range_mode.h) | 区間最頻値, 最頻値, range mode |
| [wavelet_matrix](data_structure/wavelet_matrix.h) | ウェーブレット行列, 区間k番目, 区間のx未満の個数, 区間のx未満の和, 区間の中央値, 矩形内の点の個数, wavelet matrix, k-th smallest, quantile, range frequency |

## enumerative_combinatorics

| ファイル | 検索語 |
|---|---|
| [binomial_coefficient](enumerative_combinatorics/binomial_coefficient.h) | 二項係数, 組合せ, 任意mod, 合成数の法, 素冪が小さい法, nCk mod m, nCr mod m, Lucas, Granville, binomial coefficient, combination |
| [binomial_prefix_sum](enumerative_combinatorics/binomial_prefix_sum.h) | 二項係数の和, 二項係数の累積和, 二項係数の接頭辞和, nCk, sum of binomial coefficients |
| [count_increasing_sequences](enumerative_combinatorics/count_increasing_sequences.h) | 単調増加列の数え上げ, 広義単調増加列の個数, 各項に上限と下限がある列, 格子路, 格子経路, lattice path, monotone sequence |
| [distinct_subsequences](enumerative_combinatorics/distinct_subsequences.h) | 相異なる部分列の個数, 部分列の数え上げ, distinct subsequences |
| [large_factorial](enumerative_combinatorics/large_factorial.h) | 大きな階乗, 階乗, n! mod p, factorial |
| [q_binomial_coefficient](enumerative_combinatorics/q_binomial_coefficient.h) | q二項係数, ガウス二項係数, q類似, q-analog, q-binomial, Gaussian binomial |
| [stirling_mod_small_prime](enumerative_combinatorics/stirling_mod_small_prime.h) | スターリング数, 小さい素数の法, 第1種, 第2種, 第一種, 第二種, Stirling number |
| [stirling_numbers](enumerative_combinatorics/stirling_numbers.h) | 第1種スターリング数, 第2種スターリング数, 第一種スターリング数, 第二種スターリング数, 集合の分割の個数, ベル数, Stirling number, Bell number |

## geometry

| ファイル | 検索語 |
|---|---|
| [argument_sort](geometry/argument_sort.h) | 偏角ソート, 角度順のソート, atan2, argument sort, polar angle, sort by angle |
| [closest_pair](geometry/closest_pair.h) | 最近点対, 最も近い2点, closest pair |
| [convex_hull](geometry/convex_hull.h) | 凸包, convex hull, monotone chain, Andrew, Graham scan |
| [convex_layers](geometry/convex_layers.h) | 凸包の層, 玉ねぎの皮むき, 凸包を繰り返し取り除く, convex layers, onion peeling |
| [delaunay_triangulation](geometry/delaunay_triangulation.h) | ドロネー三角形分割, デローネ三角形分割, ユークリッド距離の最小全域木, Delaunay triangulation, Euclidean MST |
| [furthest_neighbors](geometry/furthest_neighbors.h) | 最遠点, 凸多角形の各頂点から最も遠い頂点, furthest neighbor, farthest |
| [furthest_pair](geometry/furthest_pair.h) | 最遠点対, 最も遠い2点, 点集合の直径, キャリパー法, furthest pair, farthest pair, rotating calipers |
| [manhattan_mst](geometry/manhattan_mst.h) | マンハッタン距離の最小全域木, Manhattan MST, minimum spanning tree |
| [minimum_enclosing_circle](geometry/minimum_enclosing_circle.h) | 最小包含円, 最小外接円, minimum enclosing circle, smallest enclosing circle, Welzl |
| [point_in_polygon](geometry/point_in_polygon.h) | 多角形の内外判定, 点が多角形の内部にあるか, 境界上の判定, 点包含判定, point in polygon, winding number, crossing number |
| [points_in_triangle](geometry/points_in_triangle.h) | 三角形の内部の点の個数, points in triangle |
| [segment_intersection](geometry/segment_intersection.h) | 線分の交差判定, 線分が交わるか, 経路の自己交差, 線分同士の接触, segment intersection, line segment, cross |

## graph

| ファイル | 検索語 |
|---|---|
| [bipartite_edge_coloring](graph/bipartite_edge_coloring.h) | 二部グラフの辺彩色, 完全マッチングへの分解, edge coloring |
| [bipartite_matching](graph/bipartite_matching.h) | 二部グラフの最大マッチング, 二部マッチング, 最小頂点被覆, 最大独立集合, 最小パス被覆, Hopcroft-Karp, Konig, vertex cover, independent set, bipartite matching |
| [chordal_graph](graph/chordal_graph.h) | 弦グラフ, 完全消去順序, 誘導閉路, perfect elimination ordering, PEO, maximum cardinality search, chordal graph |
| [chromatic_number](graph/chromatic_number.h) | 彩色数, 頂点彩色, グラフの塗り分け, graph coloring, chromatic number |
| [chromatic_polynomial](graph/chromatic_polynomial.h) | 彩色多項式, 彩色の個数, グラフの塗り分けの個数, graph coloring, chromatic polynomial |
| [complement_components](graph/complement_components.h) | 補グラフの連結成分, complement graph, connected components |
| [count_c4](graph/count_c4.h) | 4サイクルの個数, 長さ4の閉路, 四角形, 4-cycle |
| [csr_graph](graph/csr_graph.h) | 隣接リスト, 静的グラフ, compressed sparse row, adjacency list |
| [cycle_detection](graph/cycle_detection.h) | 閉路検出, サイクル検出, 閉路の復元, DAG判定, FindCycle, cycle detection |
| [dial_queue](graph/dial_queue.h) | 優先度付きキュー, 最短路, 小さい整数の重み, 01-BFS, 0-1 BFS, バケットキュー, Dijkstra, bucket queue, priority queue |
| [dijkstra](graph/dijkstra.h) | 最短路, 最短経路, 経路復元, ダイクストラ, shortest path |
| [directed_mst](graph/directed_mst.h) | 最小全域有向木, 最小有向全域木, 最小全域木の有向版, Chu-Liu, Edmonds, minimum spanning arborescence, directed MST |
| [dominator_tree](graph/dominator_tree.h) | 支配木, 必ず通る頂点, 有向グラフの関節点, Lengauer-Tarjan, immediate dominator, dominator tree |
| [enumerate_cliques](graph/enumerate_cliques.h) | クリークの列挙, クリークの個数, 完全部分グラフ, clique |
| [enumerate_triangles](graph/enumerate_triangles.h) | 三角形の列挙, 三角形の個数, 長さ3の閉路, 3-cycle, triangle |
| [eulerian_trail](graph/eulerian_trail.h) | オイラー路, オイラー閉路, オイラー回路, 一筆書き, Hierholzer, Euler path, de Bruijn, Eulerian trail |
| [extreme_set_tree](graph/extreme_set_tree.h) | 最小カット, 大域最小カット, 全域最小カット, 極端集合, global minimum cut, min cut, Stoer-Wagner, Nagamochi |
| [general_matching](graph/general_matching.h) | 一般グラフの最大マッチング, 花アルゴリズム, Edmonds, blossom, general matching |
| [general_weighted_matching](graph/general_weighted_matching.h) | 一般グラフの最大重みマッチング, 重み付きマッチング, 花アルゴリズム, Edmonds, weighted blossom, general weighted matching, maximum weight matching |
| [hungarian](graph/hungarian.h) | 割当問題, 二部グラフの最小重みマッチング, 重み付き二部マッチング, ハンガリアン法, ハンガリー法, assignment problem, Hungarian algorithm |
| [incremental_scc](graph/incremental_scc.h) | 強連結成分, 強連結になる時刻, 辺の追加, オフライン, SCC, strongly connected components |
| [k_shortest_walks](graph/k_shortest_walks.h) | k番目の最短路, k番目に短い経路, K最短路, k-th shortest path, Eppstein |
| [lowlink](graph/lowlink.h) | 橋, 関節点, 二辺連結成分, 二重連結成分, 二点連結成分, bridge, articulation point, cut vertex, two-edge-connected components, biconnected components, BCC, block-cut tree |
| [maximum_independent_set](graph/maximum_independent_set.h) | 最大独立集合, 最大安定集合, 最大クリーク, 最小頂点被覆, maximum clique, vertex cover, maximum independent set |
| [min_cost_b_flow](graph/min_cost_b_flow.h) | 最小費用流, 最小費用循環流, 流量の下限, 負のコスト, 負閉路, 需要と供給, 輸送問題, 双対, ポテンシャル, min cost flow, circulation |
| [minimum_diameter_spanning_tree](graph/minimum_diameter_spanning_tree.h) | 最小直径全域木, 直径が最小の全域木, グラフの中心, absolute center, minimum diameter spanning tree |
| [minimum_steiner_tree](graph/minimum_steiner_tree.h) | 最小シュタイナー木, スタイナー木, 指定した頂点をつなぐ最小コスト, Dreyfus-Wagner, Steiner tree |
| [radix_heap](graph/radix_heap.h) | 優先度付きキュー, 最短路, 単調, 基数ヒープ, Dijkstra, monotone priority queue, radix heap |
| [st_numbering](graph/st_numbering.h) | st順序, st番号付け, 双極向き付け, st-ordering, bipolar orientation, st-numbering |
| [three_edge_connected_components](graph/three_edge_connected_components.h) | 三辺連結成分, 3辺連結成分, three-edge-connected components, 3-edge-connected |
| [tree_decomposition_width_2](graph/tree_decomposition_width_2.h) | 木分解, 木幅, 直並列グラフ, カクタス, treewidth, series-parallel, cactus, tree decomposition |
| [weight_queue](graph/weight_queue.h) | 優先度付きキュー, 最短路, 重みが数種類, Dijkstra, priority queue |

## grid

| ファイル | 検索語 |
|---|---|
| [bit_board](grid/bit_board.h) | ビットボード, 盤面のBFS, 到達できるマス, 連結判定, 最短距離, bitboard, bitset, flood fill |
| [can_flip](grid/can_flip.h) | マスを消しても連結か, マスを加えても連結か, 可逆な遷移, 連結性を保つ近傍, 4連結, 8連結, 穴ができない判定, 飛び地, 連結数, 横井の連結数, 領域の境界の変更, 関節点, 8近傍, Yokoi number, simple point |
| [grid](grid/grid.h) | 盤面, グリッド, 二次元配列の一次元化, 番兵, 隣接マス, 4近傍, sentinel |
| [layout](grid/layout.h) | 盤面の大きさ, 4方向, 上下左右, 移動量, dy, dx |
| [wall](grid/wall.h) | マス間の壁, 迷路, 移動できる方向, 矩形内の壁の個数, maze |

## linear_algebra

| ファイル | 検索語 |
|---|---|
| [characteristic_polynomial](linear_algebra/characteristic_polynomial.h) | 特性多項式, 固有多項式, 固有値, characteristic polynomial, eigenvalue, Hessenberg |
| [determinant](linear_algebra/determinant.h) | 行列式, 全域木の個数, 行列木定理, 有向グラフのオイラー閉路の個数, BEST定理, det, matrix tree theorem |
| [determinant_arbitrary_mod](linear_algebra/determinant_arbitrary_mod.h) | 任意modの行列式, 合成数の法の行列式, det, arbitrary mod |
| [f2_matrix](linear_algebra/f2_matrix.h) | F2上の行列, mod 2の行列, ビット行列, 掃き出し法, 行列積, 階数, ランク, 逆行列, 連立一次方程式, 行列式, ライツアウト, GF(2), bitset, rank, inverse matrix, system of linear equations |
| [f2_subspace](linear_algebra/f2_subspace.h) | 線形部分空間の共通部分, GF(2), Zassenhaus, intersection |
| [gaussian_elimination](linear_algebra/gaussian_elimination.h) | 掃き出し法, ガウスの消去法, 連立一次方程式, 逆行列, 階数, ランク, 余因子行列, Gaussian elimination, Gauss-Jordan, rank, inverse matrix, system of linear equations, adjugate |
| [hafnian](linear_algebra/hafnian.h) | ハフニアン, 完全マッチングの個数, 完全マッチングの数え上げ, 対称行列, perfect matching |
| [matrix_product](linear_algebra/matrix_product.h) | 行列積, 行列累乗, 行列のべき乗, matrix multiplication, matrix product, matrix power |
| [pfaffian](linear_algebra/pfaffian.h) | パフィアン, 交代行列, 歪対称行列, 平面グラフの完全マッチングの個数, skew-symmetric, FKT |
| [sparse_determinant](linear_algebra/sparse_determinant.h) | 疎行列の行列式, det, sparse matrix, Wiedemann, black box |

## number_theory

| ファイル | 検索語 |
|---|---|
| [count_primes](number_theory/count_primes.h) | 素数の個数, n以下の素数の数え上げ, 素数計数関数, prime counting, Lucy, Min_25, Meissel-Lehmer |
| [count_squarefree](number_theory/count_squarefree.h) | 無平方数の個数, 平方因子をもたない整数, メビウス関数, square-free, Mobius, Mertens |
| [dirichlet_series](number_theory/dirichlet_series.h) | ディリクレ積, ディリクレ級数, 数論的関数の累積和, メビウス関数の和, φ関数の和, n/iの商の列挙, Dirichlet convolution, Mertens, totient sum, enumerate quotients |
| [discrete_logarithm](number_theory/discrete_logarithm.h) | 離散対数, 離散対数問題, discrete logarithm, BSGS, baby-step giant-step |
| [divisors](number_theory/divisors.h) | 約数列挙, 約数の列挙, 約数の個数, enumerate divisors |
| [euler_phi](number_theory/euler_phi.h) | オイラーのφ関数, オイラー関数, トーシェント関数, 互いに素な整数の個数, オイラーの定理, Euler's phi, totient |
| [factorize](number_theory/factorize.h) | 素因数分解, 素因数, ポラードのロー法, prime factorization, Pollard's rho |
| [gaussian_integer](number_theory/gaussian_integer.h) | ガウス整数, 複素数の最大公約数, Gaussian integer, gcd |
| [is_prime](number_theory/is_prime.h) | 素数判定, ミラー・ラビン, primality test, Miller-Rabin |
| [kth_root_integer](number_theory/kth_root_integer.h) | 整数のk乗根, k乗根の切り捨て, 整数の平方根, 立方根, k-th root, isqrt, integer square root |
| [kth_root_mod](number_theory/kth_root_mod.h) | mod pのk乗根, k乗剰余, 冪剰余, k-th root, Adleman-Manders-Miller |
| [min_of_mod_of_linear](number_theory/min_of_mod_of_linear.h) | 一次関数のmodの最小値, (ax+b) mod mの最小値, min of mod of linear |
| [montgomery64](number_theory/montgomery64.h) | モンゴメリ乗算, 64ビットの法での乗算, modint, Montgomery multiplication, modular multiplication |
| [multiplicative_sum](number_theory/multiplicative_sum.h) | 乗法的関数の和, 乗法的関数の累積和, 素数の和, φ関数の和, 約数の個数の和, Min_25篩, Min_25 sieve, multiplicative function, prime sum |
| [nim_product](number_theory/nim_product.h) | ニム積, nim積, nimber, nim product, nim multiplication |
| [pell_equation](number_theory/pell_equation.h) | ペル方程式, 一般化ペル方程式, x^2-dy^2=1, x^2-dy^2=n, 平方根の連分数展開, LMM, Pell's equation, generalized Pell equation, continued fraction |
| [prime_discrete_logarithm](number_theory/prime_discrete_logarithm.h) | 離散対数, 法が固定の離散対数の大量クエリ, 原始根, discrete logarithm, index calculus |
| [prime_sieve](number_theory/prime_sieve.h) | 素数列挙, 素数の列挙, エラトステネスの篩, 区分篩, sieve of Eratosthenes, segmented sieve, enumerate primes |
| [primitive_root](number_theory/primitive_root.h) | 原始根, 生成元, primitive root, generator |
| [sqrt_mod](number_theory/sqrt_mod.h) | mod pの平方根, 平方剰余, square root, quadratic residue, Cipolla, Tonelli-Shanks |
| [stern_brocot](number_theory/stern_brocot.h) | Stern-Brocot木, 有理近似, 分数の近似, 連分数, Stern-Brocot tree, rational approximation, Farey |
| [tetration_mod](number_theory/tetration_mod.h) | テトレーション, 冪の塔, 指数タワー, a^a^a, tetration, power tower |
| [two_square_sum](number_theory/two_square_sum.h) | 二平方和, 二つの平方数の和, x^2+y^2=n, sum of two squares |

## other

| ファイル | 検索語 |
|---|---|
| [longest_increasing_subsequence](other/longest_increasing_subsequence.h) | 最長増加部分列, LIS, longest increasing subsequence, patience sorting |
| [schreier_sims](other/schreier_sims.h) | 置換群, 置換の生成する群, 群の位数, 群の所属判定, Schreier-Sims, permutation group |
| [sum_of_exponential_times_polynomial](other/sum_of_exponential_times_polynomial.h) | 等比数列と多項式の積の和, r^i i^dの和, 等差×等比の和, 冪乗和, べき乗和, sum of exponential times polynomial, sum of powers |

## polynomial

| ファイル | 検索語 |
|---|---|
| [berlekamp_massey](polynomial/berlekamp_massey.h) | 線形漸化式の復元, 最短の線形漸化式, Berlekamp-Massey, linear recurrence |
| [bostan_mori](polynomial/bostan_mori.h) | 線形漸化式の第k項, 有理式の係数, フィボナッチ数, きたまさ法, Bostan-Mori, Kitamasa, linear recurrence, k-th term |
| [chirp_z](polynomial/chirp_z.h) | 等比数列上の多点評価, 等比数列上の補間, chirp z-transform, Bluestein, geometric sequence |
| [fps_composition](polynomial/fps_composition.h) | 形式的冪級数の合成, f(g(x)), Kinoshita-Li, composition |
| [fps_compositional_inverse](polynomial/fps_compositional_inverse.h) | 形式的冪級数の逆関数, 合成逆, 冪射影, ラグランジュの反転公式, compositional inverse, power projection, Lagrange inversion |
| [fps_exp](polynomial/fps_exp.h) | 形式的冪級数のexp, 指数関数, 部分和問題の個数, exponential, subset sum |
| [fps_inv](polynomial/fps_inv.h) | 形式的冪級数の逆元, 逆数, 1/f, ニュートン法, 分割数, ベルヌーイ数, inverse, partition function |
| [fps_inv_2d](polynomial/fps_inv_2d.h) | 二変数の形式的冪級数の逆元, 2変数, bivariate, inverse |
| [fps_log](polynomial/fps_log.h) | 形式的冪級数のlog, 対数, logarithm |
| [fps_pow](polynomial/fps_pow.h) | 形式的冪級数の累乗, k乗, 多項式の累乗, power |
| [fps_sparse](polynomial/fps_sparse.h) | 疎な形式的冪級数, 疎な多項式, 疎な逆元, 疎な累乗, sparse, inv, exp, log, pow, sqrt |
| [fps_sqrt](polynomial/fps_sqrt.h) | 形式的冪級数の平方根, square root |
| [multipoint_evaluation](polynomial/multipoint_evaluation.h) | 多点評価, 部分積木, multipoint evaluation, subproduct tree |
| [newton_basis](polynomial/newton_basis.h) | ニュートン基底, 基底の変換, 差商, 下降冪, Newton basis, divided difference, falling factorial |
| [polynomial_division](polynomial/polynomial_division.h) | 多項式の除算, 多項式の割り算, 多項式の商と余り, 多項式の剰余, division of polynomials, quotient, remainder |
| [polynomial_factorization](polynomial/polynomial_factorization.h) | 多項式の因数分解, 既約分解, 既約多項式, 無平方分解, polynomial factorization, irreducible, Berlekamp, Cantor-Zassenhaus |
| [polynomial_gcd](polynomial/polynomial_gcd.h) | 多項式の最大公約数, 拡張ユークリッド互除法, 多項式を法とする逆元, half-GCD, Bezout, inverse of polynomials |
| [polynomial_interpolation](polynomial/polynomial_interpolation.h) | 多項式補間, ラグランジュ補間, polynomial interpolation, Lagrange interpolation |
| [polynomial_prefix_sum](polynomial/polynomial_prefix_sum.h) | 多項式の累積和, 冪乗和, べき乗和, ベルヌーイ数, Faulhaber, Bernoulli, sum of powers |
| [polynomial_product](polynomial/polynomial_product.h) | 多項式の総積, 多数の多項式の積, product of polynomials |
| [polynomial_roots](polynomial/polynomial_roots.h) | 多項式の根, 方程式の解の列挙, root finding, Cantor-Zassenhaus |
| [shift_of_sampling_points](polynomial/shift_of_sampling_points.h) | 標本点シフト, 標本点の平行移動, ラグランジュ補間, shift of sampling points |
| [taylor_shift](polynomial/taylor_shift.h) | テイラーシフト, 多項式の平行移動, f(x+c), Taylor shift |

## search

| ファイル | 検索語 |
|---|---|
| [beam_search](search/beam_search.h) | ビームサーチ, 差分更新, 重複除去, 複数ターンかかる行動, ターン飛ばし, chokudaiサーチ, beam search |
| [simulated_annealing](search/simulated_annealing.h) | 焼きなまし法, 山登り法, 局所探索, 温度, simulated annealing, hill climbing |

## set_power_series

| ファイル | 検索語 |
|---|---|
| [set_power_series_composite](set_power_series/set_power_series_composite.h) | 集合冪級数の合成, 多項式と集合冪級数の合成, set power series, composition |
| [set_power_series_exp](set_power_series/set_power_series_exp.h) | 集合冪級数のexp, 集合の分割にわたる和, set power series, set partition |
| [set_power_series_log](set_power_series/set_power_series_log.h) | 集合冪級数のlog, 連結グラフの数え上げ, 連結なものの数え上げ, set power series |
| [set_power_series_power_projection](set_power_series/set_power_series_power_projection.h) | 集合冪級数の冪射影, 集合冪級数の冪の列挙, set power series, power projection |
| [subset_convolution](set_power_series/subset_convolution.h) | 部分集合畳み込み, 集合冪級数の積, 互いに素な集合への分割, ランク付きゼータ変換, subset convolution, ranked zeta |

## string

| ファイル | 検索語 |
|---|---|
| [aho_corasick](string/aho_corasick.h) | エイホ・コラシック法, 複数パターンの検索, 文字列検索, パターンの出現回数, トライ木, Aho-Corasick, trie, KMP, pattern matching |
| [double_ended_eertree](string/double_ended_eertree.h) | 両端に追加できる回文木, 回文木, 相異なる回文の個数, palindromic tree, palindrome, double-ended |
| [eertree](string/eertree.h) | 回文木, 相異なる回文の個数, 回文の出現回数, palindromic tree, palindrome |
| [lyndon_factorization](string/lyndon_factorization.h) | リンドン分解, Lyndon分解, Lyndon語, 辞書順最小の巡回シフト, Lyndon factorization, Duval, minimum rotation |
| [manacher](string/manacher.h) | 最長回文, 回文半径, 部分文字列の回文判定, 回文の列挙, palindrome |
| [prefix_substring_lcs](string/prefix_substring_lcs.h) | 最長共通部分列, 接頭辞と部分文字列のLCS, longest common subsequence, seaweed |
| [runs](string/runs.h) | 文字列の繰り返し, 文字列の周期, 連続する同じ文字列, run enumerate, period, repetition, tandem repeat |
| [wildcard_matching](string/wildcard_matching.h) | ワイルドカード付きの文字列検索, 文字列検索, wildcard pattern matching |

## tree

| ファイル | 検索語 |
|---|---|
| [cartesian_tree](tree/cartesian_tree.h) | デカルト木, ヒストグラムの最大長方形, 次に小さい要素, Cartesian tree, largest rectangle |
| [centroid_decomposition](tree/centroid_decomposition.h) | 重心分解, 木の重心, 距離ごとの頂点対の個数, centroid decomposition |
| [contour_fenwick_tree](tree/contour_fenwick_tree.h) | 距離がd以下の頂点の和, 距離が[l, r)の頂点への加算, 重心分解, contour query, centroid decomposition |
| [euler_tour_tree](tree/euler_tour_tree.h) | オイラーツアー木, 動的木, 辺の追加と削除, 部分木の総積, 部分木への作用, 森の連結判定, Euler tour tree, ETT, dynamic tree, link, cut |
| [heavy_light_decomposition](tree/heavy_light_decomposition.h) | HL分解, HLD, 重軽分解, パスクエリ, 部分木クエリ, オイラーツアー, 最小共通祖先, 最近共通祖先, k個上の祖先, パス上のk番目の頂点, 2頂点間の距離, LCA, lowest common ancestor, level ancestor, heavy-light decomposition, Euler tour |
| [link_cut_tree](tree/link_cut_tree.h) | 動的木, 辺の追加と削除, パスの総積, 根の変更, 森の連結判定, 辺を追加していく最小全域森, link-cut tree, link cut tree, LCT, dynamic tree, evert |
| [min_inversion_topological_order](tree/min_inversion_topological_order.h) | 木のトポロジカル順序, 転倒数の最小化, 親が先という制約つきの並べ替え, トポロジカルソート, topological order, inversion, 01 on tree |
| [permutation_tree](tree/permutation_tree.h) | 順列木, 順列の共通区間, 値が連続する区間, 析合木, permutation tree, common interval |
| [rerooting](tree/rerooting.h) | 全方位木DP, 全方位DP, 各頂点を根とした木DP, rerooting DP |
| [rooted_tree_isomorphism](tree/rooted_tree_isomorphism.h) | 根付き木の同型判定, 木の同型, 木のハッシュ, tree isomorphism, tree hash |
| [static_top_tree](tree/static_top_tree.h) | 木DPの更新, 動的木DP, 動的DP, 一点更新, static top tree, dynamic DP, dynamic tree DP |
| [tree_diameter](tree/tree_diameter.h) | 木の直径, 木の最長パス, 最遠頂点, tree diameter, longest path |

## util

| ファイル | 検索語 |
|---|---|
| [multivariate_normal](util/multivariate_normal.h) | ベイズ推定, カルマンフィルタ, 多変量正規分布, 事後分布, 観測から隠れた値の推定, 正規乱数, トンプソンサンプリング, Bayesian inference, Kalman filter, Gaussian, posterior |
| [profiler](util/profiler.h) | 実行時間の計測, 処理時間の内訳, 通過回数, プロファイラ, profiler |
