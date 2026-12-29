# 职工工资管理系统

课程设计题目3：职工工资管理系统

- 姓名：盛怿涵
- 学号：202621332083
- 班级：软件2613

## 功能

本系统采用控制台菜单界面，使用 C 语言实现，主要包括：

- 部门管理：新增、修改、删除、按编号查询、显示、排序；
- 职工管理：新增、修改、删除、按编号/姓名查询、显示、排序、批量导入；
- 工资管理：录入、修改、删除、按记录序号查询、按职工查询、显示、排序；
- 查询与统计：职工工资信息表、按姓名查询工资及平均工资、分档统计、部门工资统计；
- 文件管理：保存、重新载入、新建数据集；
- 数据持久化：`data/departments.txt`、`data/employees.txt`、`data/salaries.txt`。

统计时每名职工只取最新一条工资记录；最新记录按发放日期和记录序号确定。部门不超过 50 个，职工和工资记录使用动态数组，没有数量限制。

## 运行环境

- Windows
- Dev-C++ 5.11
- TDM-GCC 4.9.2 64-bit
- 源文件和运行数据使用 GBK/ANSI 编码

## 编译与运行

在 Dev-C++ 中打开 `salary_manager.dev`，按 `F11` 编译，按 `F10` 运行。

也可以从项目根目录使用 MinGW 编译：

```bash
gcc -std=c89 -Wall -Wextra -pedantic src/main_console.c src/ui_console.c src/util.c src/department.c src/employee.c src/salary.c src/stats.c src/fileio.c -o salary_manager.exe
```

程序启动时会自动读取 `data/` 下的三个数据文件；文件不存在时会自动创建。

## 数据文件格式

每行一条记录，字段使用竖线 `|` 分隔：

```text
部门：deptId|name|location|phone
职工：empId|idCard|name|address|phone|deptName
工资：recordId|empId|basePay|dutyPay|allowance|medicalInsurance|bonus|housingFund|otherDeduction|issueDate
```

示例：

```text
D001|行政部|A楼101|020-00000000
E001|110101199001011234|张三|A宿舍1号|020-00000001|行政部
G00001|E001|1286.00|794.00|198.00|109.00|500.00|135.00|0.00|2026-12-01
```

## 目录

```text
src/        C 源文件和头文件
docs/       设计文档等
tests/      测试用例和批量导入测试文件
data/       程序运行数据文件
```

测试用例见 `tests/test_cases.md`，设计文档见 `docs/design.md`。
