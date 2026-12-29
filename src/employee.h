#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "models.h"

/* 清空职工数据并释放动态数组 */
void emp_clear(void);

/* 返回当前职工数量 */
int emp_count(void);

/* 按数组下标取职工 */
int emp_get(int index, Employee *out);

/* 按职工编号查找 */
int emp_find(const char *empId, Employee *out);

/* 判断职工编号是否存在 */
int emp_exists(const char *empId);

/* 统计某个部门名称下的职工人数 */
int emp_count_by_dept_name(const char *deptName);

/* 新增职工：检查字段、部门是否存在、编号和身份证号是否重复 */
int emp_add(const Employee *e);

int emp_update(const char *empId, const Employee *newData);
int emp_delete(const char *empId);
int emp_replace_dept_name(const char *oldName, const char *newName);

int emp_sort(int key, int desc);

#endif
