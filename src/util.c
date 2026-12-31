/*
 * =============================================================================
 * 文件名称 : util.c
 * 所属模块 : 输入/显示工具（Utility）实现
 * 设计说明 : 所有输入统一“先读整行再解析”，避免 scanf 残留换行导致错读；
 *             非法输入在内部循环提示重输，调用方只判断“是否读到 EOF”。
 * =============================================================================
 */
#include "util.h"

#include <ctype.h>
#include <errno.h>
#include <float.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 去掉字符串首尾空白，原地修改；返回新长度。 */
int util_trim(char *s)
{
    int beg = 0;
    int end;
    int len;

    if (s == NULL) {
        return 0;
    }

    len = (int)strlen(s);
    end = len - 1;

    while (beg < len && isspace((unsigned char)s[beg])) {
        beg++;
    }
    while (end >= beg && isspace((unsigned char)s[end])) {
        end--;
    }

    if (end < beg) {
        s[0] = '\0';
        return 0;
    }

    len = end - beg + 1;
    if (beg > 0) {
        memmove(s, s + beg, (size_t)len);
    }
    s[len] = '\0';
    return len;
}

/* 读一行并去空白；成功返回 1，EOF 返回 0，行过长返回 -1。 */
int util_read_line(const char *prompt, char *buf, int size)
{
    int ch;

    if (buf == NULL || size < 2) {
        return 0;
    }

    if (prompt != NULL) {
        printf("%s", prompt);
    }
    fflush(stdout);

    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return 0;
    }

    /* fgets 没读到换行，需要判断是最后一行还是输入过长。 */
    if (strchr(buf, '\n') == NULL) {
        ch = getchar();
        if (ch != '\n' && ch != EOF) {
            while (ch != '\n' && ch != EOF) {
                ch = getchar();
            }
            buf[0] = '\0';
            return -1;
        }
    }

    util_trim(buf);
    return 1;
}

/* 读非空字符串；长度必须小于 size，否则提示重输。 */
int util_read_str(const char *prompt, char *buf, int size)
{
    char tmp[UTIL_LINE_LEN];
    int ret;
    int len;

    if (buf == NULL || size <= 0) {
        return 0;
    }

    for (;;) {
        ret = util_read_line(prompt, tmp, (int)sizeof(tmp));
        if (ret == 0) {
            return 0;
        }
        if (ret < 0) {
            printf("[ 错误 ] 输入过长，请重新输入。\n");
            continue;
        }

        len = (int)strlen(tmp);
        if (len == 0) {
            printf("[ 错误 ] 输入不能为空，请重新输入。\n");
            continue;
        }
        if (len >= size) {
            printf("[ 错误 ] 输入过长（最多 %d 个字符），请重新输入。\n", size - 1);
            continue;
        }

        strcpy(buf, tmp);
        return 1;
    }
}

/* 读整数；成功返回 1，EOF 返回 0。 */
int util_read_int(const char *prompt, int *v)
{
    char tmp[UTIL_LINE_LEN];
    char *end;
    long x;
    int ret;

    if (v == NULL) {
        return 0;
    }

    for (;;) {
        ret = util_read_line(prompt, tmp, (int)sizeof(tmp));
        if (ret == 0) {
            return 0;
        }
        if (ret < 0) {
            printf("[ 错误 ] 输入过长，请重新输入。\n");
            continue;
        }

        errno = 0;
        x = strtol(tmp, &end, 10);
        if (end != tmp && *end == '\0' && errno == 0 &&
            x >= (long)INT_MIN && x <= (long)INT_MAX) {
            *v = (int)x;
            return 1;
        }

        printf("[ 错误 ] 请输入合法的整数，请重新输入。\n");
    }
}

/* 读非负金额；成功返回 1，EOF 返回 0。 */
int util_read_money(const char *prompt, double *v)
{
    char tmp[UTIL_LINE_LEN];
    char *end;
    double x;
    int ret;

    if (v == NULL) {
        return 0;
    }

    for (;;) {
        ret = util_read_line(prompt, tmp, (int)sizeof(tmp));
        if (ret == 0) {
            return 0;
        }
        if (ret < 0) {
            printf("[ 错误 ] 输入过长，请重新输入。\n");
            continue;
        }

        errno = 0;
        x = strtod(tmp, &end);
        if (end != tmp && *end == '\0' && errno == 0 &&
            x >= 0.0 && x <= DBL_MAX) {
            *v = x;
            return 1;
        }

        printf("[ 错误 ] 请输入非负金额（例如 1286.50），请重新输入。\n");
    }
}

/* 判断 YYYY-MM-DD 日期是否真实存在；合法返回 1。 */
int util_date_valid(const char *s)
{
    static const int days[13] = {
        0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    int i;
    int year;
    int month;
    int day;
    int maxDay;

    if (s == NULL || strlen(s) != 10 || s[4] != '-' || s[7] != '-') {
        return 0;
    }

    for (i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (isdigit((unsigned char)s[i]) == 0) {
            return 0;
        }
    }

    year = (s[0] - '0') * 1000 + (s[1] - '0') * 100 +
           (s[2] - '0') * 10 + (s[3] - '0');
    month = (s[5] - '0') * 10 + (s[6] - '0');
    day = (s[8] - '0') * 10 + (s[9] - '0');

    if (year < 1 || month < 1 || month > 12) {
        return 0;
    }

    maxDay = days[month];
    if (month == 2 &&
        ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)) {
        maxDay = 29;
    }

    if (day < 1 || day > maxDay) {
        return 0;
    }

    return 1;
}

/* 读合法日期；成功返回 1，EOF 返回 0。 */
int util_read_date(const char *prompt, char *buf, int size)
{
    char tmp[UTIL_LINE_LEN];
    int ret;
    int len;

    if (buf == NULL || size < 11) {
        return 0;
    }

    for (;;) {
        ret = util_read_line(prompt, tmp, (int)sizeof(tmp));
        if (ret == 0) {
            return 0;
        }
        if (ret < 0) {
            printf("[ 错误 ] 输入过长，请重新输入。\n");
            continue;
        }

        len = (int)strlen(tmp);
        if (len != 10 || util_date_valid(tmp) == 0) {
            printf("[ 错误 ] 日期不合法，请按 YYYY-MM-DD 格式输入，例如 2026-12-01。\n");
            continue;
        }
        if (len >= size) {
            printf("[ 错误 ] 日期缓冲区太小。\n");
            continue;
        }

        strcpy(buf, tmp);
        return 1;
    }
}
