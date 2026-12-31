#include "employee.h"
#include "department.h"
#include "salary.h"

#include <stdlib.h>
#include <string.h>

/* 职工数据：动态数组，初始容量 8，满了之后容量翻倍 */
static Employee *g_emps = NULL;
static int g_empCount = 0;
static int g_empCapacity = 0;

/* 检查字符串中是否包含竖线 */
static int employee_has_pipe(const char *s)
{
    if (strchr(s, '|') != NULL) {
        return 1;
    }
    return 0;
}

/* 校验职工字段；合法返回 1 */
static int employee_validate(const Employee *e)
{
    if (e == NULL) {
        return 0;
    }

    if (e->empId[0] == '\0' || e->idCard[0] == '\0' || e->name[0] == '\0' || e->address[0] == '\0' || e->phone[0] == '\0' || e->deptName[0] == '\0') 
	{
        return 0;
    }

    if (strlen(e->empId) >= ID_LEN || strlen(e->idCard) >= IDCARD_LEN || strlen(e->name) >= NAME_LEN || strlen(e->address) >= ADDRESS_LEN || strlen(e->phone) >= PHONE_LEN || strlen(e->deptName) >= NAME_LEN) 
	{
        return 0;
    }

    if (employee_has_pipe(e->empId) || employee_has_pipe(e->idCard) || employee_has_pipe(e->name) || employee_has_pipe(e->address) || employee_has_pipe(e->phone) || employee_has_pipe(e->deptName)) 
	{
        return 0;
    }

    return 1;
}

/* 清空职工数据并释放内存 */
void emp_clear(void)
{
    free(g_emps);
    g_emps = NULL;
    g_empCount = 0;
    g_empCapacity = 0;
}

/* 返回当前职工数量 */
int emp_count(void)
{
    return g_empCount;
}

/* 按下标取职工 */
int emp_get(int index, Employee *out)
{
    if (out == NULL || index < 0 || index >= g_empCount) {
        return RES_NOT_FOUND;
    }

    *out = g_emps[index];
    return RES_OK;
}

/* 按职工编号查找 */
int emp_find(const char *empId, Employee *out)
{
    int i;

    if (empId == NULL || out == NULL) {
        return RES_INVALID;
    }

    for (i = 0; i < g_empCount; i++) {
        if (strcmp(g_emps[i].empId, empId) == 0) {
            *out = g_emps[i];
            return RES_OK;
        }
    }

    return RES_NOT_FOUND;
}

/* 判断职工编号是否存在 */
int emp_exists(const char *empId)
{
    Employee tmp;
    if (emp_find(empId, &tmp) == RES_OK) {
        return 1;
    }
    return 0;
}

/* 统计某个部门名称下的职工人数 */
int emp_count_by_dept_name(const char *deptName)
{
    int i;
    int count = 0;

    if (deptName == NULL) {
        return 0;
    }

    for (i = 0; i < g_empCount; i++) {
        if (strcmp(g_emps[i].deptName, deptName) == 0) {
            count++;
        }
    }

    return count;
}

/* 新增职工，必要时扩容 */
int emp_add(const Employee *e)
{
    int i;
    int newCapacity;
    Employee *newArray;

    if (employee_validate(e) == 0) {
        return RES_INVALID;
    }

    if (dept_exists_by_name(e->deptName) == 0) {
        return RES_NOT_FOUND;
    }

    for (i = 0; i < g_empCount; i++) {
        if (strcmp(g_emps[i].empId, e->empId) == 0 ||
            strcmp(g_emps[i].idCard, e->idCard) == 0) {
            return RES_DUPLICATE;
        }
    }

    if (g_empCount >= g_empCapacity) {
        if (g_empCapacity == 0) {
            newCapacity = 8;
        } else {
            newCapacity = g_empCapacity * 2;
        }
        newArray = (Employee *)realloc(g_emps,
                                       (size_t)newCapacity * sizeof(Employee));
        if (newArray == NULL) {
            return RES_NO_MEMORY;
        }
        g_emps = newArray;
        g_empCapacity = newCapacity;
    }

    g_emps[g_empCount] = *e;
    g_empCount++;
    return RES_OK;
}

