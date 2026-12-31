#include "fileio.h"
#include "department.h"
#include "employee.h"
#include "salary.h"
#include "util.h"

#include <errno.h>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEPT_FILE      "data/departments.txt"
#define EMP_FILE       "data/employees.txt"
#define SALARY_FILE    "data/salaries.txt"
#define FILE_LINE_LEN  1024

/* 把一行按 | 分成最多 maxFields 个字段，返回字段数；失败返回 -1 */
static int split_fields(char *line, char *fields[], int maxFields)
{
    int count = 0;
    char *p = line;

    fields[count++] = p;

    while (*p != '\0') {
        if (*p == '|') {
            *p = '\0';
            if (count >= maxFields) {
                return -1;
            }
            fields[count++] = p + 1;
        }
        p++;
    }

    return count;
}

/* 读取部门文件；文件不存在时创建空文件 */
static int load_departments(int *loaded, int *skipped)
{
    FILE *fp;
    char line[FILE_LINE_LEN];
    char *fields[4];
    Department d;
    int count;
    int i;
    int ch;

    *loaded = 0;
    *skipped = 0;
    dept_clear();

    fp = fopen(DEPT_FILE, "r");
    if (fp == NULL) {
        fp = fopen(DEPT_FILE, "w");
        if (fp == NULL) {
            return RES_FILE_ERROR;
        }
        fclose(fp);
        return RES_OK;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strchr(line, '\n') == NULL && feof(fp) == 0) {
            while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
                ;
            }
            (*skipped)++;
            continue;
        }

        util_trim(line);
        if (line[0] == '\0') {
            continue;
        }

        count = split_fields(line, fields, 4);
        if (count != 4) {
            (*skipped)++;
            continue;
        }

        for (i = 0; i < 4; i++) {
            util_trim(fields[i]);
        }

        if (strlen(fields[0]) >= sizeof(d.deptId) ||
            strlen(fields[1]) >= sizeof(d.name) ||
            strlen(fields[2]) >= sizeof(d.location) ||
            strlen(fields[3]) >= sizeof(d.phone)) {
            (*skipped)++;
            continue;
        }

        memset(&d, 0, sizeof(d));
        strcpy(d.deptId, fields[0]);
        strcpy(d.name, fields[1]);
        strcpy(d.location, fields[2]);
        strcpy(d.phone, fields[3]);

        if (dept_add(&d) == RES_OK) {
            (*loaded)++;
        } else {
            (*skipped)++;
        }
    }

    fclose(fp);
    return RES_OK;
}

/* 保存部门文件 */
static int save_departments(void)
{
    FILE *fp;
    Department d;
    int i;
    int n;

    fp = fopen(DEPT_FILE, "w");
    if (fp == NULL) {
        return RES_FILE_ERROR;
    }

    n = dept_count();
    for (i = 0; i < n; i++) {
        if (dept_get(i, &d) != RES_OK) {
            fclose(fp);
            return RES_FILE_ERROR;
        }

        if (fprintf(fp, "%s|%s|%s|%s\n",
                    d.deptId, d.name, d.location, d.phone) < 0) {
            fclose(fp);
            return RES_FILE_ERROR;
        }
    }

    if (fclose(fp) != 0) {
        return RES_FILE_ERROR;
    }

    return RES_OK;
}

/* 读取职工文件；文件不存在时创建空文件 */
static int load_employees(int *loaded, int *skipped)
{
    FILE *fp;
    char line[FILE_LINE_LEN];
    char *fields[6];
    Employee e;
    int count;
    int i;
    int ch;

    *loaded = 0;
    *skipped = 0;
    emp_clear();

    fp = fopen(EMP_FILE, "r");
    if (fp == NULL) {
        fp = fopen(EMP_FILE, "w");
        if (fp == NULL) {
            return RES_FILE_ERROR;
        }
        fclose(fp);
        return RES_OK;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strchr(line, '\n') == NULL && feof(fp) == 0) {
            while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
                ;
            }
            (*skipped)++;
            continue;
        }

        util_trim(line);
        if (line[0] == '\0') {
            continue;
        }

        count = split_fields(line, fields, 6);
        if (count != 6) {
            (*skipped)++;
            continue;
        }

        for (i = 0; i < 6; i++) {
            util_trim(fields[i]);
        }

        if (strlen(fields[0]) >= sizeof(e.empId) ||
            strlen(fields[1]) >= sizeof(e.idCard) ||
            strlen(fields[2]) >= sizeof(e.name) ||
            strlen(fields[3]) >= sizeof(e.address) ||
            strlen(fields[4]) >= sizeof(e.phone) ||
            strlen(fields[5]) >= sizeof(e.deptName)) {
            (*skipped)++;
            continue;
        }

        memset(&e, 0, sizeof(e));
        strcpy(e.empId, fields[0]);
        strcpy(e.idCard, fields[1]);
        strcpy(e.name, fields[2]);
        strcpy(e.address, fields[3]);
        strcpy(e.phone, fields[4]);
        strcpy(e.deptName, fields[5]);

        if (emp_add(&e) == RES_OK) {
            (*loaded)++;
        } else {
            (*skipped)++;
        }
    }

    fclose(fp);
    return RES_OK;
}

