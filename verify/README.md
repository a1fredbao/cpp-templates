# Verification

测试按判题来源组织：`library_checker/` 对应 Library Checker，`aizu/` 对应 AOJ，
`standalone/` 仅保留未被正式题替代的已有公开接口回归；不再新增 standalone。
公开接口与题目映射、剩余缺口及函数级执行报告见 [coverage.md](coverage.md)。

每个外部题入口第一行必须是 `// competitive-verifier: PROBLEM <url>`。
浮点输出还应声明 `// competitive-verifier: ERROR 1e-8` 等题目允许的误差；
不声明时原生 verifier 按精确文本比较。原生 `ERROR` 同时用于相对和绝对误差，
并要求输出行数及每行 token 数匹配。Library Checker 题目使用官方 checker。

## 本地调用

需要 Python 3、Git、配置指定的 C++ 编译器，以及 `competitive-verifier`：

```sh
uv tool install competitive-verifier

# 与 CI 相同的配置，运行全部入口。
python3 tools/verify.py

# 只运行几何，或单个题目；路径相对于仓库根目录。
python3 tools/verify.py verify/aizu/geometry verify/library_checker/geo
python3 tools/verify.py verify/library_checker/geo/yosupo-closest-pair.test.cpp

# 复用已下载的原生题目数据，不访问网络。
python3 tools/verify.py --no-download verify/aizu/geometry

# 忽略历史验证结果，重新编译和执行。
python3 tools/verify.py --force verify/library_checker/geo

# 只解析依赖和验证入口，不下载或运行题目数据。
python3 tools/verify.py --resolve-only verify/aizu/geometry
```

脚本只调用 `competitive-verifier`，不实现下载器、编译器或判题逻辑。
它可以从任意工作目录启动；筛选参数也支持 Git pathspec，带通配符时请加引号。
新文件无需先 `git add`：解析时使用临时的 info-only Git 索引，不更改真实暂存区或对象库。

默认读取 `.competitive-verifier/config.toml`，可用 `--config <path>` 替换。
`build/verify/files.json` 是原生依赖与验证描述，`build/verify/result.json` 是本次原生结果；
终端最后显示原生 `check` 的 `success/failure/skipped` 汇总。选择不到验证入口会报错。
默认不设置整轮超时；如果存在 `IGNORE` 等跳过项，仍应查看 `skipped`。

后续运行通过 `--prev-result --change-detection hash` 复用未改变的成功结果。
脚本始终把整个 `src/alfred/` 纳入解析，保证头文件变更能沿依赖传播；
配置、verifier 版本或相关编译环境变量改变时不复用历史结果。
原地升级编译器或更换系统依赖后请使用 `--force`。

题目数据及编译产物由 verifier 自己管理，默认位于 `.competitive-verifier/cache/`；
可用其原生环境变量 `COMPETITIVE_VERIFY_CONFIG_PATH` 改变该配置目录。
`--no-download` 要求先有该原生缓存，其他脚本下载的数据不会被自动导入。

## 与 CI 的对应关系

`.github/workflows/verify.yml` 的核心流程为：

1. `oj-resolve` 读取配置、源码依赖和 `PROBLEM/ERROR` 等属性，生成 `verify_files.json`。
2. `verify` 下载官方数据、按配置编译、运行并检查答案；CI 分为 20 份并行，合并结果后复用缓存。
3. `check` 检查合并结果；其余 Doxygen、文档生成、GitHub Pages 步骤仅服务于发布。

本地脚本依次执行同样的 `oj-resolve → verify → check`，不分片，不生成或发布文档。
本地解析使用 `--no-bundle`，直接编译工作区源码；编译选项仍完全来自同一份配置。
当前已用 `competitive-verifier 4.2.2` 实跑验证过本地入口和成功结果复用。

独立 coverage job 使用相同的官方判题流程，以 GCC/gcov 插桩并通过 gcovr 输出
函数、行和分支报告。Actions Summary 和 `Coverage-Linux` artifact 可查看；
main 成功后报告随现有 Pages 发布到 `coverage/`。本地使用 `python3 tools/coverage.py`，
其独立缓存与强制重跑保证数据不混入普通验证或旧 profile。

## 为什么 coverage 还要重新验证？

coverage 也直接使用 `competitive-verifier` 判题：`tools/coverage.py` 调用
`tools/verify.py --force`，只是改用 `-O1 --coverage -fno-inline` 插桩编译。
普通 `-O2` 验证留下的成功结果不包含执行计数，不能据此生成 coverage；
需要编译产生 `.gcno` 并执行插桩程序产生 `.gcda`。每轮清除旧 profile 后，
若继续复用成功结果而跳过执行，本轮报告就会缺失数据。

缓存要分开看：普通验证会复用 `build/verify/` 中未变更的成功结果；
coverage 每轮重新编译和执行，但保留 `build/coverage/native/cache/` 中的题目数据，
可用 `python3 tools/coverage.py --no-download` 禁止下载。两者的原生题目缓存目前
彼此独立，`--no-download` 不会自动借用另一套目录。原生缓存同时存放编译产物，
不能简单把整个目录链接到一起，否则普通构建与插桩构建可能互相覆盖。
CI 目前持久化普通验证的 `merged-result.json`，没有跨工作流保存 coverage 的原生缓存。

日常清理用 `python3 tools/clean.py`，会保留这些可复用缓存；
`python3 tools/clean.py --cache` 则连同缓存一并清除，之后需要重新下载和验证。
两种模式都支持 `--dry-run` 预览，执行前请先结束正在运行的验证任务。
