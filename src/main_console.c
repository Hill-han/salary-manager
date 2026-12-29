#include <stdio.h>
#include "fileio.h"
#include "ui_console.h"

int main(void)
{
    LoadReport report;

    if (file_load_all(&report) == RES_OK) {
        printf("部门数据加载完成：成功 %d 条，跳过 %d 条。\n",
               report.deptLoaded, report.deptSkipped);
    } else {
        printf("部门数据文件加载失败，程序将使用空数据运行。\n");
    }

    ui_run();

    if (file_save_all() != RES_OK) {
        printf("保存数据文件失败。\n");
    }

    return 0;
}