/* 修改职工：职工编号不变，可改其他字段 */
int emp_update(const char *empId, const Employee *newData)
{
    int i;
    int index = -1;
    Employee candidate;

    if (empId == NULL || newData == NULL) {
        return RES_INVALID;
    }

    for (i = 0; i < g_empCount; i++) {
        if (strcmp(g_emps[i].empId, empId) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return RES_NOT_FOUND;
    }

    if (strlen(newData->idCard) >= sizeof(candidate.idCard) ||
        strlen(newData->name) >= sizeof(candidate.name) ||
        strlen(newData->address) >= sizeof(candidate.address) ||
        strlen(newData->phone) >= sizeof(candidate.phone) ||
        strlen(newData->deptName) >= sizeof(candidate.deptName)) {
        return RES_INVALID;
    }

    candidate = g_emps[index];
    strcpy(candidate.idCard, newData->idCard);
    strcpy(candidate.name, newData->name);
    strcpy(candidate.address, newData->address);
    strcpy(candidate.phone, newData->phone);
    strcpy(candidate.deptName, newData->deptName);

    if (employee_validate(&candidate) == 0) {
        return RES_INVALID;
    }
    if (dept_exists_by_name(candidate.deptName) == 0) {
        return RES_NOT_FOUND;
    }

    for (i = 0; i < g_empCount; i++) {
        if (i != index && strcmp(g_emps[i].idCard, candidate.idCard) == 0) {
            return RES_DUPLICATE;
        }
    }

    g_emps[index] = candidate;
    return RES_OK;
}

/* 删除职工：有工资记录时禁止删除 */
int emp_delete(const char *empId)
{
    int i;
    int index = -1;

    if (empId == NULL) {
        return RES_INVALID;
    }

    for (i = 0; i < g_empCount; i++) {
        if (strcmp(g_emps[i].empId, empId) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return RES_NOT_FOUND;
    }

    if (salary_count_by_emp(empId) > 0) {
        return RES_RELATED;
    }

    for (i = index; i < g_empCount - 1; i++) {
        g_emps[i] = g_emps[i + 1];
    }
    g_empCount--;
    return RES_OK;
}

/* 部门改名时，批量替换职工表中的部门名称 */
int emp_replace_dept_name(const char *oldName, const char *newName)
{
    int i;
    int count = 0;

    if (oldName == NULL || newName == NULL) {
        return 0;
    }
    if (strlen(newName) >= NAME_LEN) {
        return 0;
    }

    for (i = 0; i < g_empCount; i++) {
        if (strcmp(g_emps[i].deptName, oldName) == 0) {
            strcpy(g_emps[i].deptName, newName);
            count++;
        }
    }

    return count;
}
/* 职工排序：key=0 编号，1 姓名，2 部门名称；desc=0 升序，1 降序 */
int emp_sort(int key, int desc)
{
    int i;
    int j;
    int cmp;
    Employee tmp;

    if ((key < 0 || key > 2) || (desc != 0 && desc != 1)) {
        return RES_INVALID;
    }

    for (i = 1; i < g_empCount; i++) {
        tmp = g_emps[i];
        j = i - 1;

        while (j >= 0) {
            if (key == 0) {
                cmp = strcmp(g_emps[j].empId, tmp.empId);
            } else if (key == 1) {
                cmp = strcmp(g_emps[j].name, tmp.name);
            } else {
                cmp = strcmp(g_emps[j].deptName, tmp.deptName);
            }
            if (desc) {
                cmp = -cmp;
            }
            if (cmp <= 0) {
                break;
            }
            g_emps[j + 1] = g_emps[j];
            j--;
        }

        g_emps[j + 1] = tmp;
    }

    return RES_OK;
}
