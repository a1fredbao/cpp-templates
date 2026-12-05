# String / core 外部题覆盖调查

调查日期：2026-11-29。范围为 `src/alfred/string`、`src/alfred/core` 中已实现、最终暴露给使用者的接口。内部 helper 随公开接口间接验证。

## 一手资料

Library Checker 来源为其[官方题库仓库](https://github.com/yosupo06/library-checker-problems)，调查时提交为 `1814c4e5205517e368bb57a8d1127eb961cfeaae`；AOJ 来源为下列官方题面。执行结果与生成报告的方法见 [coverage.md](coverage.md)。

## String 接口与题目映射

| 公开接口 | 外部 verify | 题意与覆盖方式 |
| --- | --- | --- |
| `kmp`、`prefix_function` | 原有 `aizu/string/aizu-kmp.test.cpp`，AOJ ALDS1_14_B | [官方 String Search 题](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_14_B)要求输出模式串的全部出现位置；`kmp` 以 `prefix_function` 为匹配前处理。 |
| `HashedString` 构造、`check_same`；`SingleHash` 相应接口 | 原有 `aizu/string/aizu-hashed-string.test.cpp`，AOJ 0528 | [官方最长公共子串题](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=0528)由二分公共长度与子串哈希比较求解。 |
| `HashedString` 默认构造、`init`、`check_period` | 新增 `aizu/string/aizu-hash-period-matching.test.cpp`，AOJ ALDS1_14_B | 对拼接串 `pattern + text`，令距离 `p=m+i`，`check_period(0, 2*m+i-1, p)` 正好比较模式串与文本从 `i` 开始的长度 `m` 窗口；输出仍是官方要求的匹配位置。 |
| `PalindromeCheck` 构造、`check`；`HashedString::get_hash` | 新增 `library_checker/string/yosupo-enumerate-palindromes-hash.test.cpp` | [Enumerate Palindromes 官方题面](https://github.com/yosupo06/library-checker-problems/blob/master/string/enumerate_palindromes/task.md)要求输出全部 `2N-1` 个中心的最长回文长度；每个中心用 `PalindromeCheck::check` 二分半径。题目[参数上限](https://github.com/yosupo06/library-checker-problems/blob/master/string/enumerate_palindromes/info.toml)为 `N=500000`，本入口为 `O(N log N)`。 |
| `PalindromeCheck` 默认构造、`init`、`check` | 新增 `aizu/string/aizu-palindrome-hash.test.cpp`，AOJ 0063 | [官方回文题](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=0063)输入多行字符串并统计回文数量；每行真实调用 `init`，覆盖复用同一对象的初始化。 |
| `SuffixArray` 构造、`get_sa` | 原有 `library_checker/string/yosupo-suffix-array.test.cpp` | [Suffix Array 官方题面](https://github.com/yosupo06/library-checker-problems/blob/master/string/suffixarray/task.md)直接检查后缀排序结果。 |
| `SuffixArray::lcp` | 原有 `aizu/string/aizu-suffix-array.test.cpp`（AOJ 0528）；新增 `library_checker/string/yosupo-longest-common-substring.test.cpp` | [Longest Common Substring 官方题面](https://github.com/yosupo06/library-checker-problems/blob/master/string/longest_common_substring/task.md)检查两串中最长公共片段的端点；扫描不同来源的相邻后缀并调用 `lcp`，由官方 checker 允许非唯一的最优解。 |
| `SuffixArray::get_h`、`get_rnk` | 新增 `library_checker/string/yosupo-number-of-substrings.test.cpp` | [Number of Substrings 官方题面](https://github.com/yosupo06/library-checker-problems/blob/master/string/number_of_substrings/task.md)要求不同非空子串总数；累加 `N-i-h[rank[i]]`，两个接口的结果直接进入答案。 |
| `z_function` | 原有 `library_checker/string/yosupo-z-function.test.cpp` | [Z Algorithm 官方题面](https://github.com/yosupo06/library-checker-problems/blob/master/string/zalgorithm/task.md)直接检查每个后缀与原串的最长公共前缀长度。 |

`aho_corasick.hpp`、`palindrome_automaton.hpp`、`suffix_automaton.hpp`、`lyndon.hpp` 当前均只有 TODO，没有公开可调用接口。

## Core 接口与题目映射

| 公开接口 | 外部 verify | 题意与覆盖方式 |
| --- | --- | --- |
| `FastIO::read` 整数、`write` 整数、`fast_read`、`writeln` | 新增 `library_checker/core/yosupo-many-aplusb-fast-io.test.cpp` | [Many A+B 官方题面](https://github.com/yosupo06/library-checker-problems/blob/master/sample/many_aplusb/task.md)与[数据参数](https://github.com/yosupo06/library-checker-problems/blob/master/sample/many_aplusb/info.toml)提供多组大输入，真实读写无符号整数；数据流经过输入、输出缓冲区。 |
| 有符号 128 位整数读写、显式 `FastIO::flush` | 新增 `library_checker/core/yosupo-many-aplusb-128bit-fast-io.test.cpp` | [Many A+B (128 bit) 官方题面](https://github.com/yosupo06/library-checker-problems/blob/master/sample/many_aplusb_128bit/task.md)与[参数](https://github.com/yosupo06/library-checker-problems/blob/master/sample/many_aplusb_128bit/info.toml)含正负 `10^37` 量级输入，覆盖负数解析、符号输出和跨缓冲区输出。 |
| `FastIO::write` 的 `.val()` 类型适配 | `library_checker/enumerative_combinatorics/yosupo-montmort-number-mod.test.cpp` | [Montmort Number Mod 官方题面](https://github.com/yosupo06/library-checker-problems/blob/master/enumerative_combinatorics/montmort_number_mod/task.md)要求输出模 `M` 的错排数；入口真实输出静态或动态模整数对象，由 `.val()` 取得最终判题答案。 |
| `FastIO::read(std::string&)`、`write(std::string const&)` | 新增 `aizu/core/aizu-fast-io-shuffle.test.cpp`，AOJ ITP1_9_B | [官方 Shuffle 题](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_9_B)读取多组牌序与操作次数，输出最终牌序。 |
| `FastIO::nc`、`pc` | 新增 `aizu/core/aizu-fast-io-toggling-cases.test.cpp`，AOJ ITP1_8_A | [官方 Toggling Cases 题](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_8_A)含空格及标点，按字符读取与输出，转换字母大小写。 |
| `write(const char*)`、`in_range` | 新增 `aizu/core/aizu-in-range.test.cpp`，AOJ ITP1_2_B | [官方 Range 题](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_2_B)要求判断 `a<b<c`，用闭区间 `[a+1,c-1]` 检查 `b`。 |
| `chkmin`、`chkmax` 的标量及 initializer-list 形式 | 新增 `aizu/core/aizu-min-max-sum.test.cpp`，AOJ ITP1_4_D | [官方 Min, Max and Sum 题](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_4_D)直接校验极值与求和；每两项更新一次极值，奇数尾项走标量更新。 |
| `floor_div`、`ceil_div` | 新增 `aizu/core/aizu-integer-division.test.cpp`，AOJ ITP1_4_A | [官方 A/B Problem](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_4_A)检查商、余数及实数比值；商取向下整除，余数由最后一个向上整除块计算。外部题约束 `1<=a,b<=10^9`，不覆盖负数分支。 |
| `range_traverse` | 新增 `aizu/core/aizu-range-traverse.test.cpp`，AOJ 0008 | [官方 Sum of 4 Integers 题](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=0008)要求统计 `0..9` 四元组的指定和；`range_traverse(4,0,9)` 枚举的是题目本身的完整状态空间，最终答案由 AOJ 检查。 |
| `isqrt<u64>`、`isqrt<u128>`、`isqrt<i128>` | 新增 `library_checker/core/yosupo-kth-root-integer.test.cpp` | [Kth Root (Integer) 官方题面](https://github.com/yosupo06/library-checker-problems/blob/master/number_theory/kth_root_integer/task.md)允许 `0<=A<2^64`；`K=2` 走普通整数开方，`K=4` 连续两次开方并使用 128 位重载。其他 `K` 用有界乘法二分求解。 |
| `optimizeIO` | 原有 string 入口及新增 AOJ 回文/除法/四元组入口 | 用于标准流输入输出的真实题入口。 |
| `write_vec` | `library_checker/geo/yosupo-static-convex-hull.test.cpp` | 使用[Static Convex Hull 官方题](https://judge.yosupo.jp/problem/static_convex_hull)输出点数及凸包点集。 |

## 剩余限制

- `random.hpp` 的编译期种子与散列 helper 随字符串、数据结构接口间接执行；`rand_seq` 尚无直接题目映射。
- `types.hpp` 的别名与 traits 随 FastIO 的有符号、无符号、128 位实例化编译。`float128.hpp` 的标准函数适配、流运算符及 `abs(i128)` 尚无上述外部题验证。
- `write_vec` 的 `in_line=true` 排版形式尚未使用。
- 匹配、Z、后缀数组题使用非空输入，不覆盖空串。哈希碰撞仍是哈希实现本身的概率性质。
- 整数开方题的 `A<2^64`：`isqrt<u128>` 的输入高 64 位非零分支和 `isqrt<i128>` 的负数分支均未覆盖；`floor_div/ceil_div` 的负除数、负被除数分支亦未由上述题目覆盖。

Montmort 题允许 `1<=M<=10^9`，`M=1` 由入口直接输出零；其余输入验证模整数的加减乘及输出，
并促使实现统一保持 `[0,M)` 的 canonical residue。接近 `2^31` 的高模边界不属于此题约束，
不能由这个入口的通过推断为已验证。数学接口的完整映射见 [coverage.md](coverage.md#数学)。

执行报告仅在已有 `.gcno` 时生成；没有任何 `.gcno` 的失败轮只留下终端或 Actions 日志。
