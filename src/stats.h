#ifndef STATS_H
#define STATS_H

#include "models.h"

typedef struct
{
    int totalEmployees;
    int withSalary;
    double compTotal[7];
    double compAvg[7];
    double grossTotal;
    double grossAvg;
    double grossMax;
    double grossMin;
    double netTotal;
    double netAvg;
    double netMax;
    double netMin;
} OverallStats;

typedef struct
{
    char deptId[ID_LEN];
    char deptName[NAME_LEN];
    int totalEmployees;
    int withSalary;
    double grossTotal;
    double grossAvg;
    double grossMax;
    double grossMin;
    double netTotal;
    double netAvg;
    double netMax;
    double netMin;
} DepartmentStat;

typedef struct
{
    int totalEmployees;
    int count[3];
    int lowCount;
    int noSalaryCount;
    double percent[3];
    double uncountedPercent;
} BucketStats;

/* 总体工资统计 */
int stats_overall(OverallStats *out);

/* 分档统计 */
int stats_buckets(BucketStats *out);

/* 指定部门的工资统计 */
int stats_department(int deptIndex, DepartmentStat *out);

#endif
