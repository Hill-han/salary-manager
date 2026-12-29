#ifndef DEPARTMENT_H
#define DEPARTMENT_H


#include "models.h"

/*清空内存中的部门数据*/ 
void dept_clear(void);

/*返回当前部门数量*/ 
int dept_count(void);

/*按下标取出部门*/ 
int dept_get(int index,Department *out);

/*按部门编号查找*/ 
int dept_find(const char *deptId, Department *out);


/*按部门名称查找*/
int dept_find_by_name(const char*name,Department *out);


/*判断部门编号是否存在，存在返回1，否则返回0*/
int dept_exists(const char *deptId);


/*判断部门名称是否存在，存在返回1，否则返回0*/
int dept_exists_by_name(const char *name);


/*新增部门；检查非空，长度，重复，字符和50个上限*/
int dept_add(const Department *d);

int dept_update(const char *deptId, const Department *newData);
int dept_delete(const char *deptId);

int dept_sort(int key, int desc);

#endif 

 