/* 保存职工文件 */
static int save_employees(void)
{
    FILE *fp;
    Employee e;
    int i;
    int n;

    fp = fopen(EMP_FILE, "w");
    if (fp == NULL) {
        return RES_FILE_ERROR;
    }

    n = emp_count();
    for (i = 0; i < n; i++) {
        if (emp_get(i, &e) != RES_OK) {
            fclose(fp);
            return RES_FILE_ERROR;
        }

        if (fprintf(fp, "%s|%s|%s|%s|%s|%s\n",
                    e.empId, e.idCard, e.name, e.address,
                    e.phone, e.deptName) < 0) {
            fclose(fp);
            return RES_FILE_ERROR;
        }
    }

    if (fclose(fp) != 0) {
        return RES_FILE_ERROR;
    }

    return RES_OK;
}

/* 解析一个非负金额字段 */
static int parse_amount(const char *s, double *out)
{
    char *end;
    double x;

    errno = 0;
    x = strtod(s, &end);
    if (end == s || *end != '\0' || errno == ERANGE) {
        return 0;
    }
    if ((x >= 0.0 && x <= DBL_MAX) == 0) {
        return 0;
    }

    *out = x;
    return 1;
}

/* 读取工资文件；文件不存在时创建空文件 */
static int load_salaries(int *loaded, int *skipped)
{
    FILE *fp;
    char line[FILE_LINE_LEN];
    char *fields[10];
    SalaryRecord s;
    int count;
    int i;
    int ch;

    *loaded = 0;
    *skipped = 0;
    salary_clear();

    fp = fopen(SALARY_FILE, "r");
    if (fp == NULL) {
        fp = fopen(SALARY_FILE, "w");
        if (fp == NULL) {
            return RES_FILE_ERROR;
        }
        fclose(fp);
        return RES_OK;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strchr(line, '\n') == NULL && feof(fp) == 0) {
            while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
                ;
            }
            (*skipped)++;
            continue;
        }

        util_trim(line);
        if (line[0] == '\0') {
            continue;
        }

        count = split_fields(line, fields, 10);
        if (count != 10) {
            (*skipped)++;
            continue;
        }

        for (i = 0; i < 10; i++) {
            util_trim(fields[i]);
        }

        if (fields[0][0] == '\0' ||
            fields[1][0] == '\0' ||
            strlen(fields[0]) >= sizeof(s.recordId) ||
            strlen(fields[1]) >= sizeof(s.empId) ||
            strlen(fields[9]) >= sizeof(s.issueDate)) {
            (*skipped)++;
            continue;
        }

        memset(&s, 0, sizeof(s));
        strcpy(s.recordId, fields[0]);
        strcpy(s.empId, fields[1]);

        if (parse_amount(fields[2], &s.basePay) == 0 ||
            parse_amount(fields[3], &s.dutyPay) == 0 ||
            parse_amount(fields[4], &s.allowance) == 0 ||
            parse_amount(fields[5], &s.medicalInsurance) == 0 ||
            parse_amount(fields[6], &s.bonus) == 0 ||
            parse_amount(fields[7], &s.housingFund) == 0 ||
            parse_amount(fields[8], &s.otherDeduction) == 0) {
            (*skipped)++;
            continue;
        }

        strcpy(s.issueDate, fields[9]);

        if (salary_add(&s) == RES_OK) {
            (*loaded)++;
        } else {
            (*skipped)++;
        }
    }

    fclose(fp);
    return RES_OK;
}

