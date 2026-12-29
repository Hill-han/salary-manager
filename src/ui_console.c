#include <stdio.h>
#include <string.h>
#include "ui_console.h"
#include "util.h"
#include "department.h"
#include "employee.h"
#include "salary.h"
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

/* 删除确认：输入 y 或 Y 表示确认 */
static int ui_confirm(const char *prompt)
{
    char answer[8];

    if (!util_read_str(prompt, answer, sizeof(answer))) {
        return 0;
    }
    return answer[0] == 'y' || answer[0] == 'Y';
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

/* 修改部门 */
static void ui_department_modify(void)
{
    char deptId[ID_LEN];
    Department oldDept;
    Department updated;
    int ret;

    if (!util_read_str("请输入要修改的部门编号：", deptId, sizeof(deptId))) {
        return;
    }
    if (dept_find(deptId, &oldDept) != RES_OK) {
        printf("未找到该部门。\n");
        return;
    }

    printf("修改前的部门信息：\n");
    ui_print_department(&oldDept);

    strcpy(updated.deptId, oldDept.deptId);
    if (!util_read_str("请输入新的部门名称：", updated.name, sizeof(updated.name))) {
        return;
    }
    if (!util_read_str("请输入新的部门地点：", updated.location, sizeof(updated.location))) {
        return;
    }
    if (!util_read_str("请输入新的联系电话：", updated.phone, sizeof(updated.phone))) {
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

    if (!util_read_str("请输入要删除的部门编号：", deptId, sizeof(deptId))) {
        return;
    }
    if (dept_find(deptId, &d) != RES_OK) {
        printf("未找到该部门。\n");
        return;
    }

    printf("待删除的部门：\n");
    ui_print_department(&d);
    if (!ui_confirm("确定删除吗？(y/n)：")) {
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
        printf("4. 显示全部部门\n");
        printf("0. 返回上一级\n");

        if (!util_read_int("请选择：", &choice)) {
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

/* 修改职工 */
static void ui_employee_modify(void)
{
    char empId[ID_LEN];
    Employee oldEmp;
    Employee updated;
    int ret;

    if (!util_read_str("请输入要修改的职工编号：", empId, sizeof(empId))) {
        return;
    }
    if (emp_find(empId, &oldEmp) != RES_OK) {
        printf("未找到该职工。\n");
        return;
    }

    printf("修改前的职工信息：\n");
    ui_print_employee(&oldEmp);

    strcpy(updated.empId, oldEmp.empId);
    if (!util_read_str("请输入新的身份证号：", updated.idCard, sizeof(updated.idCard))) {
        return;
    }
    if (!util_read_str("请输入新的姓名：", updated.name, sizeof(updated.name))) {
        return;
    }
    if (!util_read_str("请输入新的住址：", updated.address, sizeof(updated.address))) {
        return;
    }
    if (!util_read_str("请输入新的联系电话：", updated.phone, sizeof(updated.phone))) {
        return;
    }
    if (!util_read_str("请输入新的所属部门名称：", updated.deptName, sizeof(updated.deptName))) {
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

    if (!util_read_str("请输入要删除的职工编号：", empId, sizeof(empId))) {
        return;
    }
    if (emp_find(empId, &e) != RES_OK) {
        printf("未找到该职工。\n");
        return;
    }

    printf("待删除的职工：\n");
    ui_print_employee(&e);
    if (!ui_confirm("确定删除吗？(y/n)：")) {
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
        printf("4. 显示全部职工\n");
        printf("0. 返回上一级\n");

        if (!util_read_int("请选择：", &choice)) {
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

/* 录入工资记录 */
static void ui_salary_add(void)
{
    SalaryRecord s;
    int ret;

    s.recordId[0] = '\0';

    if (!util_read_str("请输入职工编号：", s.empId, sizeof(s.empId))) {
        return;
    }
    if (!util_read_money("请输入基本工资：", &s.basePay)) {
        return;
    }
    if (!util_read_money("请输入职务工资：", &s.dutyPay)) {
        return;
    }
    if (!util_read_money("请输入津贴：", &s.allowance)) {
        return;
    }
    if (!util_read_money("请输入医疗保险：", &s.medicalInsurance)) {
        return;
    }
    if (!util_read_money("请输入奖金：", &s.bonus)) {
        return;
    }
    if (!util_read_money("请输入公积金：", &s.housingFund)) {
        return;
    }
    if (!util_read_money("请输入其他扣除项：", &s.otherDeduction)) {
        return;
    }
    if (!util_read_date("请输入发放日期（YYYY-MM-DD）：",
                        s.issueDate, sizeof(s.issueDate))) {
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

    if (!util_read_str("请输入要修改的工资记录序号：", recordId, sizeof(recordId))) {
        return;
    }
    if (salary_find(recordId, &oldRecord) != RES_OK) {
        printf("未找到该工资记录。\n");
        return;
    }

    printf("修改前的工资记录：\n");
    ui_print_salary(&oldRecord);

    strcpy(updated.recordId, oldRecord.recordId);
    if (!util_read_str("请输入新的职工编号：", updated.empId, sizeof(updated.empId))) {
        return;
    }
    if (!util_read_money("请输入新的基本工资：", &updated.basePay)) {
        return;
    }
    if (!util_read_money("请输入新的职务工资：", &updated.dutyPay)) {
        return;
    }
    if (!util_read_money("请输入新的津贴：", &updated.allowance)) {
        return;
    }
    if (!util_read_money("请输入新的医疗保险：", &updated.medicalInsurance)) {
        return;
    }
    if (!util_read_money("请输入新的奖金：", &updated.bonus)) {
        return;
    }
    if (!util_read_money("请输入新的公积金：", &updated.housingFund)) {
        return;
    }
    if (!util_read_money("请输入新的其他扣除项：", &updated.otherDeduction)) {
        return;
    }
    if (!util_read_date("请输入新的发放日期（YYYY-MM-DD）：",
                        updated.issueDate, sizeof(updated.issueDate))) {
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

    if (!util_read_str("请输入要删除的工资记录序号：", recordId, sizeof(recordId))) {
        return;
    }
    if (salary_find(recordId, &s) != RES_OK) {
        printf("未找到该工资记录。\n");
        return;
    }

    printf("待删除的工资记录：\n");
    ui_print_salary(&s);
    if (!ui_confirm("确定删除吗？(y/n)：")) {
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
        printf("4. 显示全部工资记录\n");
        printf("0. 返回上一级\n");

        if (!util_read_int("请选择：", &choice)) {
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
                ui_salary_show();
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
                ui_salary_menu();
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
