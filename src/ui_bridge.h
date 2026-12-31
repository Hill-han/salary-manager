#ifndef UI_BRIDGE_H
#define UI_BRIDGE_H

/*
 * [AI原码] 初始接口头文件由 AI 生成，只暴露内核公开接口。
 * [我改] 本人核对接口清单，并用 extern "C" 包裹，避免 C/C++ 链接不一致。
 *
 * 图形界面层只通过本文件访问控制台内核。
 * 内核文件仍按 C 语言编译，因此这里用 extern "C" 保持 C 链接。
 */
#ifdef __cplusplus
extern "C" {
#endif

#include "models.h"
#include "department.h"
#include "employee.h"
#include "salary.h"
#include "stats.h"
#include "fileio.h"
#include "util.h"

#ifdef __cplusplus
}
#endif

#endif
