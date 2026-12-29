#include <stdio.h>	 
#include "ui_console.h"
#include "util.h"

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
                printf("【部门管理】功能将在下一步实现。\n");
                break;
            case 2:
                printf("【职工管理】功能将在后续实现。\n");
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
