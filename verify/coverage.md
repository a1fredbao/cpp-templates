# 公开接口的题目验证与执行覆盖率

覆盖目标为 `src/alfred` 已实现、最终暴露给使用者的接口。内部 helper 随调用方间接验证，
不要求各自独立选题；`thirdparty` 和只有 TODO 的头文件不算已实现算法。
所有新增 C++ 验证入口都解决 AOJ 或 Library Checker 的正式题目，没有新增 standalone。

题目验证与代码执行覆盖率是两种证据：下面的映射说明哪些公开接口负责生成判题答案；
gcovr 报告说明官方数据实际执行了哪些函数、行和分支。题目通过不保证所有边界都被出到，
模板没有实例化时也不会产生 gcov 函数记录，不能据此宣称公开接口已 100% 覆盖。

## 算法、数据结构与图

| 公开接口 | 正式题目 / 入口 | 尚未获得外部题覆盖的公开功能 |
| --- | --- | --- |
| `Mess::insert/init/clear/origin/query/exist/size`、构造 | LC static_range_frequency；AOJ DPL_1_D | variadic insert 重载 |
| `count_pair` | AOJ ALDS1_5_D | — |
| `radix_sort` 32/64 位排序 | AOJ ALDS1_6_A、ITP2_5_A | 其他位宽的实例化 |
| `AppearStats::init/count/first/last`、构造 | LC static_range_frequency；AOJ ALDS1_14_A 的 first/last 两个入口 | 部分非零 base 便利形式 |
| `BinaryAlarm::monitor/increase/fetch` | 仍仅有原 standalone | 尚未找到匹配的 AOJ / LC 题 |
| `BinaryTrie::insert/operator[]/query_min/query_max`、计数删除 | LC set_xor_min 的两个入口；max 入口对查询位取补 | 带位置的 insert、query_ub |
| `cartesian` | LC cartesian_tree | 官方题不含空输入 |
| `ChthollyTree::init/assign/query`、默认构造 | AOJ DSL_2_D | modify、begin/end、带 n 构造仍仅原回归；通用区间加/和题最坏复杂度不适配此结构 |
| `DSU::merge/directed_merge/same`、构造与 init | LC unionfind 的两个入口 | size |
| `Fenwick::update/query` 的前缀/区间形式、构造与 init | LC point_add_range_sum；AOJ DPL_1_D 的 max monoid | clear |
| `HashMap::init/set/get/operator[]/contains`、构造 | LC associative_array 的两个入口 | size、clear 仍保留原回归 |
| `PrioritySet::insert/erase/top`、vector 构造、两种比较方向 | LC double_ended_priority_queue | size、empty、默认构造未单独实例化 |
| `CancelDSU::merge/same/cancel/init`、默认构造 | LC persistent_unionfind | size、带 n 构造未单独实例化 |
| `SparseTable::query/disjoint_query/init`、构造 | LC staticrmq、static_range_sum | 非法/空区间不在题目定义域 |
| `WeightedDSU::merge/same/distance/init` | LC unionfind_with_potential | 构造形式并非逐个单独实例化 |
| `MaxFlow::init/add/maxflow/edges`、构造 | AOJ GRL_6_A；LC bipartitematching | — |
| `MCMF_SPFA`、`MCMF_Dijkstra` 的 init/add/maxflow/edges、构造 | AOJ GRL_6_B 两个入口；LC assignment 两个入口 | 负环不属于这些题的受支持输入 |
| `BipartiteMatching::add_edge/max_matching/matching`、构造 | LC bipartitematching | — |
| `TwoSAT::init/add/conduct/same/diff/set/has_solution/solve` | LC two_sat；重复文字和互补子句对自然转为快捷约束 | 以官方数据实际执行的分支为准 |

`link_cut_tree.hpp`、`scc.hpp`、`ebcc.hpp` 目前只有 TODO，没有可调用算法。

费用流的 AOJ 入口通过附加容量 F 的源边求指定流量，并由 `edges()` 中的最终流量重建费用；
Assignment 入口用边记录重建排列。负费用输入直接来自 Assignment 官方题。
Dijkstra Assignment 入口关闭 assert，验证 Release 构建仍实际执行势能初始化。
基数排序的 64 位入口将题目中的有符号坐标对编码为保序的 64 位键，排序结果决定完整输出。

## 数学

