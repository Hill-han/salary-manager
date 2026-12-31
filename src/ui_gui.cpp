/*
 * 职工工资管理系统 - EasyX 图形界面
 *
 * [AI原码] 窗口、表格、按钮、输入对话框和统计图初稿由 AI 生成。
 * [我改] 本人核对并修改了以下 AI 初稿：分页边界、按钮状态、窗口关闭判断、
 *        统计图除零与说明文字遮挡、InputBox 取消处理和新增后的末页定位。
 *
 * 界面层只调用 ui_bridge.h 中声明的内核接口，
 * 不直接访问部门、职工、工资模块内部的静态数组。
 */
#include <graphics.h>

#include "ui_bridge.h"
#include "ui_gui.h"

#include <errno.h>
#include <float.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIN_W          900
#define WIN_H          600
#define PAGE_SIZE      15
#define ROW_H          24
#define TABLE_LEFT     20
#define TABLE_TOP      78
#define TABLE_WIDTH    860
#define TABLE_HEADER_H 26
#define MAX_MSG        512
#define MAX_RESULT     4096

#define C_BG            RGB(244, 248, 252)
#define C_TITLE         RGB(28, 62, 116)
#define C_TITLE_TEXT    RGB(255, 255, 255)
#define C_TEXT          RGB(28, 40, 56)
#define C_MUTED         RGB(95, 110, 130)
#define C_TABLE_HEAD    RGB(210, 225, 244)
#define C_ROW_ALT       RGB(246, 249, 253)
#define C_SELECT        RGB(255, 241, 190)
#define C_BTN           RGB(39, 98, 171)
#define C_BTN_HOVER     RGB(71, 132, 205)
#define C_BTN_DISABLED  RGB(178, 186, 198)
#define C_TAB           RGB(222, 233, 247)
#define C_OK            RGB(20, 115, 70)
#define C_ERROR         RGB(180, 35, 35)
#define C_LINE          RGB(200, 212, 228)

enum ViewType
{
    VIEW_DEPT = 0,
    VIEW_EMP = 1,
    VIEW_SALARY = 2
};

enum ButtonId
{
    BTN_ADD = 1,
    BTN_MODIFY = 2,
    BTN_QUERY = 3,
    BTN_DELETE = 4,
    BTN_SORT = 5,
    BTN_STATS = 6,
    BTN_EXIT = 7,
    BTN_TAB_DEPT = 10,
    BTN_TAB_EMP = 11,
    BTN_TAB_SALARY = 12,
    BTN_PREV = 20,
    BTN_NEXT = 21
};

struct GuiButton
{
    int x;
    int y;
    int w;
    int h;
    int id;
};

struct Column
{
    const char *title;
    int width;
};

static const char *WINDOW_TITLE =
    "职工工资管理系统 - 202621332083 盛怿涵";

static GuiButton g_tabs[3] = {
    { 20, 40, 100, 28, BTN_TAB_DEPT },
    { 130, 40, 100, 28, BTN_TAB_EMP },
    { 240, 40, 100, 28, BTN_TAB_SALARY }
};

static GuiButton g_nav[2] = {
    { 700, 40, 85, 28, BTN_PREV },
    { 795, 40, 85, 28, BTN_NEXT }
};

static GuiButton g_actions[7] = {
    { 20, 478, 112, 36, BTN_ADD },
    { 142, 478, 112, 36, BTN_MODIFY },
    { 264, 478, 112, 36, BTN_QUERY },
    { 386, 478, 112, 36, BTN_DELETE },
    { 508, 478, 112, 36, BTN_SORT },
    { 630, 478, 112, 36, BTN_STATS },
    { 752, 478, 112, 36, BTN_EXIT }
};

static const Column DEPT_COLS[] = {
    { "编号", 140 },
    { "名称", 180 },
    { "地点", 280 },
    { "电话", 260 }
};

static const Column EMP_COLS[] = {
    { "编号", 80 },
    { "姓名", 100 },
    { "部门", 100 },
    { "电话", 130 },
    { "住址", 230 },
    { "身份证号", 220 }
};

static const Column SALARY_COLS[] = {
    { "序号", 80 },
    { "职工", 75 },
    { "基本", 65 },
    { "职务", 65 },
    { "津贴", 65 },
    { "医疗", 65 },
    { "奖金", 65 },
    { "公积金", 65 },
    { "其他", 70 },
    { "应发", 75 },
    { "实发", 75 },
    { "日期", 95 }
};

static int g_view = VIEW_SALARY;
static int g_page = 0;
static int g_selected = -1;
static int g_statsMode = 0;
static int g_running = 1;
static int g_mouseX = -1;
static int g_mouseY = -1;
static char g_status[MAX_MSG] = "就绪";
static COLORREF g_statusColor = C_TEXT;
static LoadReport g_report;
static int g_loadOk = 0;

/* ---------- 基础辅助函数 ---------- */

static void set_status(const char *text, COLORREF color)
{
    strncpy(g_status, text, sizeof(g_status) - 1);
    g_status[sizeof(g_status) - 1] = '\0';
    g_statusColor = color;
}

static void append_text(char *dst, int size, const char *src)
{
    int len;

    len = (int)strlen(dst);
    if (len + (int)strlen(src) + 1 >= size) {
        return;
    }
    strcat(dst, src);
}

static int current_count(void)
{
    if (g_view == VIEW_DEPT) {
        return dept_count();
    }
    if (g_view == VIEW_EMP) {
        return emp_count();
    }
    return salary_count();
}

static int current_pages(void)
{
    int total;
    int pages;

    total = current_count();
    pages = (total + PAGE_SIZE - 1) / PAGE_SIZE;
    if (pages < 1) {
        pages = 1;
    }
    return pages;
}

static const char *current_view_name(void)
{
    if (g_view == VIEW_DEPT) {
        return "部门表";
    }
    if (g_view == VIEW_EMP) {
        return "职工表";
    }
    return "工资表";
}

