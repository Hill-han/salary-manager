#include <stdio.h>
#include "employee.h"
#include "fileio.h"
#include "salary.h"
#include "ui_console.h"

int main(void)
{
    LoadReport report;

    if (file_load_all(&report) == RES_OK) {
        printf("部门数据加载完成：成功 %d 条，跳过 %d 条。\n",
               report.deptLoaded, report.deptSkipped);
        printf("职工数据加载完成：成功 %d 条，跳过 %d 条。\n",
               report.empLoaded, report.empSkipped);
        printf("工资数据加载完成：成功 %d 条，跳过 %d 条。\n",
               report.salaryLoaded, report.salarySkipped);
    } else {
        printf("数据文件加载失败，程序将使用空数据运行。\n");
    }

    ui_run();

    if (file_save_all() != RES_OK) {
        printf("保存数据文件失败。\n");
    }

    emp_clear();
    salary_clear();
    return 0;
}
