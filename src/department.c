#include "department.h"
#include <string.h>

/* 部门数据：固定数组，最多 50 个，数据保存在本文件内部 */
static Department g_depts[MAX_DEPT];
static int g_deptCount = 0;

/* 检查字符串中是否包含竖线；文件格式用 | 分隔 */
static int dept_has_pipe(const char *s)
{
    return strchr(s, '|') != NULL;
}

/* 校验一个部门结构体的字段是否合法；合法返回 1 */
static int dept_validate(const Department *d)
{
    if (d == NULL) {
        return 0;
    }

    if (d->deptId[0] == '\0' ||
        d->name[0] == '\0' ||
        d->location[0] == '\0' ||
        d->phone[0] == '\0') {
        return 0;
    }

    if (strlen(d->deptId) >= ID_LEN ||
        strlen(d->name) >= NAME_LEN ||
        strlen(d->location) >= LOCATION_LEN ||
        strlen(d->phone) >= PHONE_LEN) {
        return 0;
    }

    if (dept_has_pipe(d->deptId) ||
        dept_has_pipe(d->name) ||
        dept_has_pipe(d->location) ||
        dept_has_pipe(d->phone)) {
        return 0;
    }

    return 1;
}

/* 清空部门数据，只把数量置 0 */
void dept_clear(void)
{
    g_deptCount = 0;
}

/* 返回当前部门数量 */
int dept_count(void)
{
    return g_deptCount;
}

/* 按数组下标取部门 */
int dept_get(int index, Department *out)
{
    if (out == NULL || index < 0 || index >= g_deptCount) {
        return RES_NOT_FOUND;
    }

    *out = g_depts[index];
    return RES_OK;
}

/* 按部门编号查找 */
int dept_find(const char *deptId, Department *out)
{
    int i;

    if (deptId == NULL || out == NULL) {
        return RES_INVALID;
    }

    for (i = 0; i < g_deptCount; i++) {
        if (strcmp(g_depts[i].deptId, deptId) == 0) {
            *out = g_depts[i];
            return RES_OK;
        }
    }

    return RES_NOT_FOUND;
}

/* 按部门名称查找 */
int dept_find_by_name(const char *name, Department *out)
{
    int i;

    if (name == NULL || out == NULL) {
        return RES_INVALID;
    }

    for (i = 0; i < g_deptCount; i++) {
        if (strcmp(g_depts[i].name, name) == 0) {
            *out = g_depts[i];
            return RES_OK;
        }
    }

    return RES_NOT_FOUND;
}

/* 判断部门编号是否存在 */
int dept_exists(const char *deptId)
{
    Department tmp;
    return dept_find(deptId, &tmp) == RES_OK ? 1 : 0;
}

/* 判断部门名称是否存在 */
int dept_exists_by_name(const char *name)
{
    Department tmp;
    return dept_find_by_name(name, &tmp) == RES_OK ? 1 : 0;
}

/* 新增部门 */
int dept_add(const Department *d)
{
    int i;

    if (!dept_validate(d)) {
        return RES_INVALID;
    }

    if (g_deptCount >= MAX_DEPT) {
        return RES_NO_MEMORY;
    }

    /* 部门编号和部门名称都不能重复 */
    for (i = 0; i < g_deptCount; i++) {
        if (strcmp(g_depts[i].deptId, d->deptId) == 0 ||
            strcmp(g_depts[i].name, d->name) == 0) {
            return RES_DUPLICATE;
        }
    }

    g_depts[g_deptCount] = *d;
    g_deptCount++;
    return RES_OK;
}
