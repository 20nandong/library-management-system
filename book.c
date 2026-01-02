#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "book.h"


//全局链表头指针
bk* book_list = NULL;


//管理员登录
void admin_login() {
    printf("********************\n");
    printf("*请登录进入管理员界面*\n");
    printf("********************\n");
    
    // 从D盘的C文件夹中读取用户名和密码
    char username[20] = "";  // 存储从文件读取的用户名
    char password[20] = "";  // 存储从文件读取的密码
    
    // 构建文件路径
    char name_path[100] = "D:/C/book_admin_name.txt";
    char pwd_path[100] = "D:/C/book_admin_password.txt";
    
    // 读取用户名文件
    FILE *name_file = fopen(name_path, "r");
    if (name_file == NULL) {
        printf("错误：无法打开用户名文件！\n");
        printf("请确保 D:/C/book_admin_name.txt 文件存在\n");
        return;
    }
    
    // 读取第一行作为用户名
    if (fgets(username, sizeof(username), name_file) == NULL) {
        printf("错误：用户名文件为空！\n");
        fclose(name_file);
        return;
    }
    fclose(name_file);
    
    // 读取密码文件
    FILE *pwd_file = fopen(pwd_path, "r");
    if (pwd_file == NULL) {
        printf("错误：无法打开密码文件！\n");
        printf("请确保 D:/C/book_admin_password.txt 文件存在\n");
        return;
    }
    
    // 读取第一行作为密码
    if (fgets(password, sizeof(password), pwd_file) == NULL) {
        printf("错误：密码文件为空！\n");
        fclose(pwd_file);
        return;
    }
    fclose(pwd_file);
    
    // 去掉字符串末尾的换行符
    username[strcspn(username, "\n")] = '\0';
    password[strcspn(password, "\n")] = '\0';
    
    // 用户输入的用户名缓冲区
    char inputUsername[20];
    // 密码缓冲区
    char inputPassword[20];
    // 初始化尝试次数为0
    int attempts = 0;
    
    while (attempts < 3)
    {
        printf("\n请输入用户名: ");
        scanf("%s", inputUsername);
        printf("请输入密码: ");
        scanf("%s", inputPassword);
        
        // strcmp函数，若两字符串相同，返回0
        if (strcmp(inputUsername, username) == 0 && strcmp(inputPassword, password) == 0)
        {
            printf("登录成功！\n");
            system("pause");
            system("cls");
            admin_menu();
            return;
        } else {
            attempts++;
            printf("用户名或密码输入错误,请重新输入,还剩%d次机会\n", 3 - attempts);
        }
    }
    
    printf("登录次数已耗尽!\n");
    return;
}

//用户登录
void user_login() {
    printf("********************\n");
    printf("*请登录进入用户界面*\n");
    printf("********************\n");
    
    // 从D盘的C文件夹中读取用户名和密码
    char username[20] = "";  // 存储从文件读取的用户名
    char password[20] = "";  // 存储从文件读取的密码
    
    // 构建文件路径
    char name_path[100] = "D:/C/book_user_name.txt";
    char pwd_path[100] = "D:/C/book_user_password.txt";
    
    // 读取用户名文件
    FILE *name_file = fopen(name_path, "r");
    if (name_file == NULL) {
        printf("错误：无法打开用户名文件！\n");
        printf("请确保 D:/C/book_admin_name.txt 文件存在\n");
        return;
    }
    
    // 读取第一行作为用户名
    if (fgets(username, sizeof(username), name_file) == NULL) {
        printf("错误：用户名文件为空！\n");
        fclose(name_file);
        return;
    }
    fclose(name_file);
    
    // 读取密码文件
    FILE *pwd_file = fopen(pwd_path, "r");
    if (pwd_file == NULL) {
        printf("错误：无法打开密码文件！\n");
        printf("请确保 D:/C/book_admin_password.txt 文件存在\n");
        return;
    }
    
    // 读取第一行作为密码
    if (fgets(password, sizeof(password), pwd_file) == NULL) {
        printf("错误：密码文件为空！\n");
        fclose(pwd_file);
        return;
    }
    fclose(pwd_file);
    
    // 去掉字符串末尾的换行符
    username[strcspn(username, "\n")] = '\0';
    password[strcspn(password, "\n")] = '\0';
    
    // 用户输入的用户名缓冲区
    char inputUsername[20];
    // 密码缓冲区
    char inputPassword[20];
    // 初始化尝试次数为0
    int attempts = 0;
    
    while (attempts < 3)
    {
        printf("\n请输入用户名: ");
        scanf("%s", inputUsername);
        printf("请输入密码: ");
        scanf("%s", inputPassword);
        
        // strcmp函数，若两字符串相同，返回0
        if (strcmp(inputUsername, username) == 0 && strcmp(inputPassword, password) == 0)
        {
            printf("登录成功！\n");
            system("pause");
            system("cls");
            user_menu();
            return;
        } else {
            attempts++;
            printf("用户名或密码输入错误,请重新输入,还剩%d次机会\n", 3 - attempts);
        }
    }
    
    printf("登录次数已耗尽!\n");
    return;

}