/* [我改] 删除记录后重新限制当前页，防止页码超过新的总页数。 */
static void clamp_page(void)
{
    int pages;

    pages = current_pages();
    if (g_page < 0) {
        g_page = 0;
    }
    if (g_page >= pages) {
        g_page = pages - 1;
    }
}

static const Column *current_columns(int *count)
{
    if (g_view == VIEW_DEPT) {
        *count = (int)(sizeof(DEPT_COLS) / sizeof(DEPT_COLS[0]));
        return DEPT_COLS;
    }
    if (g_view == VIEW_EMP) {
        *count = (int)(sizeof(EMP_COLS) / sizeof(EMP_COLS[0]));
        return EMP_COLS;
    }
    *count = (int)(sizeof(SALARY_COLS) / sizeof(SALARY_COLS[0]));
    return SALARY_COLS;
}

static int get_row_cells(int view, int index, char cells[12][256])
{
    Department d;
    Employee e;
    SalaryRecord s;
    double firstThree;
    double gross;
    double net;

    if (view == VIEW_DEPT) {
        if (dept_get(index, &d) != RES_OK) {
            return 0;
        }
        sprintf(cells[0], "%s", d.deptId);
        sprintf(cells[1], "%s", d.name);
        sprintf(cells[2], "%s", d.location);
        sprintf(cells[3], "%s", d.phone);
        return 1;
    }

    if (view == VIEW_EMP) {
        if (emp_get(index, &e) != RES_OK) {
            return 0;
        }
        sprintf(cells[0], "%s", e.empId);
        sprintf(cells[1], "%s", e.name);
        sprintf(cells[2], "%s", e.deptName);
        sprintf(cells[3], "%s", e.phone);
        sprintf(cells[4], "%s", e.address);
        sprintf(cells[5], "%s", e.idCard);
        return 1;
    }

    if (salary_get(index, &s) != RES_OK) {
        return 0;
    }
    salary_calc(&s, &firstThree, &gross, &net);
    sprintf(cells[0], "%s", s.recordId);
    sprintf(cells[1], "%s", s.empId);
    sprintf(cells[2], "%.2f", s.basePay);
    sprintf(cells[3], "%.2f", s.dutyPay);
    sprintf(cells[4], "%.2f", s.allowance);
    sprintf(cells[5], "%.2f", s.medicalInsurance);
    sprintf(cells[6], "%.2f", s.bonus);
    sprintf(cells[7], "%.2f", s.housingFund);
    sprintf(cells[8], "%.2f", s.otherDeduction);
    sprintf(cells[9], "%.2f", gross);
    sprintf(cells[10], "%.2f", net);
    sprintf(cells[11], "%s", s.issueDate);
    return 1;
}

/* ---------- 对话框输入 ---------- */

/* [AI原码] InputBox 读取初稿；[我改] 用户取消时返回失败，调用者立即中止后续输入。 */
static int gui_input(const char *prompt, const char *title,
                     char *buf, int size, const char *def)
{
    int ok;

    FlushBatchDraw();
    ok = InputBox(buf, size, prompt, title, def, 0, 0, false) ? 1 : 0;
    if (ok == 0) {
        set_status("已取消输入。", C_MUTED);
        return 0;
    }
    util_trim(buf);
    return 1;
}

static int gui_read_int(const char *prompt, const char *title,
                        int *value, int defValue)
{
    char buf[64];
    char def[32];
    char *end;
    long x;

    sprintf(def, "%d", defValue);
    if (gui_input(prompt, title, buf, (int)sizeof(buf), def) == 0) {
        return 0;
    }

    errno = 0;
    x = strtol(buf, &end, 10);
    if (end == buf || *end != '\0' || errno == ERANGE ||
        x < (long)INT_MIN || x > (long)INT_MAX) {
        set_status("请输入正确的整数。", C_ERROR);
        return 0;
    }

    *value = (int)x;
    return 1;
}

static int gui_read_money(const char *prompt, const char *title,
                          double *value, double defValue)
{
    char buf[64];
    char def[32];
    char *end;
    double x;

    sprintf(def, "%.2f", defValue);
    if (gui_input(prompt, title, buf, (int)sizeof(buf), def) == 0) {
        return 0;
    }

    errno = 0;
    x = strtod(buf, &end);
    if (end == buf || *end != '\0' || errno == ERANGE) {
        set_status("金额格式不正确。", C_ERROR);
        return 0;
    }
    if ((x >= 0.0 && x <= DBL_MAX) == 0) {
        set_status("金额必须是非负的有限数字。", C_ERROR);
        return 0;
    }

    *value = x;
    return 1;
}

static int gui_read_date(const char *prompt, const char *title,
                         char *buf, int size, const char *def)
{
    if (gui_input(prompt, title, buf, size, def) == 0) {
        return 0;
    }
    if (util_date_valid(buf) == 0) {
        set_status("日期不合法，格式应为 YYYY-MM-DD。", C_ERROR);
        return 0;
    }
    return 1;
}

static int save_changes(const char *successText)
{
    if (file_save_all() == RES_OK) {
        set_status(successText, C_OK);
        return 1;
    }
    set_status("数据已更新，但保存文件失败。", C_ERROR);
    return 0;
}

/* [我改] 新增后自动定位到最后一页并选中新记录。 */
static void set_page_for_new_record(void)
{
    int total;
    int pages;

    total = current_count();
    pages = current_pages();
    if (pages < 1) {
        pages = 1;
    }
    g_page = pages - 1;
    g_selected = total - 1;
    g_statsMode = 0;
}

/* ---------- 按钮绘制和命中 ---------- */

