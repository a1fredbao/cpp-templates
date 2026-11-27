# 二维计算几何（XCPC）

C++20。优先用整数做判定，需要除法、开方、三角函数时才转浮点。
`Point<T>` 同时表示点和向量，`Line<T>{a,b}` 同时供直线、射线、线段算法使用，
具体含义由函数名确定。头文件可以单独 include；赛场手抄按下面的依赖顺序取用。

| 文件 | 内容 | 依赖 |
| --- | --- | --- |
| `config.hpp` | 整数提升、浮点结果类型、`eps/sgn/cmp` | 标准库 |
| `point.hpp` | 点运算、点积叉积、距离、旋转、极角排序 | config |
| `line.hpp` | 方向、投影反射、直线交点、线段相交和距离 | point |
| `polygon.hpp` | 面积重心、点包含、凸多边形裁剪、线段包含 | line |
| `convex.hpp` | 凸包、凸内点、直径、最大三角形、最小包围矩形、Minkowski 和、凸距 | polygon |
| `closest_pair.hpp` | 平面最近点对，返回原数组下标 | polygon |
| `halfplane.hpp` | 有界半平面交，不添加虚拟无穷大框 | polygon |
| `circle.hpp` | 圆关系、交点、切线、内外接圆、圆交面积、最小覆盖圆 | polygon |

`all.hpp` / `all` 聚合全部模块。没有隐式的 `__float128`、外部数学库或全局随机数依赖。

## 赛场约定

```cpp
using I = Point<long long>;     // 整数坐标，拓扑判定优先选它
using F = Point<long double>;   // 浮点构造
// auto h = convex_hull(points);
// auto x = line_intersection(Line<long long>(a, b), Line<long long>(c, d));
// if (x) cout << fixed << setprecision(12) << x->x << ' ' << x->y;
```

- 点的加减乘除仍在 `T` 中进行。`dot/cross/square/dist2` 的整数结果提升到 `__int128`；
  三点 `cross(a,b,c)` 和 `dist2(a,b)` 在相减**之前**提升，避免 `int` 差值先溢出。
  `cmp` 的整数比较也不做可能溢出的减法。所有中间结果仍须落在对应类型范围内；
  这不等于支持完整的 64 位坐标范围。常见 `|坐标| <= 1e9` 场景有充足余量。
- `calc_t<T>` 对整数为 `long double`，对浮点保持 `T`。构造接口不会把交点截成整数。
- `Point::operator<`、`operator==` 和极角排序采用原始比较，保证排序关系不掺容差。
  几何近似点相等请用 `same_point`。`operator<<` 输出 `x y`。
- `polar_cmp` 对应 `atan2` 的 `(-pi, pi]`，零向量与正 x 轴同组。
- `orient(a,b,c)`：左侧 `+1`，共线 `0`，右侧 `-1`。
- 多边形存顶点环，**末尾不重复首点**。`area(p)` 是**有向面积的两倍**，逆时针为正；
  `max_triangle_area`、矩形面积、圆交面积返回实际面积。
  矩形结果字段为 `area/per/area_rect/per_rect`，面积和周长的最优解分别计算。
- `point_in_polygon` / `point_in_convex` 统一返回：外部 `0`、严格内部 `1`、边界 `2`。
- `convex_hull(p)` 输出去重、去边上共线点的逆时针凸包，起点为字典序最小点。
  `convex_hull(p,true)` 保留边上的点；全共线时按字典序输出一次。
- `point_in_convex`、旋转卡壳、Minkowski 和、凸距要求**严格逆时针凸多边形**，
  可以直接接默认凸包；不要传保留共线点的凸包。空集、单点和线段的例外见函数注释。
- `cut_polygon` 保留有向直线的闭左半平面，只保证凸多边形输入。
- `closest_pair` 返回 `{dis2,first,second}`，距离为平方，两个下标指向原数组；
  少于两点返回 `{0,-1,-1}`，重复点合法。

## 退化与数值

- `line_intersection` 返回 `optional<Point<...>>`；平行、重合、零长度直线返回 `nullopt`。
  原点是正常交点，不再被用作错误标记。非零但很小的行列式仍计算交点。