// 添加书籍
void add_book() {

    
    // bk * last = NULL;
    bk *newBook = (bk *)malloc(sizeof(bk));
    if (newBook == NULL){
       printf("内存分配失败");
        return;
    }

    printf("请输入书籍编号：\n");
    scanf("%d",&newBook->id);
    printf("请输入书籍名称:\n");
    scanf("%s",newBook->title);
    printf("请输入书籍作者:\n");
    scanf("%s",newBook->author);

    // 设置可借数量 = 总数
    newBook->available = newBook->total;
    
    newBook->bnext = NULL;

    if (book_list == NULL) {
        book_list = newBook;
    } else {
        // 循环遍历到链表结尾
        bk* b = book_list;
        while (b->bnext != NULL) {
            b = b->bnext;
        }
        b->bnext = newBook;
    }
    
    printf("添加书籍信息成功！\n");
    
    // 计算并显示当前书籍总数
    int book_count = 0;
    bk* current = book_list;
    while (current != NULL) {
        book_count++;
        current = current->bnext;
    }
    printf("当前系统共有 %d 种书籍\n", book_count);
    
    system("pause");
    system("cls");

}
    

//查询
void search_book() {     
    
    bk *temp = book_list;
    int search_id;
    char search_key[50];
    int choice;
    int found = 0;
    int found_count = 0;


    printf("===== 查找书籍 =====\n");
    printf("1. 按编号查找\n2. 按书名查找\n3. 按作者查找\n请选择查找方式(1-3):");
    scanf("%d", &choice);
    getchar();
    switch (choice) {
        case 1:
            printf("请输入要查找的书籍编号：");
            scanf("%d", &search_id);
            break;
        case 2:
            printf("请输入要查找的书籍名称：");
            fgets(search_key, 50, stdin);
            search_key[strcspn(search_key, "\n")] = '\0'; // 去掉fgets读取的换行符
            break;
        case 3:
            printf("请输入要查找的作者名：");
            fgets(search_key, 50, stdin);
            search_key[strcspn(search_key, "\n")] = '\0';
            break;
        default:
            printf("输入错误!请选择1-3的数字\n");
            system("pause");
            system("cls");
            return;
    }
    while (temp != NULL) {

        int macth = 0;

        switch (choice) {
            case 1: 
                if (temp->id == search_id) macth = 1;
                break;
            case 2: 
                if (strcmp(temp->title, search_key) == 0) macth = 1;//比较两个字符串阿斯克码大小
                break;
            case 3:
                if (strcmp(temp->author, search_key) == 0) macth = 1;
                break;
        }
        if (macth) {
            printf("\n找到匹配的书籍信息:\n");
            printf("编号：%d\n书名:%s\n作者:%s\n", temp->id, temp->title, temp->author);
            printf("----------------------");
            found_count++;
        }
        temp = temp->bnext;
    }
    if (found_count == 0) {
        printf("\n未找到匹配的书籍!\n");
    }else {
        printf("-----------------------------\n");
        printf("共找到 %d 本匹配的书籍\n", found_count);
    }

    system("pause");
    system("cls");
    return;
}