static const char *button_label(int id)
{
    if (id == BTN_ADD) {
        return "录入";
    }
    if (id == BTN_MODIFY) {
        return "修改";
    }
    if (id == BTN_QUERY) {
        return "查询";
    }
    if (id == BTN_DELETE) {
        return "删除";
    }
    if (id == BTN_SORT) {
        return "排序";
    }
    if (id == BTN_STATS) {
        if (g_statsMode) {
            return "返回";
        }
        return "统计";
    }
    if (id == BTN_EXIT) {
        return "保存退出";
    }
    if (id == BTN_TAB_DEPT) {
        return "部门表";
    }
    if (id == BTN_TAB_EMP) {
        return "职工表";
    }
    if (id == BTN_TAB_SALARY) {
        return "工资表";
    }
    if (id == BTN_PREV) {
        return "上一页";
    }
    if (id == BTN_NEXT) {
        return "下一页";
    }
    return "";
}

static int button_enabled(const GuiButton *b)
{
    if (g_statsMode) {
        if (b->id == BTN_STATS || b->id == BTN_EXIT) {
            return 1;
        }
        if (b->id == BTN_TAB_DEPT ||
            b->id == BTN_TAB_EMP ||
            b->id == BTN_TAB_SALARY) {
            return 1;
        }
        return 0;
    }

    if (b->id == BTN_PREV) {
        if (g_page > 0) {
            return 1;
        }
        return 0;
    }
    if (b->id == BTN_NEXT) {
        if (g_page + 1 < current_pages()) {
            return 1;
        }
        return 0;
    }
    return 1;
}

static int point_in_button(const GuiButton *b, int x, int y)
{
    if (x >= b->x && x < b->x + b->w &&
        y >= b->y && y < b->y + b->h) {
        return 1;
    }
    return 0;
}

static int button_is_active_tab(int id)
{
    if (id == BTN_TAB_DEPT && g_view == VIEW_DEPT) {
        return 1;
    }
    if (id == BTN_TAB_EMP && g_view == VIEW_EMP) {
        return 1;
    }
    if (id == BTN_TAB_SALARY && g_view == VIEW_SALARY) {
        return 1;
    }
    return 0;
}

static void draw_button(const GuiButton *b, int isTab)
{
    const char *label;
    int enabled;
    int hover;
    int tw;
    int th;
    COLORREF fill;
    COLORREF text;

    label = button_label(b->id);
    enabled = button_enabled(b);
    hover = point_in_button(b, g_mouseX, g_mouseY);

    if (enabled == 0) {
        fill = C_BTN_DISABLED;
        text = RGB(245, 245, 245);
    } else if (isTab) {
        if (button_is_active_tab(b->id)) {
            fill = hover ? C_BTN_HOVER : C_BTN;
            text = C_TITLE_TEXT;
        } else {
            fill = hover ? RGB(196, 216, 240) : C_TAB;
            text = C_TITLE;
        }
    } else {
        fill = hover ? C_BTN_HOVER : C_BTN;
        text = C_TITLE_TEXT;
    }

    setlinecolor(fill);
    setfillcolor(fill);
    fillroundrect(b->x, b->y, b->x + b->w, b->y + b->h, 8, 8);
    setbkmode(TRANSPARENT);
    settextstyle(16, 0, "宋体");
    settextcolor(text);
    tw = textwidth(label);
    th = textheight(label);
    outtextxy(b->x + (b->w - tw) / 2, b->y + (b->h - th) / 2, label);
}

/* ---------- 绘制主窗口 ---------- */

static void draw_title_bar(void)
{
    setfillcolor(C_TITLE);
    solidrectangle(0, 0, WIN_W, 34);
    setbkmode(TRANSPARENT);
    settextstyle(22, 0, "黑体");
    settextcolor(C_TITLE_TEXT);
    outtextxy(18, 6, WINDOW_TITLE);
}

static void draw_tabs_and_nav(void)
{
    int i;
    int pages;
    int total;
    char info[128];

    setbkmode(TRANSPARENT);
    settextstyle(16, 0, "宋体");
    settextcolor(C_TEXT);

    for (i = 0; i < 3; i++) {
        draw_button(&g_tabs[i], 1);
    }
    for (i = 0; i < 2; i++) {
        draw_button(&g_nav[i], 0);
    }

    if (g_statsMode) {
        sprintf(info, "工资分档统计视图");
    } else {
        pages = current_pages();
        total = current_count();
        sprintf(info, "第 %d/%d 页，共 %d 条", g_page + 1, pages, total);
    }
    settextstyle(16, 0, "宋体");
    settextcolor(C_TEXT);
    outtextxy(380, 48, info);
}

