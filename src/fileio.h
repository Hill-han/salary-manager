#ifndef FILEIO_H
#define FILEIO_H

#include "models.h"

/* 加载全部数据；当前阶段先只加载部门数据，后续扩展职工和工资 */
int file_load_all(LoadReport *report);

/* 保存全部数据；当前阶段先只保存部门数据 */
int file_save_all(void);

#endif