| 公开接口 | 正式题目 / 入口 | 尚未获得外部题覆盖的公开功能 |
| --- | --- | --- |
| `gcd`、`phi`、`euler_sieve` | AOJ ALDS1_1_B、NTL_1_D、0009 | ValueRangeGCD |
| 素性判定、分解、模平方根 | LC primality_test、factorize、sqrt_mod | — |
| `floor_sum` | LC sum_of_floor_of_linear | 有符号负 a/b 分支 |
| `Comb::binom/fac/invfac` 及初始化 | LC binomial_coefficient_prime_mod | inv、ibinom/perm/catalan |
| `ModInt`、`DynamicModInt` 常规算术、pow/inv、val、模数设置 | 多项式、组合数、sqrt_mod；AOJ NTL_1_B；LC montmort_number_mod 的任意模加减乘 | 接近 `2^31` 的高模边界未被官方题覆盖；负指数仍保留原 standalone |
| `and_conv/xor_conv/or_conv` 的 modint 形式 | LC bitwise_and_convolution、bitwise_xor_convolution；OR 入口通过 De Morgan 变换解 AND 题 | xor_conv 的通用整数重载 |
| `Matrix` 构造、矩阵乘、矩阵向量乘、`power` | LC matrix_product；AOJ ITP1_6_D、ALDS1_10_A | 部分构造形式未独立实例化 |
| `XORBasis::insert/min/rebuild/size` | LC intersection_of_f2_vector_spaces | max、kth、rank |
| `Poly` 乘法、inv/log/exp/sqrt/pow、eval/interpolate | LC convolution_mod、inv/log/exp/sqrt/pow_of_formal_power_series、multipoint_evaluation、polynomial_interpolation | 部分便利运算/重载未独立选题 |
| `Poly::berlekamp_massey/linear_recurrence/trunc` | LC find_linear_recurrence、kth_term_of_linearly_recurrent_sequence | — |
| `Lagrange` 构造、insert/query/coef | LC polynomial_interpolation、multipoint_evaluation | cont_lagrange、sum_of_kth_powers 仍保留原回归 |
| `SOLPower::power` | AOJ NTL_1_B，输入底数为 2 时走固定底数表 | 其他编译期底数、合数模 `P=false` 路径未覆盖 |

二次复杂度的 Lagrange 仅用于官方小规模输入，大规模输入使用同题的快速 `Poly` 实现；
两个分支都直接生成判题答案。内部 batch inverse、NTT/FWT 的子步骤不再单独要求选题。

XORBasis 的交空间入口将向量与其对另一空间取 `min` 后的余向量组成 60 位向量，
通过 `insert/min` 消去，余向量部分为零时得到交空间向量，最后用 `rebuild/size` 输出基底。
`max/kth/rank` 尚无匹配的正式题覆盖。

