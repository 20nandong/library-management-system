#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "book.h"
// #include <windows.h>

#ifdef _WIN32
#include <windows.h>
#endif

void init_console() {
#ifdef _WIN32
    // 设置控制台编码
    SetConsoleOutputCP(65001);
    // SetConsoleCP(65001);
    
    // 设置控制台标题
    SetConsoleTitle("图书管理系统");
    
    // 启用虚拟终端处理（支持ANSI转义序列）
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif
}



// bk* book_list = NULL;
extern bk* book_list;  // 声明外部全局变量



int main() {
    init_console();
    int choice;
    
    printf("===== 图书管理系统 =====\n");
    
    do {
        printf("请选择菜单类型:\n");
        printf("1. 管理员菜单\n");
        printf("2. 普通用户菜单\n");
        printf("0. 退出系统\n");
        printf("请选择: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("\n进入管理员菜单...\n");
                // admin_menu();
                admin_login();
                break;
            case 2:
                printf("\n进入普通用户菜单...\n");
                // user_menu();
                user_login();
                break;
            case 0: 
                printf("\n感谢使用,再见!\n");
                break;
            default:
                printf("\n无效选择!\n");
        }
    } while (choice != 0);
    
    return 0;
}




//管理员菜单
void admin_menu() {
    read_book();
    int choice;
    do
    {
        printf("\n===== 管理员菜单 =====\n");
        printf("1. 添加图书\n");
        printf("2. 删除图书\n");
        printf("3. 修改图书信息\n");
        printf("4. 查询图书\n");
        printf("5. 保存书籍信息\n");
        printf("6. 显示所有图书\n");
        printf("7. 查看借出的书籍信息\n");
        printf("0. 退出登录\n");
        printf("请选择: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            add_book();
            break;
        case 2:
            delete_book();
            break;
        case 3:
            modify_book();
            break;
        case 4:
            search_book();
            break;
        case 5:
            save_book();
            break;
        case 6:
            display_all_books();
            break;
        case 7:
            view_borrow_records();
            break;
        
        case 0:
            printf("退出管理员菜单\n");
            break;
        
        default:
            printf("无效选择！\n");
        }
    } while (choice != 0);
    
}


// 用户菜单
void user_menu() {
    int choice;
    read_book();
    do {
        printf("\n===== 用户菜单 =====\n");
        printf("1. 借书\n");
        printf("2. 还书\n");
        printf("3. 查询图书\n");
        printf("4. 显示所有图书\n");
        printf("0. 退出登录\n");
        printf("请选择: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            borrow_book();
            break;
        case 2:
            return_book();
            break;
        case 3:
            search_book();
            break;
        case 4:
            display_all_books();
            break;
        case 0:
            printf("退出用户菜单\n");
            break;
        default:
            printf("无效选择！\n");
        }
    } while (choice != 0);
}