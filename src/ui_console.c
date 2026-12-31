#include <stdio.h>
#include <string.h>
#include "ui_console.h"
#include "util.h"
#include "department.h"
#include "employee.h"
#include "salary.h"
#include "fileio.h"
#include "stats.h"

static void ui_department_query_id(void);
static void ui_employee_query_id(void);
static void ui_employee_query_name(void);
static void ui_salary_query_id(void);
static void ui_salary_by_emp(void);
static void ui_stats_menu(void);
static void ui_employee_import(void);
static void ui_department_sort(void);
static void ui_employee_sort(void);
static void ui_salary_sort(void);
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

/* 删除确认：输入 y 或 Y 表示确认 */
static int ui_confirm(const char *prompt)
{
    char answer[8];

    if (util_read_str(prompt, answer, sizeof(answer)) == 0) {
        return 0;
    }
    if (answer[0] == 'y' || answer[0] == 'Y') {
        return 1;
    }
    return 0;
}

static void ui_print_department(const Department *d)
{
    printf("编号：%s  名称：%s  地点：%s  电话：%s\n",
           d->deptId, d->name, d->location, d->phone);
}

static void ui_print_employee(const Employee *e)
{
    printf("编号：%s  身份证号：%s  姓名：%s  住址：%s  电话：%s  部门：%s\n",
           e->empId, e->idCard, e->name, e->address, e->phone, e->deptName);
}

static void ui_print_salary(const SalaryRecord *s)
{
    double firstThree;
    double gross;
    double net;

    salary_calc(s, &firstThree, &gross, &net);
    printf("序号：%s  职工：%s  日期：%s\n",
           s->recordId, s->empId, s->issueDate);
    printf("  基本：%.2f  职务：%.2f  津贴：%.2f  医疗：%.2f\n",
           s->basePay, s->dutyPay, s->allowance, s->medicalInsurance);
    printf("  奖金：%.2f  公积金：%.2f  其他扣除：%.2f\n",
           s->bonus, s->housingFund, s->otherDeduction);
    printf("  前三项：%.2f  应发：%.2f  实发：%.2f\n",
           firstThree, gross, net);
}

