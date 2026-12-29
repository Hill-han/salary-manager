#ifndef FILEIO_H
#define FILEIO_H

#include "models.h"

/* 加载全部数据；当前加载部门、职工，工资数据后续扩展 */
int file_load_all(LoadReport *report);

/* 保存全部数据；当前保存部门、职工，工资数据后续扩展 */
int file_save_all(void);

#endif
