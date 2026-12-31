# 职工工资管理系统

课程设计题目3：职工工资管理系统

- 姓名：盛怿涵
- 学号：202621332083
- 班级：软件2613

## 功能

系统包含控制台版和 EasyX 图形版，核心逻辑使用 C 语言实现，主要包括：

- 部门管理：新增、修改、删除、按编号查询、显示、排序；
- 职工管理：新增、修改、删除、按编号/姓名查询、显示、排序、批量导入；
- 工资管理：录入、修改、删除、按记录序号查询、按职工查询、显示、排序；
- 查询与统计：职工工资信息表、按姓名查询工资及平均工资、分档统计、部门工资统计；
- 文件管理：保存、重新载入、新建数据集；
- 数据持久化：`data/departments.txt`、`data/employees.txt`、`data/salaries.txt`。

统计时每名职工只取最新一条工资记录；最新记录按发放日期和记录序号确定。部门不超过 50 个，职工和工资记录使用动态数组，没有数量限制。

## 图形界面（阶段二）

阶段二在原有控制台内核之上增加了 EasyX 图形界面：

- 主窗口 900×600，窗口标题包含学号和姓名；
- 部门表、职工表、工资表三个标签页；
- 数据表格带表头，每页 15 行，支持上一页、下一页；
- 按钮：录入、修改、查询、删除、排序、统计、保存退出；
- 录入和修改使用对话框输入，错误显示在底部状态栏；
- 查询结果使用弹出对话框显示；
- 统计按钮显示工资分档柱状图；
- 鼠标悬停按钮有颜色反馈，点击表格行可选中记录；
- 界面层只调用 `ui_bridge.h` 暴露的内核接口，不访问内部静态数组。

界面文件：

```text
src/ui_bridge.h          界面与内核的唯一接口
src/ui_gui.cpp           EasyX 界面实现
src/ui_gui.h             图形界面声明
src/main_gui.cpp         图形版入口
salary_manager_gui.dev   Dev-C++ 图形工程
```

EasyX 25.9.10 for MinGW 支持 TDM-GCC 4.9.2；本机已把其 `include` 下的头文件和 `lib64` 下的库文件配置到 Dev-C++ 的 MinGW64 目录。

## 运行环境

- Windows
- Dev-C++ 5.11
- TDM-GCC 4.9.2 64-bit
- EasyX 25.9.10 for MinGW
- 源文件和运行数据使用 GBK/ANSI 编码

## 编译与运行

在 Dev-C++ 中打开 `salary_manager.dev`，按 `F11` 编译，按 `F10` 运行。

也可以从项目根目录使用 MinGW 编译：

```bash
gcc -std=c89 -Wall -Wextra -pedantic src/main_console.c src/ui_console.c src/util.c src/department.c src/employee.c src/salary.c src/stats.c src/fileio.c -o salary_manager.exe
```

程序启动时会自动读取 `data/` 下的三个数据文件；文件不存在时会自动创建。

图形版：

1. 在 Dev-C++ 中关闭控制台工程，打开 `salary_manager_gui.dev`；
2. 按 `F11` 编译，按 `F10` 运行；
3. 图形版会自动隐藏控制台窗口，显示 EasyX 主窗口。

图形工程只编译内核的部门、职工、工资、统计、文件、工具模块，不包含控制台界面文件；控制台工程 `salary_manager.dev` 仍然保留。

图形工程的链接参数为：

```text
-leasyx -lgdi32 -luser32 -lcomdlg32 -lole32 -luuid -lstdc++
```

其中 `-lstdc++` 是 C++ 运行库，Dev-C++ 用 gcc 链接 C++ 目标文件时必须加上。

---

## AI 协作声明

本项目中，数据结构设计、增删改查、排序统计、文件读写均由本人独立完成的（阶段一禁用AI）；图形界面部分借助生成式AI生成初始代码，本人完成接口约束、缺陷审查与改写共 11 处，主要修改为：

① 将 EasyX 界面改为 C++ 编译，并用 `ui_bridge.h` 的 `extern "C"` 解决 C 内核与 C++ 界面的链接问题；  
② 统一 GBK 源文件与编译字符集，修复中文乱码；  
③ 在 Dev-C++ 链接参数中补充 `-lstdc++`，解决 `operator delete` 与 `vtable` 未定义错误；  
④ 在统计图中把最大人数初始化为 1，避免无数据时除零，并删除覆盖按钮的说明文字；  
⑤ 增加窗口关闭判断、删除后的页码限制，以及新增后的末页定位；  
⑥ 处理 InputBox 取消、按钮状态和未使用变量等问题。

AI 协作日志见 `docs/ai_log.md`，界面代码评审单见 `docs/review_sheet.md`。

本人能对全部提交代码逐行解释并承担最终责任。

签名：盛怿涵  
日期：2026-12-31

## 提交材料

按课程作业详情，除本项目的源码和文档外，还应提交：

| 材料 | 文件/工程 | 说明 |
|---|---|---|
| 课程设计实践报告 | `课设实践报告.docx` | 答辩时需要打印纸质版 |
| AI 协作报告 | `AI协作报告.docx` | 包含 AI 声明、人机分工表、协作日志、评审单和改写留痕 |
| 控制台版工程 | `salary_manager.dev` | C 语言控制台程序 |
| 图形版工程 | `salary_manager_gui.dev` | EasyX 图形界面程序 |
| 控制台演示视频 | `demo_console.mp4` | 单独录制控制台版运行过程 |
| 图形版演示视频 | `demo_gui.mp4` | 按“录入→查询→排序→统计→保存退出”录制 |

图形工程不使用 `ui_gui.c`，而是使用 `ui_gui.cpp`：EasyX 头文件要求 C++ 编译；内核仍是 `.c` 文件。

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

测试用例见 `tests/test_cases.md`，设计文档见 `docs/design.md`，答辩准备见 `docs/答辩准备.md`。
