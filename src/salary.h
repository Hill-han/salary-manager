#ifndef SALARY_H
#define SALARY_H

#include "models.h"

/* 清空工资记录并释放动态数组 */
void salary_clear(void);

/* 返回工资记录数量 */
int salary_count(void);

/* 按下标取工资记录 */
int salary_get(int index, SalaryRecord *out);

/* 按记录序号查找 */
int salary_find(const char *recordId, SalaryRecord *out);

/* 判断记录序号是否存在 */
int salary_exists(const char *recordId);

/* 统计某职工的工资记录数 */
int salary_count_by_emp(const char *empId);

/* 取某职工最新工资记录 */
int salary_latest_by_emp(const char *empId, SalaryRecord *out);

/* 计算前三项合计、应发、实发 */
int salary_calc(const SalaryRecord *r,
                double *firstThree, double *gross, double *net);

/* 新增工资记录；记录序号为空时自动生成 */
int salary_add(SalaryRecord *r);

int salary_update(const char *recordId, const SalaryRecord *newData);
int salary_delete(const char *recordId);

int salary_sort(int key, int desc);

#endif
