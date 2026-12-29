#include "stats.h"
#include "department.h"
#include "employee.h"
#include "salary.h"

#include <string.h>

/* 总体工资统计：每名职工只取最新一条工资记录 */
int stats_overall(OverallStats *out)
{
    Employee e;
    SalaryRecord latest;
    double gross;
    double net;
    int i;
    int n;

    if (out == NULL) {
        return RES_INVALID;
    }

    memset(out, 0, sizeof(*out));
    out->totalEmployees = emp_count();

    n = emp_count();
    for (i = 0; i < n; i++) {
        if (emp_get(i, &e) != RES_OK) {
            continue;
        }
        if (salary_latest_by_emp(e.empId, &latest) != RES_OK) {
            continue;
        }

        salary_calc(&latest, NULL, &gross, &net);

        if (out->withSalary == 0) {
            out->grossMax = gross;
            out->grossMin = gross;
            out->netMax = net;
            out->netMin = net;
        } else {
            if (gross > out->grossMax) {
                out->grossMax = gross;
            }
            if (gross < out->grossMin) {
                out->grossMin = gross;
            }
            if (net > out->netMax) {
                out->netMax = net;
            }
            if (net < out->netMin) {
                out->netMin = net;
            }
        }

        out->withSalary++;
        out->compTotal[0] += latest.basePay;
        out->compTotal[1] += latest.dutyPay;
        out->compTotal[2] += latest.allowance;
        out->compTotal[3] += latest.medicalInsurance;
        out->compTotal[4] += latest.bonus;
        out->compTotal[5] += latest.housingFund;
        out->compTotal[6] += latest.otherDeduction;
        out->grossTotal += gross;
        out->netTotal += net;
    }

    if (out->withSalary > 0) {
        for (i = 0; i < 7; i++) {
            out->compAvg[i] = out->compTotal[i] / out->withSalary;
        }
        out->grossAvg = out->grossTotal / out->withSalary;
        out->netAvg = out->netTotal / out->withSalary;
    }

    return RES_OK;
}

/* 分档统计：count[0] 高档，count[1] 中档，count[2] 低档 */
int stats_buckets(BucketStats *out)
{
    Employee e;
    SalaryRecord latest;
    double firstThree;
    int i;
    int n;

    if (out == NULL) {
        return RES_INVALID;
    }

    memset(out, 0, sizeof(*out));
    out->totalEmployees = emp_count();

    n = emp_count();
    for (i = 0; i < n; i++) {
        if (emp_get(i, &e) != RES_OK) {
            continue;
        }
        if (salary_latest_by_emp(e.empId, &latest) != RES_OK) {
            out->noSalaryCount++;
            continue;
        }

        salary_calc(&latest, &firstThree, NULL, NULL);
        if (firstThree > 3000.0) {
            out->count[0]++;
        } else if (firstThree > 2000.0) {
            out->count[1]++;
        } else if (firstThree > 1000.0) {
            out->count[2]++;
        } else {
            out->lowCount++;
        }
    }

    if (out->totalEmployees > 0) {
        for (i = 0; i < 3; i++) {
            out->percent[i] = (double)out->count[i] /
                              out->totalEmployees * 100.0;
        }
        out->uncountedPercent =
            (double)(out->lowCount + out->noSalaryCount) /
            out->totalEmployees * 100.0;
    }

    return RES_OK;
}

/* 部门工资统计：以职工当前所属部门名称为准 */
int stats_department(int deptIndex, DepartmentStat *out)
{
    Department dept;
    Employee e;
    SalaryRecord latest;
    double gross;
    double net;
    int i;
    int n;

    if (out == NULL) {
        return RES_INVALID;
    }
    if (dept_get(deptIndex, &dept) != RES_OK) {
        return RES_NOT_FOUND;
    }

    memset(out, 0, sizeof(*out));
    strcpy(out->deptId, dept.deptId);
    strcpy(out->deptName, dept.name);
    out->totalEmployees = emp_count_by_dept_name(dept.name);

    n = emp_count();
    for (i = 0; i < n; i++) {
        if (emp_get(i, &e) != RES_OK) {
            continue;
        }
        if (strcmp(e.deptName, dept.name) != 0) {
            continue;
        }
        if (salary_latest_by_emp(e.empId, &latest) != RES_OK) {
            continue;
        }

        salary_calc(&latest, NULL, &gross, &net);

        if (out->withSalary == 0) {
            out->grossMax = gross;
            out->grossMin = gross;
            out->netMax = net;
            out->netMin = net;
        } else {
            if (gross > out->grossMax) {
                out->grossMax = gross;
            }
            if (gross < out->grossMin) {
                out->grossMin = gross;
            }
            if (net > out->netMax) {
                out->netMax = net;
            }
            if (net < out->netMin) {
                out->netMin = net;
            }
        }

        out->withSalary++;
        out->grossTotal += gross;
        out->netTotal += net;
    }

    if (out->withSalary > 0) {
        out->grossAvg = out->grossTotal / out->withSalary;
        out->netAvg = out->netTotal / out->withSalary;
    }

    return RES_OK;
}
