#ifndef BOOK_H
#define BOOK_H

typedef struct BOOK {
    int id;
    char title[100];
    char author[100];
    int total;//总数量 
    int available;//可借数量
    struct BOOK* bnext;
} bk;

// 借书记录结构
typedef struct BORROW_RECORD {
    int id;
    char title[100];
    char author[100];
    struct BORROW_RECORD* rnext;
} br;


// 管理员功能
void admin_login();//管理员登录
void admin_menu();//管理员菜单
void add_book();//增加书籍
void delete_book();//删除书籍
void modify_book();//修改书籍
void search_book();//查询书籍
void save_book();//保存功能
void view_borrow_records();//查看借出书籍信息

// 普通用户功能
void user_login();//用户登录
void user_menu();//用户菜单
void borrow_book();//借书
void return_book();//还书
void save_borrow_book(bk *book);//保存借书记录


//通用功能
void read_book();//读取功能
void display_all_books();//显示所有书籍

#endif

