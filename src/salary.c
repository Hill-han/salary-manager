#include "salary.h"
#include "employee.h"
#include "util.h"

#include <errno.h>
#include <float.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 工资记录：动态数组，初始容量 8，满了之后容量翻倍 */
static SalaryRecord *g_salaries = NULL;
static int g_salaryCount = 0;
static int g_salaryCapacity = 0;

/* 判断金额是否合法：非负且有限 */
static int salary_amount_valid(double x)
{
    return x >= 0.0 && x <= DBL_MAX;
}

/* 校验工资记录字段；合法返回 1 */
static int salary_validate(const SalaryRecord *r)
{
    if (r == NULL) {
        return 0;
    }

    if (r->recordId[0] == '\0' ||
        r->empId[0] == '\0' ||
        r->issueDate[0] == '\0') {
        return 0;
    }

    if (strlen(r->recordId) >= ID_LEN ||
        strlen(r->empId) >= ID_LEN) {
        return 0;
    }

    if (strchr(r->recordId, '|') != NULL ||
        strchr(r->empId, '|') != NULL ||
        strchr(r->issueDate, '|') != NULL) {
        return 0;
    }

    if (!salary_amount_valid(r->basePay) ||
        !salary_amount_valid(r->dutyPay) ||
        !salary_amount_valid(r->allowance) ||
        !salary_amount_valid(r->medicalInsurance) ||
        !salary_amount_valid(r->bonus) ||
        !salary_amount_valid(r->housingFund) ||
        !salary_amount_valid(r->otherDeduction)) {
        return 0;
    }

    if (!util_date_valid(r->issueDate)) {
        return 0;
    }

    return 1;
}

/* 查找当前最大数字序号，用于生成 G00001 形式的新序号 */
static int salary_max_sequence(void)
{
    int i;
    int maxValue = 0;

    for (i = 0; i < g_salaryCount; i++) {
        if (g_salaries[i].recordId[0] == 'G') {
            char *end;
            long value;

            errno = 0;
            value = strtol(g_salaries[i].recordId + 1, &end, 10);
            if (end != g_salaries[i].recordId + 1 &&
                *end == '\0' &&
                errno == 0 &&
                value > 0 &&
                value <= INT_MAX) {
                if ((int)value > maxValue) {
                    maxValue = (int)value;
                }
            }
        }
    }

    return maxValue;
}

/* 生成一个不重复的 G + 5 位数字序号 */
static void salary_generate_id(char *buf)
{
    int next = salary_max_sequence() + 1;

    for (;;) {
        sprintf(buf, "G%05d", next);
        if (!salary_exists(buf)) {
            return;
        }
        next++;
    }
}

/* 清空工资记录并释放内存 */
void salary_clear(void)
{
    free(g_salaries);
    g_salaries = NULL;
    g_salaryCount = 0;
    g_salaryCapacity = 0;
}

/* 返回工资记录数量 */
int salary_count(void)
{
    return g_salaryCount;
}

/* 按下标取工资记录 */
int salary_get(int index, SalaryRecord *out)
{
    if (out == NULL || index < 0 || index >= g_salaryCount) {
        return RES_NOT_FOUND;
    }

    *out = g_salaries[index];
    return RES_OK;
}

/* 按记录序号查找 */
int salary_find(const char *recordId, SalaryRecord *out)
{
    int i;

    if (recordId == NULL || out == NULL) {
        return RES_INVALID;
    }

    for (i = 0; i < g_salaryCount; i++) {
        if (strcmp(g_salaries[i].recordId, recordId) == 0) {
            *out = g_salaries[i];
            return RES_OK;
        }
    }

    return RES_NOT_FOUND;
}

/* 判断记录序号是否存在 */
int salary_exists(const char *recordId)
{
    SalaryRecord tmp;
    return salary_find(recordId, &tmp) == RES_OK ? 1 : 0;
}

/* 统计某职工的工资记录数 */
int salary_count_by_emp(const char *empId)
{
    int i;
    int count = 0;

    if (empId == NULL) {
        return 0;
    }

    for (i = 0; i < g_salaryCount; i++) {
        if (strcmp(g_salaries[i].empId, empId) == 0) {
            count++;
        }
    }

    return count;
}

/* 取某职工最新工资记录：发放日期最大，日期相同取记录序号较大的 */
int salary_latest_by_emp(const char *empId, SalaryRecord *out)
{
    int i;
    int found = 0;
    SalaryRecord best;

    if (empId == NULL || out == NULL) {
        return RES_INVALID;
    }

    memset(&best, 0, sizeof(best));

    for (i = 0; i < g_salaryCount; i++) {
        if (strcmp(g_salaries[i].empId, empId) != 0) {
            continue;
        }

        if (!found ||
            strcmp(g_salaries[i].issueDate, best.issueDate) > 0 ||
            (strcmp(g_salaries[i].issueDate, best.issueDate) == 0 &&
             strcmp(g_salaries[i].recordId, best.recordId) > 0)) {
            best = g_salaries[i];
            found = 1;
        }
    }

    if (!found) {
        return RES_NOT_FOUND;
    }

    *out = best;
    return RES_OK;
}