//修改
void modify_book() {
    bk *temp = book_list;
    int search_id;
    char search_key[50];
    int choice;
    int found = 0;  // 每次调用都重新初始化为0
    char choose;
    int c;  // 用于清空缓冲区
    int match = 0;


    printf("===== 修改书籍信息 =====\n");
    printf("1. 按编号查找\n2. 按书名查找\n3. 按作者查找\n请选择查找方式(1-3):");
    scanf("%d", &choice);
    
     // 清空输入缓冲区
    while ((c = getchar()) != '\n' && c != EOF);

    switch (choice) {
        case 1:
            printf("请输入要修改的书籍编号：");
            scanf("%d", &search_id);
            while ((c = getchar()) != '\n' && c != EOF);  // 清空缓冲区
            break;
        case 2:
            printf("请输入要修改的书籍名称：");
            fgets(search_key, 50, stdin);
            search_key[strcspn(search_key, "\n")] = '\0';
            break;
        case 3:
            printf("请输入要修改的作者名：");
            fgets(search_key, 50, stdin);
            search_key[strcspn(search_key, "\n")] = '\0';
            break;
        default:
            printf("输入错误!请选择1-3的数字\n");
            system("pause");
            system("cls");
            return;
    }
    while (temp != NULL) {
        match = 0;

        switch (choice) {
            case 1: 
                if (temp->id == search_id) match = 1;
                break;
            case 2: 
                if (strcmp(temp->title, search_key) == 0) match = 1;
                break;
            case 3:
                if (strcmp(temp->author, search_key) == 0) match = 1;
                break;
        }
        if (match) {
            printf("\n找到匹配的书籍信息:\n");
            printf("编号：%d\n书名:%s\n作者:%s\n", temp->id, temp->title, temp->author);
            printf("是否要修改此数据？(y/n)\n");
            
            // 使用scanf读取单个字符，注意前面的空格可以跳过空白字符
            scanf(" %c", &choose);
            
            // 清空输入缓冲区
            while ((c = getchar()) != '\n' && c != EOF);
            
            
            if (choose == 'y' || choose == 'Y') {
                
                printf("请输入书籍编号：\n");
                scanf("%d",&temp->id);
                

                printf("请输入新的书籍名称：\n");
                scanf("%s",temp->title);
                // fgets(temp->title, 100, stdin);
                // temp->title[strcspn(temp->title, "\n")] = '\0';
                

                printf("请输入新的书籍作者名：\n");
                scanf("%s",temp->author);
                // fgets(temp->author, 100, stdin);
                // temp->author[strcspn(temp->author, "\n")] = '\0';
                printf("已成功修改书籍信息\n");
                
            }else{
                printf("\n已取消修改\n");
            }
            found = 1;//标记已找到
            break;
        }
        temp = temp->bnext; 
    }
    if (!found) {
        printf("\n未找到匹配的书籍!\n");
    }
   
    system("pause");
    system("cls");

}



// 显示所有书籍
void display_all_books() {

    bk *temp = book_list;

    if (temp == NULL)
    {
        printf("暂且没有书籍信息\n");
        system("pause");
        system("cls");
        return;
    }
    
    int count = 0;

    //计算链表长度
    while (temp != NULL){   
        count++;
        temp = temp->bnext;
    }
    //创建数组
    bk **array = (bk **)malloc(count * sizeof(bk *));
    temp = book_list;
    for (int i = 0; i < count; i++)
    {   array[i] = temp;
        temp = temp->bnext;
        
    }
    
    //冒泡排序（按编号）
    for (int i = 0; i < count; i++)
    {   for (int j = 0; j < count-i-1; j++)
        {   if (array[j] -> id > array[j + 1]->id)
            {   bk *temp = array[j];
                array[j] = array[j+1];
                array[j+1] = temp;
            }
        }
    }
    // 打印排序后的结果
    printf("编号\t\t书名\t\t\t作者\n");
    printf("----------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-16d%-16s\t\t%-8s\n", 
               array[i]->id, array[i]->title, array[i]->author);
    }
    printf("共%d条书籍数据(按编号排序)\n", count);

    free(array);
    system("pause");
    system("cls");

}


