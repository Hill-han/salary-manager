/*
 * =============================================================================
 * 文件名称 : util.h
 * 所属模块 : 输入/显示工具（Utility）
 * 设计说明 : 所有交互式输入统一使用本模块：先读整行，再去掉首尾空白，最后解析。
 *             读取函数成功返回 1，输入结束（EOF）返回 0。
 *             util_read_line 额外返回 -1，表示输入行超过缓冲区，剩余字符已丢弃。
 * =============================================================================
 */
#ifndef UTIL_H
#define UTIL_H

#define UTIL_LINE_LEN 1024

/* 去掉字符串首尾空白，原地修改，返回新长度；用于文件字段和普通字符串清理。 */
int util_trim(char *s);

/* 读取一整行并去掉首尾空白。成功返回 1，EOF 返回 0，行过长返回 -1。 */
int util_read_line(const char *prompt, char *buf, int size);

/* 读取非空字符串，长度必须小于 size；非法输入会循环提示重输。 */
int util_read_str(const char *prompt, char *buf, int size);

/* 读取 int 范围内的整数；一次性校验完整解析和范围。 */
int util_read_int(const char *prompt, int *v);

/* 读取非负、有限的金额（double）；输出时由调用方保留两位小数。 */
int util_read_money(const char *prompt, double *v);

/* 读取 YYYY-MM-DD 格式的合法日期；日期要求存在于真实日历中。 */
int util_read_date(const char *prompt, char *buf, int size);

/* 判断字符串是否为合法的 YYYY-MM-DD 日期；合法返回 1，否则返回 0。 */
int util_date_valid(const char *s);

#endif