/* 计算前三项合计、应发、实发 */
int salary_calc(const SalaryRecord *r,
                double *firstThree, double *gross, double *net)
{
    double f;
    double g;
    double n;

    if (r == NULL) {
        return RES_INVALID;
    }

    f = r->basePay + r->dutyPay + r->allowance;
    g = f + r->medicalInsurance + r->bonus + r->housingFund;
    n = g - r->otherDeduction;

    if (firstThree != NULL) {
        *firstThree = f;
    }
    if (gross != NULL) {
        *gross = g;
    }
    if (net != NULL) {
        *net = n;
    }

    return RES_OK;
}

/* 新增工资记录；记录序号为空时自动生成 */
int salary_add(SalaryRecord *r)
{
    int i;
    int newCapacity;
    SalaryRecord *newArray;

    if (r == NULL) {
        return RES_INVALID;
    }

    if (r->recordId[0] == '\0') {
        salary_generate_id(r->recordId);
    }

    if (!salary_validate(r)) {
        return RES_INVALID;
    }

    if (!emp_exists(r->empId)) {
        return RES_NOT_FOUND;
    }

    for (i = 0; i < g_salaryCount; i++) {
        if (strcmp(g_salaries[i].recordId, r->recordId) == 0) {
            return RES_DUPLICATE;
        }
    }

    if (g_salaryCount >= g_salaryCapacity) {
        newCapacity = (g_salaryCapacity == 0 ? 8 : g_salaryCapacity * 2);
        newArray = (SalaryRecord *)realloc(g_salaries,
                                           (size_t)newCapacity * sizeof(SalaryRecord));
        if (newArray == NULL) {
            return RES_NO_MEMORY;
        }
        g_salaries = newArray;
        g_salaryCapacity = newCapacity;
    }

    g_salaries[g_salaryCount] = *r;
    g_salaryCount++;
    return RES_OK;
}

/* 修改工资记录：记录序号不变，可改职工、金额和日期 */
int salary_update(const char *recordId, const SalaryRecord *newData)
{
    int i;
    int index = -1;
    SalaryRecord candidate;

    if (recordId == NULL || newData == NULL) {
        return RES_INVALID;
    }

    for (i = 0; i < g_salaryCount; i++) {
        if (strcmp(g_salaries[i].recordId, recordId) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return RES_NOT_FOUND;
    }

    if (strlen(newData->empId) >= sizeof(candidate.empId) ||
        strlen(newData->issueDate) >= sizeof(candidate.issueDate)) {
        return RES_INVALID;
    }

    candidate = g_salaries[index];
    strcpy(candidate.empId, newData->empId);
    candidate.basePay = newData->basePay;
    candidate.dutyPay = newData->dutyPay;
    candidate.allowance = newData->allowance;
    candidate.medicalInsurance = newData->medicalInsurance;
    candidate.bonus = newData->bonus;
    candidate.housingFund = newData->housingFund;
    candidate.otherDeduction = newData->otherDeduction;
    strcpy(candidate.issueDate, newData->issueDate);

    if (!salary_validate(&candidate)) {
        return RES_INVALID;
    }
    if (!emp_exists(candidate.empId)) {
        return RES_NOT_FOUND;
    }

    g_salaries[index] = candidate;
    return RES_OK;
}

/* 删除工资记录 */
int salary_delete(const char *recordId)
{
    int i;
    int index = -1;

    if (recordId == NULL) {
        return RES_INVALID;
    }

    for (i = 0; i < g_salaryCount; i++) {
        if (strcmp(g_salaries[i].recordId, recordId) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return RES_NOT_FOUND;
    }

    for (i = index; i < g_salaryCount - 1; i++) {
        g_salaries[i] = g_salaries[i + 1];
    }
    g_salaryCount--;
    return RES_OK;
}
/* 工资记录排序：key=0 序号，1 日期，2 应发，3 实发；desc=0 升序，1 降序 */
int salary_sort(int key, int desc)
{
    int i;
    int j;
    int cmp;
    double left;
    double right;
    SalaryRecord tmp;

    if ((key < 0 || key > 3) || (desc != 0 && desc != 1)) {
        return RES_INVALID;
    }

    for (i = 1; i < g_salaryCount; i++) {
        tmp = g_salaries[i];
        j = i - 1;

        while (j >= 0) {
            if (key == 0) {
                cmp = strcmp(g_salaries[j].recordId, tmp.recordId);
            } else if (key == 1) {
                cmp = strcmp(g_salaries[j].issueDate, tmp.issueDate);
            } else {
                if (key == 2) {
                    salary_calc(&g_salaries[j], NULL, &left, NULL);
                    salary_calc(&tmp, NULL, &right, NULL);
                } else {
                    salary_calc(&g_salaries[j], NULL, NULL, &left);
                    salary_calc(&tmp, NULL, NULL, &right);
                }
                if (left < right) {
                    cmp = -1;
                } else if (left > right) {
                    cmp = 1;
                } else {
                    cmp = strcmp(g_salaries[j].recordId, tmp.recordId);
                }
            }
            if (desc) {
                cmp = -cmp;
            }
            if (cmp <= 0) {
                break;
            }
            g_salaries[j + 1] = g_salaries[j];
            j--;
        }

        g_salaries[j + 1] = tmp;
    }

    return RES_OK;
}