// 删除
void delete_book() {
    if (book_list == NULL)
    {
        printf("当前没有数据\n");
        system("pause");
        system("cls");
        return;
    }
    
    bk *temp = book_list;
    bk *prev = NULL;
    int num;
    int search_id;
    int choice;
    int choose;
    int found = 0;
    char search_key[50];

     printf("===== 删除书籍 =====\n");
    printf("1. 按编号查找\n2. 按书名查找\n3. 按作者查找\n请选择查找方式(1-3):");
    scanf("%d", &choice);
    getchar();
    switch (choice) {
        case 1:
            printf("请输入要删除的书籍编号：");
            scanf("%d", &search_id);
            break;
        case 2:
            printf("请输入要删除的书籍名称：");
            fgets(search_key, 50, stdin);
            search_key[strcspn(search_key, "\n")] = '\0'; 
            break;
        case 3:
            printf("请输入要删除的作者名：");
            fgets(search_key, 50, stdin);
            search_key[strcspn(search_key, "\n")] = '\0';
            break;
        default:
            printf("输入错误!请选择1-3的数字\n");
            system("pause");
            system("cls");
            return;
    }

     // 查找要删除的节点
    temp = book_list;
    prev = NULL;

    while (temp != NULL) {
        switch (choice) {
            case 1: 
                if (temp->id == search_id) found = 1;
                break;
            case 2: 
                if (strcmp(temp->title, search_key) == 0) found = 1;
                break;
            case 3:
                if (strcmp(temp->author, search_key) == 0) found = 1;
                break;
        }
        if (found) {
            printf("\n找到匹配的书籍信息:\n");
            printf("编号：%d\n书名:%s\n作者:%s\n", temp->id, temp->title, temp->author);
            printf("是否要删除此数据？(y/n): ");
            scanf(" %c", &choose);
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            
            if (choose == 'y' || choose == 'Y') {
                // 删除节点
                if (prev == NULL) {
                    // 删除头节点
                    book_list = temp->bnext;
                } else {
                    // 删除中间或尾部节点
                    prev->bnext = temp->bnext;
                }
                
                printf("删除编号为%d的书籍成功\n", temp->id);
                free(temp);
                found = 1;
            } else {
                printf("已取消删除操作\n");
            }
            break;  // 找到后跳出循环
        }
        
        // 移动到下一个节点
        prev = temp;
        temp = temp->bnext;
    }
    
    if (!found) {
        printf("\n未找到匹配的书籍!\n");
    }
       
        
    system("pause");
    system("cls");
    return;

}


//保存
void save_book() { 
    printf("开始保存数据\n");

    // SetConsoleOutputCP(CP_UTF8);//设置控制台编码为utf-8
    int success_count = 0;//初始化成功保存的文件计数器

    if (book_list == NULL)
    {
        printf("链表为空，无数据可保存\n");
        system("pause");
        system("cls");
        return;
    }
    printf("检测到链表中有数据，开始保存...\n");

    //打开文件以二进制写入
    FILE* fp_bin = fopen("D:\\C\\book_inf_wb.txt","wb");//以二进制写入模式打开
    if (fp_bin == NULL)
    {   
        printf("无法创建二进制文件\n");
        return ;
    
    }else{
        //统计链表节点数量
        int count = 0;
        bk *temp = book_list;
        while (temp != NULL)
        {
            count++;
            temp = temp->bnext;
        }

        if (count == 0)
        {
            printf("无书籍信息可保存！\n");
            fclose(fp_bin);
            return;
        }
        

        //先写记录数
        fwrite(&count,sizeof(int),1,fp_bin);

        //写入所有书籍信息
        temp = book_list;
        while(temp != NULL) {
            fwrite(temp,sizeof(bk),1,fp_bin);
            temp = temp->bnext;
        }
        fclose(fp_bin);
        printf("二进制格式：保存%d条数据\n",count);
        success_count++;
    }

    //文本格式写入
    FILE* fp_txt = fopen("D:\\C\\book_inf_read.txt","w");

    if (fp_txt != NULL)
    {
        fprintf(fp_txt,"\xEF\xBB\xBF");
        fprintf(fp_txt,"编号 \t书名 \t作者\n");

        bk *p = book_list;
        int count = 0;
        while (p != NULL)
        {
            fprintf(fp_txt,"%d \t\t%s \t\t%s \n",
                    p->id,p->title,p->author);
            count++;
            p = p->bnext;
        }
        fclose(fp_txt);
        printf("文本格式：保存%d条数据\n",count);
        success_count++;
        
    }

    if (success_count > 0)
    {
        printf("文件保存成功！\n");//至少一个保存成功
    }else {
        printf("文件保存失败！\n");//全部保存失败
    }

    system("pause");
    system("cls");
}

