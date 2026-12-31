/* [AI原码] 图形入口初稿由 AI 生成；[我改] 本人核对退出保存和内存释放顺序。 */
#include <windows.h>

#include "ui_bridge.h"
#include "ui_gui.h"

int main(void)
{
    HWND console = GetConsoleWindow();

    if (console != NULL) {
        ShowWindow(console, SW_HIDE);
    }

    ui_gui_run();

    file_save_all();
    emp_clear();
    salary_clear();
    return 0;
}
