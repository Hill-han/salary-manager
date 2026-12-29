#include <stdio.h>
#include "ui_console.h"
#include "util.h"
#include "department.h"
#include "employee.h"
#include "fileio.h"

static void print_main_menu(void)
{
    printf("\n===== 职工工资管理系统 =====\n");
    printf("1. 部门管理\n");
    printf("2. 职工管理\n");
    printf("3. 工资管理\n");
    printf("4. 查询与统计\n");
    printf("5. 文件管理\n");
    printf("0. 退出系统\n");
}

/* 新增部门 */
static void ui_department_add(void)
{
    Department d;
    int ret;

    if (!util_read_str("请输入部门编号：", d.deptId, sizeof(d.deptId))) {
        return;
    }
    if (!util_read_str("请输入部门名称：", d.name, sizeof(d.name))) {
        return;
    }
    if (!util_read_str("请输入部门地点：", d.location, sizeof(d.location))) {
        return;
    }
    if (!util_read_str("请输入联系电话：", d.phone, sizeof(d.phone))) {
        return;
    }

    ret = dept_add(&d);
    if (ret == RES_OK) {
        if (file_save_all() == RES_OK) {
            printf("部门新增成功，已保存到文件。\n");
        } else {
            printf("部门新增成功，但保存文件失败。\n");
        }
    } else if (ret == RES_DUPLICATE) {
        printf("新增失败：部门编号或名称已存在。\n");
    } else if (ret == RES_NO_MEMORY) {
        printf("新增失败：部门数量已达上限 %d。\n", MAX_DEPT);
    } else if (ret == RES_INVALID) {
        printf("新增失败：输入不合法（不能为空、不能超长、不能含 |）。\n");
    } else {
        printf("新增失败，错误码：%d。\n", ret);
    }
}

/* 显示所有部门 */
static void ui_department_show(void)
{
    int i;
    int n;
    Department d;

    n = dept_count();
    if (n == 0) {
        printf("暂无部门记录。\n");
        return;
    }

    printf("\n部门列表：\n");
    for (i = 0; i < n; i++) {
        if (dept_get(i, &d) == RES_OK) {
            printf("%d. 编号：%s  名称：%s  地点：%s  电话：%s\n",
                   i + 1, d.deptId, d.name, d.location, d.phone);
        }
    }
}

/* 部门管理子菜单 */
static void ui_department_menu(void)
{
    int choice;

    for (;;) {
        printf("\n--- 部门管理 ---\n");
        printf("1. 新增部门\n");
        printf("2. 显示全部部门\n");
        printf("0. 返回上一级\n");

        if (!util_read_int("请选择：", &choice)) {
            return;
        }

        switch (choice) {
            case 1:
                ui_department_add();
                break;
            case 2:
                ui_department_show();
                break;
            case 0:
                return;
            default:
                printf("没有这个菜单编号，请重新输入。\n");
                break;
        }
    }
}

/* 新增职工 */
static void ui_employee_add(void)
{
    Employee e;
    int ret;

    if (!util_read_str("请输入职工编号：", e.empId, sizeof(e.empId))) {
        return;
    }
    if (!util_read_str("请输入身份证号：", e.idCard, sizeof(e.idCard))) {
        return;
    }
    if (!util_read_str("请输入姓名：", e.name, sizeof(e.name))) {
        return;
    }
    if (!util_read_str("请输入住址：", e.address, sizeof(e.address))) {
        return;
    }
    if (!util_read_str("请输入联系电话：", e.phone, sizeof(e.phone))) {
        return;
    }
    if (!util_read_str("请输入所属部门名称：", e.deptName, sizeof(e.deptName))) {
        return;
    }

    ret = emp_add(&e);
    if (ret == RES_OK) {
        if (file_save_all() == RES_OK) {
            printf("职工新增成功，已保存到文件。\n");
        } else {
            printf("职工新增成功，但保存文件失败。\n");
        }
    } else if (ret == RES_DUPLICATE) {
        printf("新增失败：职工编号或身份证号已存在。\n");
    } else if (ret == RES_NOT_FOUND) {
        printf("新增失败：所属部门名称不存在。\n");
    } else if (ret == RES_INVALID) {
        printf("新增失败：输入不合法（不能为空、不能超长、不能含 |）。\n");
    } else if (ret == RES_NO_MEMORY) {
        printf("新增失败：内存不足，无法扩容。\n");
    } else {
        printf("新增失败，错误码：%d。\n", ret);
    }
}

/* 显示所有职工 */
static void ui_employee_show(void)
{
    int i;
    int n;
    Employee e;

    n = emp_count();
    if (n == 0) {
        printf("暂无职工记录。\n");
        return;
    }

    printf("\n职工列表：\n");
    for (i = 0; i < n; i++) {
        if (emp_get(i, &e) == RES_OK) {
            printf("%d. 编号：%s  身份证号：%s  姓名：%s  住址：%s  电话：%s  部门：%s\n",
                   i + 1, e.empId, e.idCard, e.name,
                   e.address, e.phone, e.deptName);
        }
    }
}

/* 职工管理子菜单 */
static void ui_employee_menu(void)
{
    int choice;

    for (;;) {
        printf("\n--- 职工管理 ---\n");
        printf("1. 新增职工\n");
        printf("2. 显示全部职工\n");
        printf("0. 返回上一级\n");

        if (!util_read_int("请选择：", &choice)) {
            return;
        }

        switch (choice) {
            case 1:
                ui_employee_add();
                break;
            case 2:
                ui_employee_show();
                break;
            case 0:
                return;
            default:
                printf("没有这个菜单编号，请重新输入。\n");
                break;
        }
    }
}

int ui_run(void)
{
    int choice;

    for (;;) {
        print_main_menu();
        if (!util_read_int("请输入菜单编号: ", &choice)) {
            printf("\n输入结束，程序退出。\n");
            return 0;
        }

        switch (choice) {
            case 1:
                ui_department_menu();
                break;
            case 2:
                ui_employee_menu();
                break;
            case 3:
                printf("【工资管理】功能将在后续实现。\n");
                break;
            case 4:
                printf("【查询与统计】功能将在后续实现。\n");
                break;
            case 5:
                printf("【文件管理】功能将在后续实现。\n");
                break;
            case 0:
                printf("已退出系统。\n");
                return 0;
            default:
                printf("没有这个菜单编号，请重新输入。\n");
                break;
        }
    }
}
