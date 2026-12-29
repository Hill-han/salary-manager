#include "fileio.h"
#include "department.h"
#include "util.h"

#include <stdio.h>
#include <string.h>

#define DEPT_FILE      "data/departments.txt"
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
        /* 一行太长时丢弃剩余部分，计为一条跳过记录 */
        if (strchr(line, '\n') == NULL && !feof(fp)) {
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

/* 加载全部数据；当前只加载部门 */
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
    return RES_OK;
}

/* 保存全部数据；当前只保存部门 */
int file_save_all(void)
{
    return save_departments();
}