//读取
void read_book() {
    //只读取二进制格式，文本格式仅用于人工查看
    FILE* fp = fopen("D:\\C\\book_inf_wb.txt","rb");
    if(fp == NULL) {
        printf("没有找到数据文件，将使用空链表\n");
        return;
    }

    //读取记录数量
    int record_count;
    if (fread(&record_count,sizeof(int),1,fp) != 1 )
    {
        printf("数据文件损坏或格式错误\n");
        fclose(fp);
        return;
    }
    printf("找到目标文件，开始读取...\n");

    //清空现有链表
    bk *current = book_list;//获取当前链表头指针
    while (current != NULL) {
        bk *temp = current;//保存当前节点
        current = current->bnext;
        free(temp);//释放当前节点内存
    }
    book_list = NULL;

    //读取数据
    bk *last = NULL;//用于跟踪链表尾节点
    int read_count = 0;

    for (int  i = 0; i < record_count; i++)
    {
        bk *newbook = (bk*)malloc(sizeof(bk));
        if (fread(newbook,sizeof(bk),1,fp) == 1)
        {
            newbook->bnext = NULL;

            if (book_list == NULL)
            {
                book_list = newbook;
                last = newbook;
            }else {
                last->bnext = newbook;
                last = newbook;
            }
            read_count++;
        }else {
            free(newbook);
            break;
        }
        
    }
    
    fclose(fp);
    printf("成功读取%d条数据\n",read_count);
}

// 查看借书记录
void view_borrow_records() {
    FILE *fp = fopen("D:\\C\\save_borrow_book.txt", "rb");
    if (fp == NULL) {
        printf("暂无借书记录。\n");
        system("pause");
        system("cls");
        return;
    }
    
    printf("===== 所有借书记录 =====\n");
    printf("编号\t书名\t\t作者\n");
    printf("----------------------------------------\n");
    
    br record;
    int count = 0;
    
    while (fread(&record, sizeof(br), 1, fp) == 1) {
        printf("%d\t%s\t\t%s\n", record.id, record.title, record.author);
        count++;
    }
    
    fclose(fp);
    
    if (count == 0) {
        printf("暂无借书记录。\n");
    } else {
        printf("----------------------------------------\n");
        printf("共 %d 条借书记录\n", count);
    }
    
    system("pause");
    system("cls");
}


//借书
void borrow_book() {
    if (book_list == NULL)
    {
        printf("当前没有数据\n");
        system("pause");
        system("cls");
        return;
    }
    
    bk *temp = book_list;
    bk *prev = NULL;
    // int num;
    int search_id;
    int choice;
    int choose;
    int found = 0;
    char search_key[50];

     printf("===== 借出书籍 =====\n");
    printf("1. 按编号查找\n2. 按书名查找\n3. 按作者查找\n请选择查找方式(1-3):");
    scanf("%d", &choice);
    getchar();
    switch (choice) {
        case 1:
            printf("请输入要借的书籍的编号：");
            scanf("%d", &search_id);
            break;
        case 2:
            printf("请输入要借的书籍的名称：");
            fgets(search_key, 50, stdin);
            search_key[strcspn(search_key, "\n")] = '\0'; 
            break;
        case 3:
            printf("请输入要借的书籍的作者名：");
            fgets(search_key, 50, stdin);
            search_key[strcspn(search_key, "\n")] = '\0';
            break;
        default:
            printf("输入错误!请选择1-3的数字\n");
            system("pause");
            system("cls");
            return;
    }

     // 查找要删除的节点
    temp = book_list;
    prev = NULL;

    while (temp != NULL) {
        switch (choice) {
            case 1: 
                if (temp->id == search_id) found = 1;
                break;
            case 2: 
                if (strcmp(temp->title, search_key) == 0) found = 1;
                break;
            case 3:
                if (strcmp(temp->author, search_key) == 0) found = 1;
                break;
        }
        if (found) {
            printf("\n找到匹配的书籍信息:\n");
            printf("编号：%d\n书名:%s\n作者:%s\n", temp->id, temp->title, temp->author);
            printf("确定要借这本书吗？(y/n): ");
            scanf(" %c", &choose);
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            
            if (choose == 'y' || choose == 'Y') {
                // 删除节点
                if (prev == NULL) {
                    // 删除头节点
                    book_list = temp->bnext;
                } else {
                    // 删除中间或尾部节点
                    prev->bnext = temp->bnext;
                }
                
                printf("借出编号为%d的书籍成功\n\n\n", temp->id);

                //保存借出书籍信息
                save_borrow_book(temp);

                //保存当前链表书籍信息
                save_book();

                free(temp);
                found = 1;
            } else {
                printf("已取消借出操作\n");
            }
            break;  // 找到后跳出循环
        }
        
        // 移动到下一个节点
        prev = temp;
        temp = temp->bnext;
    }
    
    if (!found) {
        printf("\n未找到匹配的书籍!\n");
    }

    
}

