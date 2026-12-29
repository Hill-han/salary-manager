#ifndef FILEIO_H
#define FILEIO_H

#include "models.h"

/* 加载全部数据；当前加载部门、职工，工资数据后续扩展 */
int file_load_all(LoadReport *report);

/* 保存全部数据；当前保存部门、职工，工资数据后续扩展 */
int file_save_all(void);

/* 清空内存并重建三个空数据文件 */
int file_new_dataset(void);

/* 批量导入职工；文件格式与职工数据文件相同 */
int file_import_employees(const char *path, ImportReport *report);

#endif