/* 保存工资文件 */
static int save_salaries(void)
{
    FILE *fp;
    SalaryRecord s;
    int i;
    int n;

    fp = fopen(SALARY_FILE, "w");
    if (fp == NULL) {
        return RES_FILE_ERROR;
    }

    n = salary_count();
    for (i = 0; i < n; i++) {
        if (salary_get(i, &s) != RES_OK) {
            fclose(fp);
            return RES_FILE_ERROR;
        }

        if (fprintf(fp, "%s|%s|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f|%s\n",
                    s.recordId, s.empId,
                    s.basePay, s.dutyPay, s.allowance,
                    s.medicalInsurance, s.bonus, s.housingFund,
                    s.otherDeduction, s.issueDate) < 0) {
            fclose(fp);
            return RES_FILE_ERROR;
        }
    }

    if (fclose(fp) != 0) {
        return RES_FILE_ERROR;
    }

    return RES_OK;
}

/* 加载全部数据：部门、职工、工资 */
int file_load_all(LoadReport *report)
{
    int loaded;
    int skipped;

    if (report == NULL) {
        return RES_INVALID;
    }

    memset(report, 0, sizeof(*report));

    if (load_departments(&loaded, &skipped) != RES_OK) {
        return RES_FILE_ERROR;
    }
    report->deptLoaded = loaded;
    report->deptSkipped = skipped;

    if (load_employees(&loaded, &skipped) != RES_OK) {
        return RES_FILE_ERROR;
    }
    report->empLoaded = loaded;
    report->empSkipped = skipped;

    if (load_salaries(&loaded, &skipped) != RES_OK) {
        return RES_FILE_ERROR;
    }
    report->salaryLoaded = loaded;
    report->salarySkipped = skipped;

    return RES_OK;
}

/* 保存全部数据：部门、职工、工资 */
int file_save_all(void)
{
    if (save_departments() != RES_OK) {
        return RES_FILE_ERROR;
    }
    if (save_employees() != RES_OK) {
        return RES_FILE_ERROR;
    }
    return save_salaries();
}

/* 清空内存并重建三个空数据文件 */
int file_new_dataset(void)
{
    dept_clear();
    emp_clear();
    salary_clear();
    return file_save_all();
}

/* 批量导入职工；文件格式与职工数据文件相同 */
int file_import_employees(const char *path, ImportReport *report)
{
    FILE *fp;
    char line[FILE_LINE_LEN];
    char *fields[6];
    Employee e;
    int count;
    int i;
    int ch;
    int ret;

    if (path == NULL || report == NULL) {
        return RES_INVALID;
    }

    memset(report, 0, sizeof(*report));

    fp = fopen(path, "r");
    if (fp == NULL) {
        return RES_FILE_ERROR;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strchr(line, '\n') == NULL && feof(fp) == 0) {
            while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
                ;
            }
            report->invalid++;
            continue;
        }

        util_trim(line);
        if (line[0] == '\0') {
            continue;
        }

        count = split_fields(line, fields, 6);
        if (count != 6) {
            report->invalid++;
            continue;
        }

        for (i = 0; i < 6; i++) {
            util_trim(fields[i]);
        }

        if (strlen(fields[0]) >= sizeof(e.empId) ||
            strlen(fields[1]) >= sizeof(e.idCard) ||
            strlen(fields[2]) >= sizeof(e.name) ||
            strlen(fields[3]) >= sizeof(e.address) ||
            strlen(fields[4]) >= sizeof(e.phone) ||
            strlen(fields[5]) >= sizeof(e.deptName)) {
            report->invalid++;
            continue;
        }

        memset(&e, 0, sizeof(e));
        strcpy(e.empId, fields[0]);
        strcpy(e.idCard, fields[1]);
        strcpy(e.name, fields[2]);
        strcpy(e.address, fields[3]);
        strcpy(e.phone, fields[4]);
        strcpy(e.deptName, fields[5]);

        ret = emp_add(&e);
        if (ret == RES_OK) {
            report->success++;
        } else if (ret == RES_DUPLICATE) {
            report->duplicate++;
        } else if (ret == RES_NOT_FOUND) {
            report->missingDept++;
        } else if (ret == RES_INVALID) {
            report->invalid++;
        } else {
            fclose(fp);
            return RES_FILE_ERROR;
        }
    }

    if (fclose(fp) != 0) {
        return RES_FILE_ERROR;
    }
    return RES_OK;
}