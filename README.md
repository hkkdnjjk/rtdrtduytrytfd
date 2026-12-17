# 自习室计费单

姓名:肖诗弈
学号：202614870128

## 功能

- 沿用 Time 与 StudySession 类，实现标准座和安静座计费。
- 标准座每 30 分钟 2 元，安静座每 30 分钟 3 元，不足 30 分钟按一段计费。
- StudySession 增加 string name 成员，支持保留姓名中的空格。
- 使用对象数组保存 101、202、303 三条记录。
- 使用 findById 按编号查找并返回记录地址，找到后通过指针结算。
- 使用 countFinished、totalFee 批量统计已结束数量和总费用。
- 显示全部记录，演示数据汇总为：已结束 2 条，使用中 1 条，总费用 16 元。
- 完成拓展 A：使用 vector<StudySession> 保存记录，push_back 增加第 404 条记录，并显示、统计、查找。

## 编译与运行环境：C++17

```bash
g++ -std=c++17 main.cpp -o study_session
./study_session
```

## 测试结果摘要

- Time 默认值为 00:00/0 分钟，Time(8,10) 为 490 分钟；

- 新记录未结束时 isFinished 为 false，时长和费用为 0；

- 标准座 55 分钟 4 元，安静座 91 分钟 12 元；

- 标准座 30 分钟 2 元，31 分钟 4 元；

- 结束时间等于或早于开始返回 false，合法结束返回 true；

- 重复结算返回 false，原费用和结束时间不变；

- findById 查找首、末、缺失编号正确；

- 通过 101 号记录指针结算后，仅 records[0] 改变；

- 演示数据汇总：已结束 2 条，总费用 16 元；n=0 时两项均为 0；

- backup 为独立对象，不加入原数组汇总；

- 姓名 Chen Ming 中的空格保留。

拓展 A 结果：新增 404/Wang Xiao 后，vector 汇总已结束 3 条，总费用 22 元。

## 拓展方向选择 A：vector。

使用 `vector<StudySession>` 保存记录，通过 `push_back` 增加第 4 条记录 `404/Wang Xiao`，然后显示全部记录并统计；新增完成后使用 `findById(&v[0], (int)v.size(), 404)` 查找并取得元素地址。

## GitHub

仓库地址：https://github.com/Crazyman9178/study-session-billing
本次提交：完成第六章自习室计费单及 vector 拓展