// 保存借书记录到二进制文件
void save_borrow_book(bk *book) {  
    FILE *fp = fopen("D:\\C\\save_borrow_book.txt", "ab");
    if (fp == NULL) {
        printf("无法打开借书记录文件\n");
        return;
    }
    
    br record;
    record.id = book->id;
    strncpy(record.title, book->title, 100);
    strncpy(record.author, book->author, 100);
    
    fwrite(&record, sizeof(br), 1, fp);
    fclose(fp);
}




//还书
void return_book() {
    int book_id;
    char choose;
    int c;
    
    printf("===== 归还书籍 =====\n");
    printf("请输入要归还的书籍编号：");
    scanf("%d", &book_id);
    
    // 1. 从借书记录文件中查找
    FILE *fp = fopen("D:\\C\\save_borrow_book.txt", "rb");
    if (fp == NULL) {
        printf("没有找到借书记录文件\n");
        system("pause");
        system("cls");
        return;
    }
    
    br temp_record;
    int found_in_borrows = 0;
    br found_record;
    
    // 读取借书记录，查找匹配的编号
    while (fread(&temp_record, sizeof(br), 1, fp) == 1) {
        if (temp_record.id == book_id) {
            found_in_borrows = 1;
            found_record = temp_record;
            break;
        }
    }
    fclose(fp);
    
    if (!found_in_borrows) {
        printf("没有找到编号为 %d 的借书记录\n", book_id);
        system("pause");
        system("cls");
        return;
    }
    
    // 显示找到的借书记录
    printf("\n找到借书记录：\n");
    printf("编号：%d\n书名：%s\n作者：%s\n", 
           found_record.id, found_record.title, found_record.author);
    
    // 确认是否归还
    printf("是否归还此书？(y/n): ");
    scanf(" %c", &choose);
    while ((c = getchar()) != '\n' && c != EOF);
    
    if (choose == 'y' || choose == 'Y') {
        // 创建新书籍节点
        bk *newBook = (bk *)malloc(sizeof(bk));
        if (newBook == NULL) {
            printf("内存分配失败");
            system("pause");
            system("cls");
            return;
        }
        
        newBook->id = found_record.id;
        strcpy(newBook->title, found_record.title);
        strcpy(newBook->author, found_record.author);
        newBook->total = 1;
        newBook->available = 1;
        newBook->bnext = NULL;
        
        // 添加到书籍链表末尾
        if (book_list == NULL) {
            book_list = newBook;
        } else {
            bk *temp = book_list;
            while (temp->bnext != NULL) {
                temp = temp->bnext;
            }
            temp->bnext = newBook;
        }
        
        // 重新读取所有借书记录，排除要归还的那条
        fp = fopen("D:\\C\\save_borrow_book.txt", "rb");
        if (fp == NULL) {
            printf("无法打开借书记录文件\n");
            system("pause");
            system("cls");
            return;
        }
        
        // 计算记录数
        fseek(fp, 0, SEEK_END);
        long file_size = ftell(fp);
        int total_records = file_size / sizeof(br);
        fseek(fp, 0, SEEK_SET);
        
        // 读取所有记录
        br *all_records = (br *)malloc(total_records * sizeof(br));
        fread(all_records, sizeof(br), total_records, fp);
        fclose(fp);
        
        // 创建新文件，写入除了要删除记录之外的其他记录
        FILE *new_fp = fopen("D:\\C\\save_borrow_book_temp.txt", "wb");
        if (new_fp != NULL) {
            for (int i = 0; i < total_records; i++) {
                if (all_records[i].id != book_id) {
                    fwrite(&all_records[i], sizeof(br), 1, new_fp);
                }
            }
            fclose(new_fp);
            
            // 替换文件
            remove("D:\\C\\save_borrow_book.txt");
            rename("D:\\C\\save_borrow_book_temp.txt", "D:\\C\\save_borrow_book.txt");
        }
        
        free(all_records);
        
        // 保存当前书籍信息
        save_book();
        
        printf("书籍已成功归还到系统中\n");
    } else {
        printf("已取消归还操作\n");
    }
    
    system("pause");
    system("cls");
}