static void draw_status_bar(void)
{
    RECT r;

    setlinecolor(C_LINE);
    setfillcolor(RGB(232, 238, 247));
    fillrectangle(0, 526, WIN_W, 592);
    setbkmode(TRANSPARENT);
    settextstyle(16, 0, "宋体");
    settextcolor(g_statusColor);
    r.left = 18;
    r.top = 532;
    r.right = WIN_W - 18;
    r.bottom = 586;
    drawtext(g_status, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
}

static void draw_table(void)
{
    int colsCount;
    const Column *cols;
    int i;
    int row;
    int index;
    int x;
    int total;
    int start;
    char cells[12][256];
    RECT r;

    cols = current_columns(&colsCount);
    total = current_count();
    start = g_page * PAGE_SIZE;
    clamp_page();
    start = g_page * PAGE_SIZE;

    setfillcolor(WHITE);
    solidrectangle(TABLE_LEFT, TABLE_TOP, TABLE_LEFT + TABLE_WIDTH,
                   TABLE_TOP + TABLE_HEADER_H + PAGE_SIZE * ROW_H);
    setlinecolor(C_LINE);
    rectangle(TABLE_LEFT, TABLE_TOP, TABLE_LEFT + TABLE_WIDTH,
              TABLE_TOP + TABLE_HEADER_H + PAGE_SIZE * ROW_H);

    setfillcolor(C_TABLE_HEAD);
    solidrectangle(TABLE_LEFT, TABLE_TOP, TABLE_LEFT + TABLE_WIDTH,
                   TABLE_TOP + TABLE_HEADER_H);

    setbkmode(TRANSPARENT);
    settextstyle(17, 0, "宋体");
    settextcolor(C_TITLE);

    x = TABLE_LEFT;
    for (i = 0; i < colsCount; i++) {
        r.left = x + 4;
        r.top = TABLE_TOP;
        r.right = x + cols[i].width - 2;
        r.bottom = TABLE_TOP + TABLE_HEADER_H;
        drawtext(cols[i].title, &r,
                 DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        x += cols[i].width;
    }

    settextstyle(16, 0, "宋体");
    settextcolor(C_TEXT);

    for (row = 0; row < PAGE_SIZE; row++) {
        index = start + row;
        if (index >= total) {
            break;
        }

        if (index == g_selected) {
            setfillcolor(C_SELECT);
        } else if (row % 2 == 0) {
            setfillcolor(WHITE);
        } else {
            setfillcolor(C_ROW_ALT);
        }
        solidrectangle(TABLE_LEFT + 1, TABLE_TOP + TABLE_HEADER_H + row * ROW_H + 1,
                       TABLE_LEFT + TABLE_WIDTH - 1,
                       TABLE_TOP + TABLE_HEADER_H + (row + 1) * ROW_H);

        if (get_row_cells(g_view, index, cells) == 0) {
            continue;
        }

        x = TABLE_LEFT;
        for (i = 0; i < colsCount; i++) {
            r.left = x + 4;
            r.top = TABLE_TOP + TABLE_HEADER_H + row * ROW_H;
            r.right = x + cols[i].width - 2;
            r.bottom = r.top + ROW_H;
            drawtext(cells[i], &r,
                     DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            x += cols[i].width;
        }
    }

    setlinecolor(C_LINE);
    for (row = 0; row <= PAGE_SIZE; row++) {
        line(TABLE_LEFT, TABLE_TOP + TABLE_HEADER_H + row * ROW_H,
             TABLE_LEFT + TABLE_WIDTH,
             TABLE_TOP + TABLE_HEADER_H + row * ROW_H);
    }

    x = TABLE_LEFT;
    for (i = 0; i <= colsCount; i++) {
        line(x, TABLE_TOP, x, TABLE_TOP + TABLE_HEADER_H + PAGE_SIZE * ROW_H);
        if (i < colsCount) {
            x += cols[i].width;
        }
    }

    if (total == 0) {
        settextstyle(20, 0, "宋体");
        settextcolor(C_MUTED);
        r.left = TABLE_LEFT;
        r.top = TABLE_TOP + TABLE_HEADER_H;
        r.right = TABLE_LEFT + TABLE_WIDTH;
        r.bottom = TABLE_TOP + TABLE_HEADER_H + 80;
        drawtext("暂无记录", &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
}

/* ---------- 统计图 ---------- */

/* [AI原码] 统计柱状图初稿；[我改] maxValue 初始化为 1 防止除零，并删除压住按钮的说明文字。 */
static void draw_stats_view(void)
{
    BucketStats b;
    OverallStats o;
    int values[4];
    const char *labels[4];
    double percents[4];
    int maxValue;
    int i;
    int x;
    int y;
    int barW;
    int barH;
    int maxBarH;
    char buf[256];
    RECT r;

    if (stats_buckets(&b) != RES_OK || stats_overall(&o) != RES_OK) {
        return;
    }

    setfillcolor(WHITE);
    solidrectangle(TABLE_LEFT, TABLE_TOP, TABLE_LEFT + TABLE_WIDTH,
                   TABLE_TOP + TABLE_HEADER_H + PAGE_SIZE * ROW_H);
    setlinecolor(C_LINE);
    rectangle(TABLE_LEFT, TABLE_TOP, TABLE_LEFT + TABLE_WIDTH,
              TABLE_TOP + TABLE_HEADER_H + PAGE_SIZE * ROW_H);

    setbkmode(TRANSPARENT);
    settextstyle(22, 0, "黑体");
    settextcolor(C_TITLE);
    outtextxy(TABLE_LEFT + 20, TABLE_TOP + 14, "工资分档统计（每名职工取最新记录）");

    if (b.totalEmployees == 0) {
        settextstyle(20, 0, "宋体");
        settextcolor(C_MUTED);
        r.left = TABLE_LEFT;
        r.top = TABLE_TOP + 80;
        r.right = TABLE_LEFT + TABLE_WIDTH;
        r.bottom = TABLE_TOP + 140;
        drawtext("暂无职工数据", &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        return;
    }

    sprintf(buf, "职工总人数：%d    有工资记录人数：%d    平均应发：%.2f    平均实发：%.2f",
            o.totalEmployees, o.withSalary, o.grossAvg, o.netAvg);
    settextstyle(17, 0, "宋体");
    settextcolor(C_TEXT);
    outtextxy(TABLE_LEFT + 20, TABLE_TOP + 54, buf);

    values[0] = b.count[0];
    values[1] = b.count[1];
    values[2] = b.count[2];
    values[3] = b.lowCount + b.noSalaryCount;
    labels[0] = "高档 >3000";
    labels[1] = "中档 2000~3000";
    labels[2] = "低档 1000~2000";
    labels[3] = "未纳入";
    percents[0] = b.percent[0];
    percents[1] = b.percent[1];
    percents[2] = b.percent[2];
    percents[3] = b.uncountedPercent;

    maxValue = 1; /* [我改] 无数据时也不能除以 0 */
    for (i = 0; i < 4; i++) {
        if (values[i] > maxValue) {
            maxValue = values[i];
        }
    }

    barW = 100;
    barH = 0;
    maxBarH = 200;
    x = 95;
    y = 425;

    setlinecolor(C_LINE);
    line(70, y, 830, y);
    line(70, y - maxBarH, 70, y);

    for (i = 0; i < 4; i++) {
        barH = values[i] * maxBarH / maxValue;
        if (i == 0) {
            setfillcolor(RGB(196, 70, 70));
        } else if (i == 1) {
            setfillcolor(RGB(230, 155, 50));
        } else if (i == 2) {
            setfillcolor(RGB(58, 132, 96));
        } else {
            setfillcolor(RGB(130, 140, 155));
        }
        setlinecolor(RGB(255, 255, 255));
        if (barH > 0) {
            solidrectangle(x, y - barH, x + barW, y);
        }

        sprintf(buf, "%d 人", values[i]);
        settextstyle(17, 0, "宋体");
        settextcolor(C_TEXT);
        outtextxy(x + 14, y - barH - 24, buf);

        settextstyle(16, 0, "宋体");
        outtextxy(x - 2, y + 10, labels[i]);
        sprintf(buf, "%.2f%%", percents[i]);
        outtextxy(x + 14, y + 32, buf);

        x += barW + 80;
    }


}

/* ---------- 录入、修改 ---------- */

static int add_department_dialog(void)
{
    Department d;
    int ret;

    memset(&d, 0, sizeof(d));
    if (gui_input("部门编号：", "录入部门", d.deptId, ID_LEN, "") == 0) {
        return 0;
    }
    if (gui_input("部门名称：", "录入部门", d.name, NAME_LEN, "") == 0) {
        return 0;
    }
    if (gui_input("部门地点：", "录入部门", d.location, LOCATION_LEN, "") == 0) {
        return 0;
    }
    if (gui_input("联系电话：", "录入部门", d.phone, PHONE_LEN, "") == 0) {
        return 0;
    }

    ret = dept_add(&d);
    if (ret == RES_OK) {
        set_page_for_new_record();
        save_changes("部门新增成功。");
        return 1;
    }
    if (ret == RES_DUPLICATE) {
        set_status("新增失败：部门编号或名称已存在。", C_ERROR);
    } else if (ret == RES_NO_MEMORY) {
        set_status("新增失败：部门数量已达上限。", C_ERROR);
    } else {
        set_status("新增失败：输入数据不合法。", C_ERROR);
    }
    return 0;
}

static int add_employee_dialog(void)
{
    Employee e;
    int ret;

    memset(&e, 0, sizeof(e));
    if (gui_input("职工编号：", "录入职工", e.empId, ID_LEN, "") == 0) {
        return 0;
    }
    if (gui_input("身份证号：", "录入职工", e.idCard, IDCARD_LEN, "") == 0) {
        return 0;
    }
    if (gui_input("姓名：", "录入职工", e.name, NAME_LEN, "") == 0) {
        return 0;
    }
    if (gui_input("住址：", "录入职工", e.address, ADDRESS_LEN, "") == 0) {
        return 0;
    }
    if (gui_input("联系电话：", "录入职工", e.phone, PHONE_LEN, "") == 0) {
        return 0;
    }
    if (gui_input("所属部门名称：", "录入职工", e.deptName, NAME_LEN, "") == 0) {
        return 0;
    }

    ret = emp_add(&e);
    if (ret == RES_OK) {
        set_page_for_new_record();
        save_changes("职工新增成功。");
        return 1;
    }
    if (ret == RES_DUPLICATE) {
        set_status("新增失败：职工编号或身份证号已存在。", C_ERROR);
    } else if (ret == RES_NOT_FOUND) {
        set_status("新增失败：所属部门不存在。", C_ERROR);
    } else if (ret == RES_NO_MEMORY) {
        set_status("新增失败：内存不足。", C_ERROR);
    } else {
        set_status("新增失败：输入数据不合法。", C_ERROR);
    }
    return 0;
}

static int add_salary_dialog(void)
{
    SalaryRecord s;
    int ret;

    memset(&s, 0, sizeof(s));
    if (gui_input("职工编号：", "录入工资", s.empId, ID_LEN, "") == 0) {
        return 0;
    }
    if (gui_read_money("基本工资：", "录入工资", &s.basePay, 0.0) == 0) {
        return 0;
    }
    if (gui_read_money("职务工资：", "录入工资", &s.dutyPay, 0.0) == 0) {
        return 0;
    }
    if (gui_read_money("津贴：", "录入工资", &s.allowance, 0.0) == 0) {
        return 0;
    }
    if (gui_read_money("医疗保险：", "录入工资", &s.medicalInsurance, 0.0) == 0) {
        return 0;
    }
    if (gui_read_money("奖金：", "录入工资", &s.bonus, 0.0) == 0) {
        return 0;
    }
    if (gui_read_money("公积金：", "录入工资", &s.housingFund, 0.0) == 0) {
        return 0;
    }
    if (gui_read_money("其他扣除项：", "录入工资", &s.otherDeduction, 0.0) == 0) {
        return 0;
    }
    if (gui_read_date("发放日期（YYYY-MM-DD）：", "录入工资",
                      s.issueDate, DATE_LEN, "2026-12-31") == 0) {
        return 0;
    }

    ret = salary_add(&s);
    if (ret == RES_OK) {
        char msg[128];
        sprintf(msg, "工资记录新增成功，序号：%s。", s.recordId);
        set_page_for_new_record();
        save_changes(msg);
        return 1;
    }
    if (ret == RES_NOT_FOUND) {
        set_status("新增失败：职工编号不存在。", C_ERROR);
    } else if (ret == RES_DUPLICATE) {
        set_status("新增失败：工资记录序号重复。", C_ERROR);
    } else if (ret == RES_NO_MEMORY) {
        set_status("新增失败：内存不足。", C_ERROR);
    } else {
        set_status("新增失败：金额或日期不合法。", C_ERROR);
    }
    return 0;
}

static void add_current(void)
{
    if (g_view == VIEW_DEPT) {
        add_department_dialog();
    } else if (g_view == VIEW_EMP) {
        add_employee_dialog();
    } else {
        add_salary_dialog();
    }
}

static void modify_department_dialog(void)
{
    Department oldDept;
    Department updated;
    char id[ID_LEN];
    char prompt[128];

    if (g_selected < 0 || dept_get(g_selected, &oldDept) != RES_OK) {
        set_status("请先单击选中要修改的部门。", C_ERROR);
        return;
    }

    strcpy(id, oldDept.deptId);
    strcpy(updated.deptId, oldDept.deptId);
    sprintf(prompt, "部门名称（原：%s）：", oldDept.name);
    if (gui_input(prompt, "修改部门", updated.name, NAME_LEN, oldDept.name) == 0) {
        return;
    }
    sprintf(prompt, "部门地点（原：%s）：", oldDept.location);
    if (gui_input(prompt, "修改部门", updated.location, LOCATION_LEN,
                  oldDept.location) == 0) {
        return;
    }
    sprintf(prompt, "联系电话（原：%s）：", oldDept.phone);
    if (gui_input(prompt, "修改部门", updated.phone, PHONE_LEN,
                  oldDept.phone) == 0) {
        return;
    }

    if (dept_update(id, &updated) == RES_OK) {
        save_changes("部门修改成功。");
    } else {
        set_status("部门修改失败：名称重复或输入不合法。", C_ERROR);
    }
}

static void modify_employee_dialog(void)
{
    Employee oldEmp;
    Employee updated;
    char id[ID_LEN];
    char prompt[160];

    if (g_selected < 0 || emp_get(g_selected, &oldEmp) != RES_OK) {
        set_status("请先单击选中要修改的职工。", C_ERROR);
        return;
    }

    strcpy(id, oldEmp.empId);
    strcpy(updated.empId, oldEmp.empId);
    sprintf(prompt, "身份证号（原：%s）：", oldEmp.idCard);
    if (gui_input(prompt, "修改职工", updated.idCard, IDCARD_LEN,
                  oldEmp.idCard) == 0) {
        return;
    }
    sprintf(prompt, "姓名（原：%s）：", oldEmp.name);
    if (gui_input(prompt, "修改职工", updated.name, NAME_LEN,
                  oldEmp.name) == 0) {
        return;
    }
    sprintf(prompt, "住址（原：%s）：", oldEmp.address);
    if (gui_input(prompt, "修改职工", updated.address, ADDRESS_LEN,
                  oldEmp.address) == 0) {
        return;
    }
    sprintf(prompt, "联系电话（原：%s）：", oldEmp.phone);
    if (gui_input(prompt, "修改职工", updated.phone, PHONE_LEN,
                  oldEmp.phone) == 0) {
        return;
    }
    sprintf(prompt, "所属部门（原：%s）：", oldEmp.deptName);
    if (gui_input(prompt, "修改职工", updated.deptName, NAME_LEN,
                  oldEmp.deptName) == 0) {
        return;
    }

    if (emp_update(id, &updated) == RES_OK) {
        save_changes("职工修改成功。");
    } else {
        set_status("职工修改失败：部门不存在、身份证号重复或输入不合法。", C_ERROR);
    }
}

static void modify_salary_dialog(void)
{
    SalaryRecord oldSalary;
    SalaryRecord updated;
    char id[ID_LEN];
    char prompt[128];
    double firstThree;
    double gross;
    double net;

    if (g_selected < 0 || salary_get(g_selected, &oldSalary) != RES_OK) {
        set_status("请先单击选中要修改的工资记录。", C_ERROR);
        return;
    }

    strcpy(id, oldSalary.recordId);
    sprintf(prompt, "职工编号（原：%s）：", oldSalary.empId);
    if (gui_input(prompt, "修改工资", updated.empId, ID_LEN,
                  oldSalary.empId) == 0) {
        return;
    }
    if (gui_read_money("基本工资：", "修改工资",
                       &updated.basePay, oldSalary.basePay) == 0) {
        return;
    }
    if (gui_read_money("职务工资：", "修改工资",
                       &updated.dutyPay, oldSalary.dutyPay) == 0) {
        return;
    }
    if (gui_read_money("津贴：", "修改工资",
                       &updated.allowance, oldSalary.allowance) == 0) {
        return;
    }
    if (gui_read_money("医疗保险：", "修改工资",
                       &updated.medicalInsurance, oldSalary.medicalInsurance) == 0) {
        return;
    }
    if (gui_read_money("奖金：", "修改工资",
                       &updated.bonus, oldSalary.bonus) == 0) {
        return;
    }
    if (gui_read_money("公积金：", "修改工资",
                       &updated.housingFund, oldSalary.housingFund) == 0) {
        return;
    }
    if (gui_read_money("其他扣除项：", "修改工资",
                       &updated.otherDeduction, oldSalary.otherDeduction) == 0) {
        return;
    }
    if (gui_read_date("发放日期（YYYY-MM-DD）：", "修改工资",
                      updated.issueDate, DATE_LEN, oldSalary.issueDate) == 0) {
        return;
    }
    strcpy(updated.recordId, oldSalary.recordId);
    salary_calc(&updated, &firstThree, &gross, &net);

    if (salary_update(id, &updated) == RES_OK) {
        save_changes("工资记录修改成功。");
    } else {
        set_status("工资记录修改失败：职工不存在或数据不合法。", C_ERROR);
    }
}

static void modify_current(void)
{
    if (g_view == VIEW_DEPT) {
        modify_department_dialog();
    } else if (g_view == VIEW_EMP) {
        modify_employee_dialog();
    } else {
        modify_salary_dialog();
    }
}

/* ---------- 查询 ---------- */

static void show_query_result(const char *text)
{
    MessageBoxA(GetHWnd(), text, "查询结果",
                MB_OK | MB_ICONINFORMATION);
}

static void query_department(void)
{
    char keyword[NAME_LEN];
    char result[MAX_RESULT];
    Department d;

    if (gui_input("请输入部门编号或名称：", "查询部门",
                  keyword, sizeof(keyword), "") == 0) {
        return;
    }
    result[0] = '\0';

    if (dept_find(keyword, &d) == RES_OK ||
        dept_find_by_name(keyword, &d) == RES_OK) {
        sprintf(result, "部门编号：%s\n部门名称：%s\n部门地点：%s\n联系电话：%s",
                d.deptId, d.name, d.location, d.phone);
        show_query_result(result);
    } else {
        show_query_result("未找到该部门。");
    }
}

static void query_employee(void)
{
    char keyword[NAME_LEN];
    char result[MAX_RESULT];
    Employee e;
    int i;
    int n;
    int found;
    char line[512];

    if (gui_input("请输入职工编号或姓名片段：", "查询职工",
                  keyword, sizeof(keyword), "") == 0) {
        return;
    }
    result[0] = '\0';
    found = 0;

    if (emp_find(keyword, &e) == RES_OK) {
        sprintf(result,
                "职工编号：%s\n姓名：%s\n所属部门：%s\n联系电话：%s\n"
                "身份证号：%s\n住址：%s",
                e.empId, e.name, e.deptName, e.phone, e.idCard, e.address);
        show_query_result(result);
        return;
    }

    n = emp_count();
    for (i = 0; i < n; i++) {
        if (emp_get(i, &e) != RES_OK) {
            continue;
        }
        if (strstr(e.name, keyword) == NULL) {
            continue;
        }
        sprintf(line,
                "职工编号：%s  姓名：%s  部门：%s\n"
                "电话：%s  身份证号：%s  住址：%s\n\n",
                e.empId, e.name, e.deptName, e.phone, e.idCard, e.address);
        append_text(result, sizeof(result), line);
        found = 1;
    }

    if (found) {
        show_query_result(result);
    } else {
        show_query_result("未找到该职工。");
    }
}

static void query_salary(void)
{
    char keyword[NAME_LEN];
    char result[MAX_RESULT];
    SalaryRecord s;
    char line[512];
    double firstThree;
    double gross;
    double net;
    int i;
    int n;
    int found;

    if (gui_input("请输入工资记录序号或职工编号：", "查询工资",
                  keyword, sizeof(keyword), "") == 0) {
        return;
    }
    result[0] = '\0';
    found = 0;

    if (salary_find(keyword, &s) == RES_OK) {
        salary_calc(&s, &firstThree, &gross, &net);
        sprintf(result,
                "工资序号：%s\n职工编号：%s\n前三项：%.2f\n应发：%.2f\n实发：%.2f\n"
                "发放日期：%s",
                s.recordId, s.empId, firstThree, gross, net, s.issueDate);
        show_query_result(result);
        return;
    }

    n = salary_count();
    for (i = 0; i < n; i++) {
        if (salary_get(i, &s) != RES_OK) {
            continue;
        }
        if (strcmp(s.empId, keyword) != 0) {
            continue;
        }
        salary_calc(&s, &firstThree, &gross, &net);
        sprintf(line,
                "序号：%s  日期：%s  前三项：%.2f  应发：%.2f  实发：%.2f\n",
                s.recordId, s.issueDate, firstThree, gross, net);
        append_text(result, sizeof(result), line);
        found = 1;
    }

    if (found) {
        show_query_result(result);
    } else {
        show_query_result("未找到该工资记录或该职工暂无工资记录。");
    }
}

static void query_current(void)
{
    if (g_view == VIEW_DEPT) {
        query_department();
    } else if (g_view == VIEW_EMP) {
        query_employee();
    } else {
        query_salary();
    }
}

/* ---------- 删除 ---------- */

static void delete_current(void)
{
    Department d;
    Employee e;
    SalaryRecord s;
    char message[256];
    char id[ID_LEN];
    int ret;

    if (g_selected < 0) {
        set_status("请先单击选中要删除的记录。", C_ERROR);
        return;
    }

    if (g_view == VIEW_DEPT) {
        if (dept_get(g_selected, &d) != RES_OK) {
            return;
        }
        sprintf(message, "确定删除部门 %s（%s）吗？", d.deptId, d.name);
        if (MessageBoxA(GetHWnd(), message, "确认删除",
                        MB_YESNO | MB_ICONQUESTION) != IDYES) {
            set_status("已取消删除。", C_MUTED);
            return;
        }
        ret = dept_delete(d.deptId);
        if (ret == RES_OK) {
            g_selected = -1;
            clamp_page();
            save_changes("部门删除成功。");
        } else if (ret == RES_RELATED) {
            set_status("删除失败：该部门还有职工。", C_ERROR);
        } else {
            set_status("删除失败。", C_ERROR);
        }
        return;
    }

    if (g_view == VIEW_EMP) {
        if (emp_get(g_selected, &e) != RES_OK) {
            return;
        }
        sprintf(message, "确定删除职工 %s（%s）吗？", e.empId, e.name);
        if (MessageBoxA(GetHWnd(), message, "确认删除",
                        MB_YESNO | MB_ICONQUESTION) != IDYES) {
            set_status("已取消删除。", C_MUTED);
            return;
        }
        ret = emp_delete(e.empId);
        if (ret == RES_OK) {
            g_selected = -1;
            clamp_page();
            save_changes("职工删除成功。");
        } else if (ret == RES_RELATED) {
            set_status("删除失败：该职工还有工资记录。", C_ERROR);
        } else {
            set_status("删除失败。", C_ERROR);
        }
        return;
    }

    if (salary_get(g_selected, &s) != RES_OK) {
        return;
    }
    sprintf(message, "确定删除工资记录 %s 吗？", s.recordId);
    if (MessageBoxA(GetHWnd(), message, "确认删除",
                    MB_YESNO | MB_ICONQUESTION) != IDYES) {
        set_status("已取消删除。", C_MUTED);
        return;
    }
    strcpy(id, s.recordId);
    ret = salary_delete(id);
    if (ret == RES_OK) {
        g_selected = -1;
        clamp_page();
        save_changes("工资记录删除成功。");
    } else {
        set_status("工资记录删除失败。", C_ERROR);
    }
}

/* ---------- 排序 ---------- */

static void sort_current(void)
{
    int key;
    int desc;
    const char *keyPrompt;
    int maxKey;
    int ret;

    if (g_view == VIEW_DEPT) {
        keyPrompt = "排序字段（0=编号，1=名称）：";
        maxKey = 1;
    } else if (g_view == VIEW_EMP) {
        keyPrompt = "排序字段（0=编号，1=姓名，2=部门名称）：";
        maxKey = 2;
    } else {
        keyPrompt = "排序字段（0=序号，1=日期，2=应发，3=实发）：";
        maxKey = 3;
    }

    if (gui_read_int(keyPrompt, "排序", &key, 0) == 0) {
        return;
    }
    if (key < 0 || key > maxKey) {
        set_status("排序字段不合法。", C_ERROR);
        return;
    }
    if (gui_read_int("排序方向（0=升序，1=降序）：", "排序", &desc, 0) == 0) {
        return;
    }
    if (desc != 0 && desc != 1) {
        set_status("排序方向不合法。", C_ERROR);
        return;
    }

    if (g_view == VIEW_DEPT) {
        ret = dept_sort(key, desc);
    } else if (g_view == VIEW_EMP) {
        ret = emp_sort(key, desc);
    } else {
        ret = salary_sort(key, desc);
    }

    if (ret == RES_OK) {
        g_page = 0;
        g_selected = -1;
        save_changes("排序完成。");
    } else {
        set_status("排序失败。", C_ERROR);
    }
}

/* ---------- 鼠标事件 ---------- */

static void handle_button(int id)
{
    if (id >= BTN_TAB_DEPT && id <= BTN_TAB_SALARY) {
        g_view = id - BTN_TAB_DEPT;
        g_page = 0;
        g_selected = -1;
        g_statsMode = 0;
        set_status(current_view_name(), C_TEXT);
        return;
    }

    if (id == BTN_PREV) {
        if (g_page > 0) {
            g_page--;
            g_selected = -1;
        }
        return;
    }
    if (id == BTN_NEXT) {
        if (g_page + 1 < current_pages()) {
            g_page++;
            g_selected = -1;
        }
        return;
    }
    if (id == BTN_STATS) {
        g_statsMode = !g_statsMode;
        g_selected = -1;
        if (g_statsMode) {
            set_status("统计视图：按每名职工最新工资记录分档。", C_TEXT);
        } else {
            set_status("已返回数据表。", C_TEXT);
        }
        return;
    }
    if (id == BTN_EXIT) {
        if (file_save_all() == RES_OK) {
            g_running = 0;
        } else {
            set_status("保存失败，未能退出。", C_ERROR);
            MessageBoxA(GetHWnd(), "保存数据文件失败。", "错误",
                        MB_OK | MB_ICONERROR);
        }
        return;
    }

    if (id == BTN_ADD) {
        add_current();
    } else if (id == BTN_MODIFY) {
        modify_current();
    } else if (id == BTN_QUERY) {
        query_current();
    } else if (id == BTN_DELETE) {
        delete_current();
    } else if (id == BTN_SORT) {
        sort_current();
    }
}

static void handle_mouse_click(int x, int y)
{
    int i;
    int row;
    int index;

    for (i = 0; i < 3; i++) {
        if (point_in_button(&g_tabs[i], x, y) &&
            button_enabled(&g_tabs[i])) {
            handle_button(g_tabs[i].id);
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        if (point_in_button(&g_nav[i], x, y) &&
            button_enabled(&g_nav[i])) {
            handle_button(g_nav[i].id);
            return;
        }
    }
    for (i = 0; i < 7; i++) {
        if (point_in_button(&g_actions[i], x, y) &&
            button_enabled(&g_actions[i])) {
            handle_button(g_actions[i].id);
            return;
        }
    }

    if (g_statsMode) {
        return;
    }
    if (x < TABLE_LEFT || x >= TABLE_LEFT + TABLE_WIDTH) {
        return;
    }
    if (y < TABLE_TOP + TABLE_HEADER_H ||
        y >= TABLE_TOP + TABLE_HEADER_H + PAGE_SIZE * ROW_H) {
        return;
    }

    row = (y - TABLE_TOP - TABLE_HEADER_H) / ROW_H;
    index = g_page * PAGE_SIZE + row;
    if (index < current_count()) {
        g_selected = index;
        set_status("已选中一条记录。", C_TEXT);
    }
}

/* ---------- 主循环 ---------- */

static void draw_all(void)
{
    cleardevice();
    draw_title_bar();
    draw_tabs_and_nav();

    if (g_statsMode) {
        draw_stats_view();
    } else {
        draw_table();
    }

    {
        int i;
        for (i = 0; i < 7; i++) {
            draw_button(&g_actions[i], 0);
        }
    }

    draw_status_bar();
}

int ui_gui_run(void)
{
    HWND console;
    ExMessage msg;

    g_loadOk = (file_load_all(&g_report) == RES_OK) ? 1 : 0;

    initgraph(WIN_W, WIN_H);
    SetWindowTextA(GetHWnd(), WINDOW_TITLE);
    console = GetConsoleWindow();
    if (console != NULL) {
        ShowWindow(console, SW_HIDE);
    }

    setbkcolor(C_BG);
    setbkmode(TRANSPARENT);

    if (g_loadOk) {
        char info[MAX_MSG];
        sprintf(info, "数据加载完成：部门 %d，职工 %d，工资 %d。",
                g_report.deptLoaded, g_report.empLoaded, g_report.salaryLoaded);
        set_status(info, C_OK);
    } else {
        set_status("数据文件加载失败，当前使用空数据。", C_ERROR);
    }

    BeginBatchDraw();
    /* [我改] 检查窗口是否仍存在，避免窗口关闭后继续访问已销毁的窗口。 */
    while (g_running && IsWindow(GetHWnd())) {
        while (peekmessage(&msg, EX_MOUSE)) {
            if (msg.message == WM_MOUSEMOVE) {
                g_mouseX = msg.x;
                g_mouseY = msg.y;
            } else if (msg.message == WM_LBUTTONDOWN) {
                g_mouseX = msg.x;
                g_mouseY = msg.y;
                handle_mouse_click(msg.x, msg.y);
            }
        }
        draw_all();
        FlushBatchDraw();
        Sleep(10);
    }
    EndBatchDraw();
    closegraph();
    return 0;
}
