# Standalone

仅保留未被 AOJ / Library Checker 正式题替代的已有回归：

- `standalone-modint`：负指数。
- `standalone-recovered-ds`：BinaryAlarm、HashMap clear/size、Chtholly modify。
- `standalone-recovered-math`：连续插值与幂和。

不再新增 standalone。已有 fast-io、poly、radix-sort 及其余重复块已由正式题替代。
普通 verify 继续执行这些回归，但 `tools/coverage.py` 的正式题报告不包含它们。