/* 新增部门 */
static void ui_department_add(void)
{
    Department d;
    int ret;

    if (util_read_str("请输入部门编号：", d.deptId, sizeof(d.deptId)) == 0) {
        return;
    }
    if (util_read_str("请输入部门名称：", d.name, sizeof(d.name)) == 0) {
        return;
    }
    if (util_read_str("请输入部门地点：", d.location, sizeof(d.location)) == 0) {
        return;
    }
    if (util_read_str("请输入联系电话：", d.phone, sizeof(d.phone)) == 0) {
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

/* 修改部门 */
static void ui_department_modify(void)
{
    char deptId[ID_LEN];
    Department oldDept;
    Department updated;
    int ret;

    if (util_read_str("请输入要修改的部门编号：", deptId, sizeof(deptId)) == 0) {
        return;
    }
    if (dept_find(deptId, &oldDept) != RES_OK) {
        printf("未找到该部门。\n");
        return;
    }

    printf("修改前的部门信息：\n");
    ui_print_department(&oldDept);

    strcpy(updated.deptId, oldDept.deptId);
    if (util_read_str("请输入新的部门名称：", updated.name, sizeof(updated.name)) == 0) {
        return;
    }
    if (util_read_str("请输入新的部门地点：", updated.location, sizeof(updated.location)) == 0) {
        return;
    }
    if (util_read_str("请输入新的联系电话：", updated.phone, sizeof(updated.phone)) == 0) {
        return;
    }

    ret = dept_update(deptId, &updated);
    if (ret == RES_OK) {
        if (file_save_all() == RES_OK) {
            printf("部门修改成功，已保存。\n");
        } else {
            printf("部门修改成功，但保存文件失败。\n");
        }
        if (dept_find(deptId, &oldDept) == RES_OK) {
            printf("修改后的部门信息：\n");
            ui_print_department(&oldDept);
        }
    } else if (ret == RES_DUPLICATE) {
        printf("修改失败：新的部门名称已存在。\n");
    } else if (ret == RES_NOT_FOUND) {
        printf("修改失败：部门编号不存在。\n");
    } else if (ret == RES_INVALID) {
        printf("修改失败：输入不合法。\n");
    } else {
        printf("修改失败，错误码：%d。\n", ret);
    }
}

/* 删除部门 */
static void ui_department_delete(void)
{
    char deptId[ID_LEN];
    Department d;
    int ret;

    if (util_read_str("请输入要删除的部门编号：", deptId, sizeof(deptId)) == 0) {
        return;
    }
    if (dept_find(deptId, &d) != RES_OK) {
        printf("未找到该部门。\n");
        return;
    }

    printf("待删除的部门：\n");
    ui_print_department(&d);
    if (ui_confirm("确定删除吗？(y/n)：") == 0) {
        printf("已取消删除。\n");
        return;
    }

    ret = dept_delete(deptId);
    if (ret == RES_OK) {
        if (file_save_all() == RES_OK) {
            printf("部门删除成功，已保存。\n");
        } else {
            printf("部门删除成功，但保存文件失败。\n");
        }
    } else if (ret == RES_RELATED) {
        printf("删除失败：该部门还有职工，不能删除。\n");
    } else if (ret == RES_NOT_FOUND) {
        printf("删除失败：部门编号不存在。\n");
    } else {
        printf("删除失败，错误码：%d。\n", ret);
    }
}

/* 显示全部部门 */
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
            printf("%d. ", i + 1);
            ui_print_department(&d);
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
        printf("2. 修改部门\n");
        printf("3. 删除部门\n");
        printf("4. 按编号查询\n");
        printf("5. 显示全部部门\n");
        printf("6. 排序\n");
        printf("0. 返回上一级\n");

        if (util_read_int("请选择：", &choice) == 0) {
            return;
        }

        switch (choice) {
            case 1:
                ui_department_add();
                break;
            case 2:
                ui_department_modify();
                break;
            case 3:
                ui_department_delete();
                break;
            case 4:
                ui_department_query_id();
                break;
            case 5:
                ui_department_show();
                break;
            case 6:
                ui_department_sort();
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

    if (util_read_str("请输入职工编号：", e.empId, sizeof(e.empId)) == 0) {
        return;
    }
    if (util_read_str("请输入身份证号：", e.idCard, sizeof(e.idCard)) == 0) {
        return;
    }
    if (util_read_str("请输入姓名：", e.name, sizeof(e.name)) == 0) {
        return;
    }
    if (util_read_str("请输入住址：", e.address, sizeof(e.address)) == 0) {
        return;
    }
    if (util_read_str("请输入联系电话：", e.phone, sizeof(e.phone)) == 0) {
        return;
    }
    if (util_read_str("请输入所属部门名称：", e.deptName, sizeof(e.deptName)) == 0) {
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

/* 修改职工 */
static void ui_employee_modify(void)
{
    char empId[ID_LEN];
    Employee oldEmp;
    Employee updated;
    int ret;

    if (util_read_str("请输入要修改的职工编号：", empId, sizeof(empId)) == 0) {
        return;
    }
    if (emp_find(empId, &oldEmp) != RES_OK) {
        printf("未找到该职工。\n");
        return;
    }

    printf("修改前的职工信息：\n");
    ui_print_employee(&oldEmp);

    strcpy(updated.empId, oldEmp.empId);
    if (util_read_str("请输入新的身份证号：", updated.idCard, sizeof(updated.idCard)) == 0) {
        return;
    }
    if (util_read_str("请输入新的姓名：", updated.name, sizeof(updated.name)) == 0) {
        return;
    }
    if (util_read_str("请输入新的住址：", updated.address, sizeof(updated.address)) == 0) {
        return;
    }
    if (util_read_str("请输入新的联系电话：", updated.phone, sizeof(updated.phone)) == 0) {
        return;
    }
    if (util_read_str("请输入新的所属部门名称：", updated.deptName, sizeof(updated.deptName)) == 0) {
        return;
    }

    ret = emp_update(empId, &updated);
    if (ret == RES_OK) {
        if (file_save_all() == RES_OK) {
            printf("职工修改成功，已保存。\n");
        } else {
            printf("职工修改成功，但保存文件失败。\n");
        }
        if (emp_find(empId, &oldEmp) == RES_OK) {
            printf("修改后的职工信息：\n");
            ui_print_employee(&oldEmp);
        }
    } else if (ret == RES_DUPLICATE) {
        printf("修改失败：新的身份证号已存在。\n");
    } else if (ret == RES_NOT_FOUND) {
        printf("修改失败：所属部门名称不存在。\n");
    } else if (ret == RES_INVALID) {
        printf("修改失败：输入不合法。\n");
    } else {
        printf("修改失败，错误码：%d。\n", ret);
    }
}

/* 删除职工 */
static void ui_employee_delete(void)
{
    char empId[ID_LEN];
    Employee e;
    int ret;

    if (util_read_str("请输入要删除的职工编号：", empId, sizeof(empId)) == 0) {
        return;
    }
    if (emp_find(empId, &e) != RES_OK) {
        printf("未找到该职工。\n");
        return;
    }

    printf("待删除的职工：\n");
    ui_print_employee(&e);
    if (ui_confirm("确定删除吗？(y/n)：") == 0) {
        printf("已取消删除。\n");
        return;
    }

    ret = emp_delete(empId);
    if (ret == RES_OK) {
        if (file_save_all() == RES_OK) {
            printf("职工删除成功，已保存。\n");
        } else {
            printf("职工删除成功，但保存文件失败。\n");
        }
    } else if (ret == RES_RELATED) {
        printf("删除失败：该职工还有工资记录，不能删除。\n");
    } else if (ret == RES_NOT_FOUND) {
        printf("删除失败：职工编号不存在。\n");
    } else {
        printf("删除失败，错误码：%d。\n", ret);
    }
}

/* 显示全部职工 */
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
            printf("%d. ", i + 1);
            ui_print_employee(&e);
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
        printf("2. 修改职工\n");
        printf("3. 删除职工\n");
        printf("4. 按编号查询\n");
        printf("5. 按姓名查询\n");
        printf("6. 显示全部职工\n");
        printf("7. 批量导入职工\n");
        printf("8. 排序\n");
        printf("0. 返回上一级\n");

        if (util_read_int("请选择：", &choice) == 0) {
            return;
        }

        switch (choice) {
            case 1:
                ui_employee_add();
                break;
            case 2:
                ui_employee_modify();
                break;
            case 3:
                ui_employee_delete();
                break;
            case 4:
                ui_employee_query_id();
                break;
            case 5:
                ui_employee_query_name();
                break;
            case 6:
                ui_employee_show();
                break;
            case 7:
                ui_employee_import();
                break;
            case 8:
                ui_employee_sort();
                break;
            case 0:
                return;
            default:
                printf("没有这个菜单编号，请重新输入。\n");
                break;
        }
    }
}

/* 录入工资记录 */
static void ui_salary_add(void)
{
    SalaryRecord s;
    int ret;

    s.recordId[0] = '\0';

    if (util_read_str("请输入职工编号：", s.empId, sizeof(s.empId)) == 0) {
        return;
    }
    if (util_read_money("请输入基本工资：", &s.basePay) == 0) {
        return;
    }
    if (util_read_money("请输入职务工资：", &s.dutyPay) == 0) {
        return;
    }
    if (util_read_money("请输入津贴：", &s.allowance) == 0) {
        return;
    }
    if (util_read_money("请输入医疗保险：", &s.medicalInsurance) == 0) {
        return;
    }
    if (util_read_money("请输入奖金：", &s.bonus) == 0) {
        return;
    }
    if (util_read_money("请输入公积金：", &s.housingFund) == 0) {
        return;
    }
    if (util_read_money("请输入其他扣除项：", &s.otherDeduction) == 0) {
        return;
    }
    if (util_read_date("请输入发放日期（YYYY-MM-DD）：",
                        s.issueDate, sizeof(s.issueDate)) == 0) {
        return;
    }

    ret = salary_add(&s);
    if (ret == RES_OK) {
        if (file_save_all() == RES_OK) {
            printf("工资记录新增成功，记录序号：%s，已保存。\n", s.recordId);
        } else {
            printf("工资记录新增成功，记录序号：%s，但保存文件失败。\n", s.recordId);
        }
    } else if (ret == RES_DUPLICATE) {
        printf("新增失败：工资记录序号重复。\n");
    } else if (ret == RES_NOT_FOUND) {
        printf("新增失败：职工编号不存在。\n");
    } else if (ret == RES_INVALID) {
        printf("新增失败：金额、日期或字段不合法。\n");
    } else if (ret == RES_NO_MEMORY) {
        printf("新增失败：内存不足。\n");
    } else {
        printf("新增失败，错误码：%d。\n", ret);
    }
}

/* 修改工资记录 */
static void ui_salary_modify(void)
{
    char recordId[ID_LEN];
    SalaryRecord oldRecord;
    SalaryRecord updated;
    int ret;

    if (util_read_str("请输入要修改的工资记录序号：", recordId, sizeof(recordId)) == 0) {
        return;
    }
    if (salary_find(recordId, &oldRecord) != RES_OK) {
        printf("未找到该工资记录。\n");
        return;
    }

    printf("修改前的工资记录：\n");
    ui_print_salary(&oldRecord);

    strcpy(updated.recordId, oldRecord.recordId);
    if (util_read_str("请输入新的职工编号：", updated.empId, sizeof(updated.empId)) == 0) {
        return;
    }
    if (util_read_money("请输入新的基本工资：", &updated.basePay) == 0) {
        return;
    }
    if (util_read_money("请输入新的职务工资：", &updated.dutyPay) == 0) {
        return;
    }
    if (util_read_money("请输入新的津贴：", &updated.allowance) == 0) {
        return;
    }
    if (util_read_money("请输入新的医疗保险：", &updated.medicalInsurance) == 0) {
        return;
    }
    if (util_read_money("请输入新的奖金：", &updated.bonus) == 0) {
        return;
    }
    if (util_read_money("请输入新的公积金：", &updated.housingFund) == 0) {
        return;
    }
    if (util_read_money("请输入新的其他扣除项：", &updated.otherDeduction) == 0) {
        return;
    }
    if (util_read_date("请输入新的发放日期（YYYY-MM-DD）：",
                        updated.issueDate, sizeof(updated.issueDate)) == 0) {
        return;
    }

    ret = salary_update(recordId, &updated);
    if (ret == RES_OK) {
        if (file_save_all() == RES_OK) {
            printf("工资记录修改成功，已保存。\n");
        } else {
            printf("工资记录修改成功，但保存文件失败。\n");
        }
        if (salary_find(recordId, &oldRecord) == RES_OK) {
            printf("修改后的工资记录：\n");
            ui_print_salary(&oldRecord);
        }
    } else if (ret == RES_NOT_FOUND) {
        printf("修改失败：职工编号不存在。\n");
    } else if (ret == RES_INVALID) {
        printf("修改失败：金额、日期或字段不合法。\n");
    } else {
        printf("修改失败，错误码：%d。\n", ret);
    }
}

/* 删除工资记录 */
static void ui_salary_delete(void)
{
    char recordId[ID_LEN];
    SalaryRecord s;
    int ret;

    if (util_read_str("请输入要删除的工资记录序号：", recordId, sizeof(recordId)) == 0) {
        return;
    }
    if (salary_find(recordId, &s) != RES_OK) {
        printf("未找到该工资记录。\n");
        return;
    }

    printf("待删除的工资记录：\n");
    ui_print_salary(&s);
    if (ui_confirm("确定删除吗？(y/n)：") == 0) {
        printf("已取消删除。\n");
        return;
    }

    ret = salary_delete(recordId);
    if (ret == RES_OK) {
        if (file_save_all() == RES_OK) {
            printf("工资记录删除成功，已保存。\n");
        } else {
            printf("工资记录删除成功，但保存文件失败。\n");
        }
    } else if (ret == RES_NOT_FOUND) {
        printf("删除失败：工资记录序号不存在。\n");
    } else {
        printf("删除失败，错误码：%d。\n", ret);
    }
}

/* 显示全部工资记录 */
static void ui_salary_show(void)
{
    int i;
    int n;
    SalaryRecord s;

    n = salary_count();
    if (n == 0) {
        printf("暂无工资记录。\n");
        return;
    }

    printf("\n工资记录列表：\n");
    for (i = 0; i < n; i++) {
        if (salary_get(i, &s) == RES_OK) {
            printf("%d. ", i + 1);
            ui_print_salary(&s);
        }
    }
}

/* 工资管理子菜单 */
static void ui_salary_menu(void)
{
    int choice;

    for (;;) {
        printf("\n--- 工资管理 ---\n");
        printf("1. 录入工资记录\n");
        printf("2. 修改工资记录\n");
        printf("3. 删除工资记录\n");
        printf("4. 按记录序号查询\n");
        printf("5. 按职工编号显示工资记录\n");
        printf("6. 显示全部工资记录\n");
        printf("7. 排序\n");
        printf("0. 返回上一级\n");

        if (util_read_int("请选择：", &choice) == 0) {
            return;
        }

        switch (choice) {
            case 1:
                ui_salary_add();
                break;
            case 2:
                ui_salary_modify();
                break;
            case 3:
                ui_salary_delete();
                break;
            case 4:
                ui_salary_query_id();
                break;
            case 5:
                ui_salary_by_emp();
                break;
            case 6:
                ui_salary_show();
                break;
            case 7:
                ui_salary_sort();
                break;
            case 0:
                return;
            default:
                printf("没有这个菜单编号，请重新输入。\n");
                break;
        }
    }
}

/* 部门按编号查询 */
static void ui_department_query_id(void)
{
    char deptId[ID_LEN];
    Department d;

    if (util_read_str("请输入部门编号：", deptId, sizeof(deptId)) == 0) {
        return;
    }
    if (dept_find(deptId, &d) != RES_OK) {
        printf("未找到该部门。\n");
        return;
    }

    printf("部门信息：\n");
    ui_print_department(&d);
}

/* 职工按编号查询 */
static void ui_employee_query_id(void)
{
    char empId[ID_LEN];
    Employee e;

    if (util_read_str("请输入职工编号：", empId, sizeof(empId)) == 0) {
        return;
    }
    if (emp_find(empId, &e) != RES_OK) {
        printf("未找到该职工。\n");
        return;
    }

    printf("职工信息：\n");
    ui_print_employee(&e);
}

/* 职工按姓名子串查询 */
static void ui_employee_query_name(void)
{
    char keyword[NAME_LEN];
    Employee e;
    int i;
    int n;
    int found = 0;

    if (util_read_str("请输入姓名或姓名片段：", keyword, sizeof(keyword)) == 0) {
        return;
    }

    n = emp_count();
    for (i = 0; i < n; i++) {
        if (emp_get(i, &e) != RES_OK) {
            continue;
        }
        if (strstr(e.name, keyword) != NULL) {
            if (found == 0) {
                printf("查询结果：\n");
            }
            found++;
            printf("%d. ", found);
            ui_print_employee(&e);
        }
    }

    if (found == 0) {
        printf("未找到姓名匹配的职工。\n");
    }
}

/* 工资按记录序号查询 */
static void ui_salary_query_id(void)
{
    char recordId[ID_LEN];
    SalaryRecord s;

    if (util_read_str("请输入工资记录序号：", recordId, sizeof(recordId)) == 0) {
        return;
    }
    if (salary_find(recordId, &s) != RES_OK) {
        printf("未找到该工资记录。\n");
        return;
    }

    printf("工资记录：\n");
    ui_print_salary(&s);
}

/* 按职工编号显示其全部工资记录 */
static void ui_salary_by_emp(void)
{
    char empId[ID_LEN];
    Employee e;
    SalaryRecord s;
    int i;
    int n;
    int found = 0;

    if (util_read_str("请输入职工编号：", empId, sizeof(empId)) == 0) {
        return;
    }
    if (emp_find(empId, &e) != RES_OK) {
        printf("未找到该职工。\n");
        return;
    }

    n = salary_count();
    for (i = 0; i < n; i++) {
        if (salary_get(i, &s) != RES_OK) {
            continue;
        }
        if (strcmp(s.empId, empId) == 0) {
            if (found == 0) {
                printf("\n职工 %s（%s）的工资记录：\n", e.empId, e.name);
            }
            found++;
            printf("%d. ", found);
            ui_print_salary(&s);
        }
    }

    if (found == 0) {
        printf("该职工暂无工资记录。\n");
    }
}

/* 职工工资信息表：每名职工显示最新一条工资记录 */
static void ui_employee_salary_table(void)
{
    OverallStats overall;
    Employee e;
    SalaryRecord latest;
    int i;
    int n;

    n = emp_count();
    if (n == 0) {
        printf("暂无职工数据。\n");
        return;
    }
    if (stats_overall(&overall) != RES_OK) {
        printf("统计失败。\n");
        return;
    }

    printf("\n===== 职工工资信息表 =====\n");
    for (i = 0; i < n; i++) {
        if (emp_get(i, &e) != RES_OK) {
            continue;
        }

        printf("\n%d. 编号：%s  姓名：%s  部门：%s\n",
               i + 1, e.empId, e.name, e.deptName);
        if (salary_latest_by_emp(e.empId, &latest) == RES_OK) {
            printf("最新工资记录：\n");
            ui_print_salary(&latest);
        } else {
            printf("无工资记录。\n");
        }
    }

    printf("\n===== 总体统计 =====\n");
    printf("职工总人数：%d，有工资记录人数：%d\n",
           overall.totalEmployees, overall.withSalary);
    if (overall.withSalary == 0) {
        printf("暂无工资数据。\n");
        return;
    }

    printf("应发工资总额：%.2f，平均：%.2f，最高：%.2f，最低：%.2f\n",
           overall.grossTotal, overall.grossAvg,
           overall.grossMax, overall.grossMin);
    printf("实发工资总额：%.2f，平均：%.2f，最高：%.2f，最低：%.2f\n",
           overall.netTotal, overall.netAvg,
           overall.netMax, overall.netMin);
    printf("各项平均：基本 %.2f，职务 %.2f，津贴 %.2f，医疗 %.2f，奖金 %.2f，公积金 %.2f，其他扣除 %.2f\n",
           overall.compAvg[0], overall.compAvg[1], overall.compAvg[2],
           overall.compAvg[3], overall.compAvg[4], overall.compAvg[5],
           overall.compAvg[6]);
}

/* 按姓名查询工资及平均工资 */
static void ui_name_salary_query(void)
{
    char keyword[NAME_LEN];
    Employee e;
    SalaryRecord latest;
    SalaryRecord s;
    double gross;
    double net;
    double sumGross;
    double sumNet;
    int i;
    int j;
    int n;
    int salaryN;
    int found = 0;

    if (util_read_str("请输入姓名或姓名片段：", keyword, sizeof(keyword)) == 0) {
        return;
    }

    n = emp_count();
    for (i = 0; i < n; i++) {
        if (emp_get(i, &e) != RES_OK) {
            continue;
        }
        if (strstr(e.name, keyword) == NULL) {
            continue;
        }

        found++;
        printf("\n职工编号：%s  姓名：%s  部门：%s\n",
               e.empId, e.name, e.deptName);

        if (salary_latest_by_emp(e.empId, &latest) == RES_OK) {
            printf("最新工资记录：\n");
            ui_print_salary(&latest);
        } else {
            printf("无工资记录。\n");
        }

        salaryN = 0;
        sumGross = 0.0;
        sumNet = 0.0;
        for (j = 0; j < salary_count(); j++) {
            if (salary_get(j, &s) != RES_OK) {
                continue;
            }
            if (strcmp(s.empId, e.empId) != 0) {
                continue;
            }
            salary_calc(&s, NULL, &gross, &net);
            sumGross += gross;
            sumNet += net;
            salaryN++;
        }

        if (salaryN > 0) {
            printf("该职工共有 %d 条工资记录，平均应发：%.2f，平均实发：%.2f\n",
                   salaryN, sumGross / salaryN, sumNet / salaryN);
        }
    }

    if (found == 0) {
        printf("未找到姓名匹配的职工。\n");
    }
}

/* 分档统计 */
static void ui_bucket_stats(void)
{
    BucketStats b;

    if (stats_buckets(&b) != RES_OK) {
        printf("统计失败。\n");
        return;
    }
    if (b.totalEmployees == 0) {
        printf("暂无职工数据。\n");
        return;
    }

    printf("\n===== 分档统计 =====\n");
    printf("职工总人数：%d\n", b.totalEmployees);
    printf("1. 高档（前三项合计 > 3000）：%d 人，占 %.2f%%\n",
           b.count[0], b.percent[0]);
    printf("2. 中档（2000 < 前三项合计 <= 3000）：%d 人，占 %.2f%%\n",
           b.count[1], b.percent[1]);
    printf("3. 低档（1000 < 前三项合计 <= 2000）：%d 人，占 %.2f%%\n",
           b.count[2], b.percent[2]);
    printf("4. 未纳入（无工资记录或前三项合计 <= 1000）：%d 人，占 %.2f%%\n",
           b.lowCount + b.noSalaryCount, b.uncountedPercent);
    printf("   其中无工资记录 %d 人，前三项合计 <= 1000 的 %d 人\n",
           b.noSalaryCount, b.lowCount);
}

/* 部门工资统计 */
static void ui_department_stats(void)
{
    DepartmentStat ds;
    int i;
    int n;

    n = dept_count();
    if (n == 0) {
        printf("暂无部门数据。\n");
        return;
    }

    printf("\n===== 部门工资统计 =====\n");
    for (i = 0; i < n; i++) {
        if (stats_department(i, &ds) != RES_OK) {
            continue;
        }

        printf("\n部门：%s（%s）\n", ds.deptName, ds.deptId);
        printf("职工人数：%d，有工资记录人数：%d\n",
               ds.totalEmployees, ds.withSalary);
        if (ds.withSalary == 0) {
            printf("暂无工资数据。\n");
            continue;
        }

        printf("应发总额：%.2f，平均：%.2f，最高：%.2f，最低：%.2f\n",
               ds.grossTotal, ds.grossAvg, ds.grossMax, ds.grossMin);
        printf("实发总额：%.2f，平均：%.2f，最高：%.2f，最低：%.2f\n",
               ds.netTotal, ds.netAvg, ds.netMax, ds.netMin);
    }
}

/* 查询与统计子菜单 */
static void ui_stats_menu(void)
{
    int choice;

    for (;;) {
        printf("\n--- 查询与统计 ---\n");
        printf("1. 职工工资信息表\n");
        printf("2. 按姓名查询工资及平均工资\n");
        printf("3. 分档统计\n");
        printf("4. 部门工资统计\n");
        printf("0. 返回上一级\n");

        if (util_read_int("请选择：", &choice) == 0) {
            return;
        }

        switch (choice) {
            case 1:
                ui_employee_salary_table();
                break;
            case 2:
                ui_name_salary_query();
                break;
            case 3:
                ui_bucket_stats();
                break;
            case 4:
                ui_department_stats();
                break;
            case 0:
                return;
            default:
                printf("没有这个菜单编号，请重新输入。\n");
                break;
        }
    }
}
/* 批量导入职工 */
static void ui_employee_import(void)
{
    char path[260];
    ImportReport report;
    int ret;

    if (util_read_str("请输入职工导入文件路径：", path, sizeof(path)) == 0) {
        return;
    }

    ret = file_import_employees(path, &report);
    if (ret != RES_OK) {
        printf("导入失败：无法读取导入文件。\n");
        return;
    }

    printf("导入完成：成功 %d 条，重复 %d 条，非法 %d 条，部门不存在 %d 条。\n",
           report.success, report.duplicate,
           report.invalid, report.missingDept);

    if (file_save_all() == RES_OK) {
        printf("导入结果已保存。\n");
    } else {
        printf("导入结果保存失败。\n");
    }
}

/* 手动保存 */
static void ui_file_save(void)
{
    if (file_save_all() == RES_OK) {
        printf("保存成功。\n");
    } else {
        printf("保存失败。\n");
    }
}

/* 从文件重新载入 */
static void ui_file_reload(void)
{
    LoadReport report;
    int ret;

    if (ui_confirm("重新载入会覆盖内存中当前数据，确定继续吗？(y/n)：") == 0) {
        printf("已取消重新载入。\n");
        return;
    }

    ret = file_load_all(&report);
    if (ret != RES_OK) {
        printf("重新载入失败：数据文件读取失败。\n");
        return;
    }

    printf("重新载入完成：部门 成功 %d/跳过 %d，职工 成功 %d/跳过 %d，工资 成功 %d/跳过 %d。\n",
           report.deptLoaded, report.deptSkipped,
           report.empLoaded, report.empSkipped,
           report.salaryLoaded, report.salarySkipped);
}

/* 新建数据集 */
static void ui_file_new_dataset(void)
{
    if (ui_confirm("将清空当前全部部门、职工、工资记录，且无法恢复。继续吗？(y/n)：") == 0) {
        printf("已取消新建数据集。\n");
        return;
    }
    if (ui_confirm("再次确认：确定清空并新建空数据集吗？(y/n)：") == 0) {
        printf("已取消新建数据集。\n");
        return;
    }

    if (file_new_dataset() == RES_OK) {
        printf("已新建空数据集，三个数据文件已清空。\n");
    } else {
        printf("新建数据集失败。\n");
    }
}

/* 文件管理子菜单 */
static void ui_file_menu(void)
{
    int choice;

    for (;;) {
        printf("\n--- 文件管理 ---\n");
        printf("1. 保存\n");
        printf("2. 重新载入\n");
        printf("3. 新建数据集\n");
        printf("0. 返回上一级\n");

        if (util_read_int("请选择：", &choice) == 0) {
            return;
        }

        switch (choice) {
            case 1:
                ui_file_save();
                break;
            case 2:
                ui_file_reload();
                break;
            case 3:
                ui_file_new_dataset();
                break;
            case 0:
                return;
            default:
                printf("没有这个菜单编号，请重新输入。\n");
                break;
        }
    }
}
/* 部门排序 */
static void ui_department_sort(void)
{
    int key;
    int desc;
    int ret;

    if (util_read_int("排序字段（0=编号，1=名称）：", &key) == 0) {
        return;
    }
    if (util_read_int("排序方向（0=升序，1=降序）：", &desc) == 0) {
        return;
    }

    ret = dept_sort(key, desc);
    if (ret != RES_OK) {
        printf("排序失败：请输入正确的字段编号和方向。\n");
        return;
    }

    printf("排序完成。\n");
    ui_department_show();
}

/* 职工排序 */
static void ui_employee_sort(void)
{
    int key;
    int desc;
    int ret;

    if (util_read_int("排序字段（0=编号，1=姓名，2=部门名称）：", &key) == 0) {
        return;
    }
    if (util_read_int("排序方向（0=升序，1=降序）：", &desc) == 0) {
        return;
    }

    ret = emp_sort(key, desc);
    if (ret != RES_OK) {
        printf("排序失败：请输入正确的字段编号和方向。\n");
        return;
    }

    printf("排序完成。\n");
    ui_employee_show();
}

/* 工资记录排序 */
static void ui_salary_sort(void)
{
    int key;
    int desc;
    int ret;

    if (util_read_int("排序字段（0=记录序号，1=发放日期，2=应发工资，3=实发工资）：",
                       &key) == 0) {
        return;
    }
    if (util_read_int("排序方向（0=升序，1=降序）：", &desc) == 0) {
        return;
    }

    ret = salary_sort(key, desc);
    if (ret != RES_OK) {
        printf("排序失败：请输入正确的字段编号和方向。\n");
        return;
    }

    printf("排序完成。\n");
    ui_salary_show();
}
int ui_run(void)
{
    int choice;

    for (;;) {
        print_main_menu();
        if (util_read_int("请输入菜单编号: ", &choice) == 0) {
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
                ui_salary_menu();
                break;
            case 4:
                ui_stats_menu();
                break;
            case 5:
                ui_file_menu();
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