[Montmort Number Mod 官方题](https://judge.yosupo.jp/problem/montmort_number_mod)允许 `1<=M<=10^9`。
入口使用 `D_i=i*D_{i-1}+(-1)^i`，`M=1` 直接输出零，其余使用静态或动态模整数，
并由 `FastIO` 的 `.val()` 适配输出。该题暴露了偶数模数下加减法可能留下非规范余数的问题。
修复统一保持内部余数为 `[0,M)`（canonical residue），包括奇数模数的 Montgomery 表示，
使加减乘与 `val()` 使用一致的不变量。这里的任意模题目上限为 `10^9`，
不能据此宣称已验证接口所允许的、接近 `2^31` 的模数边界。

## 字符串与基础接口

| 公开接口 | 正式题目 / 入口 | 尚未获得外部题覆盖的公开功能 |
| --- | --- | --- |
| `kmp`（含 prefix_function）、`z_function` | AOJ ALDS1_14_B；LC zalgorithm | 官方题没有空串输入 |
| `HashedString` 构造/init/check_same/get_hash/check_period | AOJ 0528、ALDS1_14_B；LC enumerate_palindromes | 哈希碰撞不是 coverage 能消除的性质 |
| `PalindromeCheck` 构造/init/check | AOJ 0063；LC enumerate_palindromes | — |
| `SuffixArray` 构造/get_sa/get_h/get_rnk/lcp | LC suffixarray、number_of_substrings、longest_common_substring；AOJ 0528 | — |
| FastIO 整数、字符串、字符、128 位读写/flush、`.val()` 适配，以及 fast_read/write/writeln | LC many_aplusb、many_aplusb_128bit、montmort_number_mod；AOJ ITP1_9_B、ITP1_8_A、ITP2_5_A | — |
| optimizeIO、write_vec | 标准流入口；LC static_convex_hull | write_vec 的另一种排版参数 |
| chkmin/chkmax、in_range、floor_div/ceil_div、range_traverse | AOJ ITP1_4_D、ITP1_2_B、ITP1_4_A、0008 | 整除的负数分支 |
| `isqrt<u64/u128/i128>` | LC kth_root_integer | u128 高 64 位非零输入、i128 负数分支 |

AC 自动机、回文自动机、后缀自动机、Lyndon 头文件当前只有 TODO。
随机种子、散列桶 helper 和类型 traits 随上层调用使用；`rand_seq`、float128 的适配函数和
`abs(i128)` 尚无外部题验证。
`debug.hpp` 的调试输出宏、断言宏与 `Stopwatch` 也尚无 AOJ / LC 题目映射。
更详细的题意、约束与官方来源见 [string/core 调查](coverage-string-research.md)。

## 几何

已有 30 个 AOJ 入口、4 个 Library Checker 入口，继续使用原正式题验证。
公开几何算法的对应题目见 [几何模块文档](../src/alfred/geometry/README.md#外部题目验证)。
其中投影/反射/方向、平行垂直、交点/相交/距离、面积/包含、凸包/直径/裁剪、
半平面交、最小覆盖圆、包围矩形面积、Minkowski 和/凸距、圆关系/交点/切线/交面积已有题目。

尚未匹配独立正式题：`centroid`、`segment_in_polygon`、`max_triangle_area`、
最小周长矩形的结果，以及 `circle_segment_intersection` 的过滤分支。
点的基本运算和几何判定 helper 随这些公开算法间接执行。

## 已有 standalone 的处理

删除原 fast-io、poly、radix-sort 三个 standalone：分别由正式 IO 题、多项式与递推题、
32/64 位排序题替代。原 radix-sort 曾分配一亿个元素，正式题入口也移除了这项常驻负担。
精简 recovered-ds，移除重复的 Cartesian/PrioritySet 块；精简 recovered-math，
移除 batch inverse/Lagrange/SOLPower 块。

保留的三个原 standalone 仍有未替代的公开接口回归：
modint 的负指数等边界；BinaryAlarm、HashMap clear/size、Chtholly modify；
连续插值与幂和。它们继续运行在普通 verify 中，**不计入下面的官方题 coverage**。

## 生成与查看执行报告

需要 `competitive-verifier`、GNU g++ 与同版本 gcov、gcovr 8.8：

```sh
uv tool install competitive-verifier
uv tool install gcovr==8.8
python3 tools/coverage.py

# macOS 的 g++ / gcov 通常带版本后缀：
python3 tools/coverage.py --cxx g++-16 --gcov gcov-16

# 可只检查选定的正式题；报告会记录选区，不能当作全库结果：
python3 tools/coverage.py verify/library_checker/polynomial
```

打开 `build/coverage/report/index.html`，点击文件后查看函数列表、执行次数和源码分支。
`coverage.json` 保留逐函数数据，`coverage.xml` 为 Cobertura，`summary.md` 提供摘要。
未产生 profile 的头文件也列入报告；没有实例化的模板仍没有函数统计，须结合上面的接口表。

脚本使用独立的 `build/coverage/native` 原生缓存及 `build/coverage/verify` 结果目录，
以 `-O1 --coverage -fno-inline` 编译，每轮清除旧 profile 并强制重跑，不复用旧成功结果。
一级优化用于控制官方大数据的插桩开销；编译器可能合并或移除部分源行/分支，
行与分支指标应按这一构建解释，公开接口选题表不依赖这些优化后的百分比。
`--no-download` 只复用这一独立缓存中的官方数据。插桩轮的默认单例时限为 60 秒，
可用 `--tle` 调整；它用于测量执行覆盖，不用于声称比赛时限内的性能。
编译/判题失败或 skipped 都导致非零退出。只要已生成 `.gcno`，失败轮仍尝试生成
标记为 partial 的摘要与 HTML；若没有任何 `.gcno`，仅保留终端或 Actions 日志，
不会产生覆盖报告。报告生成工具本身失败时也应以日志为准。

GitHub Actions 的 `verify` workflow 增加独立 coverage job：

- Actions Summary 显示摘要，`Coverage-Linux` artifact 保存完整 HTML/JSON/XML，保留 30 天。
- main 分支成功后，现有 GitHub Pages 流程将报告发布到站点的 `coverage/`。
- PR 运行也生成 artifact；它不替换 main 的公开报告。

报告只统计 `src/alfred/*.hpp`，排除 thirdparty、验证入口和聚合 all.hpp。
原始函数指标包含编译器实际发出的 helper/模板实例；公开接口是否有题目依据以上表格判断，
不设置要求 helper 凑满的全局函数覆盖率门槛。

## 官方来源

- [AOJ 官方题目入口](https://judge.u-aizu.ac.jp/onlinejudge/)，具体问题链接写在每个 AOJ driver 第一行。
- [Library Checker 官方题库](https://github.com/yosupo06/library-checker-problems)，题面和生成器为约束及数据依据。
- [Library Checker 正式题](https://judge.yosupo.jp/)，每个 LC driver 第一行指定对应题。
- [gcovr 官方文档](https://gcovr.com/en/stable/)，本工具实际使用 8.8 的 HTML/JSON/Cobertura 输出。
- [competitive-verifier 官方 Action](https://github.com/competitive-verifier/actions/tree/v2/download-verify-artifact)，
  现有 download-all 流程同时取回 Coverage artifact，再复制到 Pages。