- `parallel` / `orthogonal` 的浮点版本判断角度是否在容差内；不能据此判定
  `line_intersection` 一定为空，它采用原始行列式判零。
- 线段允许零长度。点到退化直线的距离按点处理，投影返回该点。
  `segment_intersection_check`：不交 `0`、严格穿过 `1`、正长度共线重叠 `2`、端点接触 `3`；
  `segment_intersection` 返回 `{type,p,q}`，重叠端点按字典序排列。
- `circumcenter/circumcircle/incircle` 对退化三角形返回 `nullopt`，`incenter` 要求非退化。
- 圆允许半径零。`circle_relation`：重合 `-1`、内含 `0`、内切 `1`、相交 `2`、外切 `3`、相离 `4`；
  正半径时 `0..4` 也是公切线条数。重合正半径圆的无限交点/切线用空容器表示，
  需要先用关系函数区分。公切线 `Line.a` 是第一圆切点，`Line.b` 只定义方向。
- `halfplane_intersection` 仅返回有界、正面积的逆时针多边形；
  空、无界、点、线段以及非法边界统一返回空容器。系数构造表示 `Ax+By+C>=0`。
  若题意有界框，应由调用者按题意加入。
- 默认 `eps<double>=1e-9`、`eps<long double>=1e-12`，可按题目修改。
  `sgn(x,scale)` 的阈值为 `eps<T>*abs(scale)`，没有隐含的相对容差。
  `orient` 用边长作 scale，使阈值对应到点到直线的距离；圆关系按长度判断。
  EPS 不会修复浮点舍入；输入及中间量须在可表示范围内，近平行、近共线、极端尺度或极薄区域的构造仍可能病态。
  一些平台的 `long double` 精度与 `double` 相同。
  不能承诺浮点几何在任意实数输入上绝对正确，需要精确判定时保留整数。
- 最小覆盖圆采用随机增量法，期望 `O(n)`、最坏 `O(n^3)`，可传 seed，最终修正半径以覆盖舍入误差。

## 外部题目验证

几何不使用 standalone 测试。入口位于 `verify/aizu/geometry/` 和
`verify/library_checker/geo/`，第一行保留 `competitive-verifier: PROBLEM` 官方题目地址。

| 判题来源 | 覆盖 |
| --- | --- |
| AOJ CGL_1_A/B/C | 投影、反射、方向与在线段上的位置 |
| AOJ CGL_2_A/B/C/D | 平行垂直、线段相交、交点、距离 |
| AOJ CGL_3_A/B/C | 多边形面积、凸性、点包含 |
| AOJ CGL_4_A/B/C | 保留共线点凸包、直径、凸裁剪；另一入口验证半平面交 |
| AOJ CGL_5_A/B | 最近点对距离、最小覆盖圆 |
| AOJ 2804 / 0412 / 2827 | 最小包围矩形面积、凸内点、一般 Minkowski 和及凸距 |
| AOJ CGL_7_A–I | 圆关系、内外接圆、圆线/圆圆交、切点、公切线、两种圆交面积 |
| Library Checker sort_points_by_argument / static_convex_hull | 整数极角排序、严格凸包 |
| Library Checker closest_pair / furthest_pair | 最近/最远点对的原下标 |

外部用例的本地通过不等于向远端提交获得 AC；准确的执行范围见验证脚本及其输出。

本地验证直接使用与 CI 相同的 `competitive-verifier`：

```sh
python3 tools/verify.py verify/aizu/geometry verify/library_checker/geo
```

2026-11-27 本地记录：AOJ 27 道题、816 份官方系统输入，经 30 个入口共执行 872 次；
Library Checker 四题 121 组官方生成用例，使用原 checker。普通编译与 UBSan 两轮均全部通过。
AOJ 按题目绝对误差要求比较，整数/文本精确比较；这份记录来自此次官方数据的本地运行，
不是远端账号提交记录。此后日常复验统一交给仓库现有 `competitive-verifier` 流程。

保留的扩展 `centroid`、`segment_in_polygon`、`max_triangle_area`、最小周长矩形以及
圆线段交的过滤分支目前没有独立的外部题覆盖；不能把同模块其他题通过当作这些函数也已验证。
整数精确分支的正确性同样以不溢出和各函数的输入前提为条件。
