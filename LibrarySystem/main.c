#include "LibraryItem.h"
#include "Member.h"
#include "LibraryManager.h"
#include <stdio.h>
#include <stdlib.h>

// 由于C没有类的构造函数，这里用函数模拟创建子类实例
Novel* CreateNovel(int id, const char* title, const char* author) {
    Novel* novel = (Novel*)malloc(sizeof(Novel));
    Novel_Init(novel, id, title, author);
    return novel;
}

Magazine* CreateMagazine(int id, const char* title, int issueNumber) {
    Magazine* magazine = (Magazine*)malloc(sizeof(Magazine));
    Magazine_Init(magazine, id, title, issueNumber);
    return magazine;
}

TextBook* CreateTextBook(int id, const char* title, const char* publisher) {
    TextBook* textbook = (TextBook*)malloc(sizeof(TextBook));
    TextBook_Init(textbook, id, title, publisher);
    return textbook;
}

Member* CreateMember(const char* name) {
    Member* member = (Member*)malloc(sizeof(Member));
    Member_Init(member, name);
    return member;
}

int main() {
    LibraryManager manager;
    LibraryManager_Init(&manager);

    // 添加物品
    LibraryManager_AddItem(&manager, (LibraryItem*)CreateNovel(1, "三体", "刘慈欣"));
    LibraryManager_AddItem(&manager, (LibraryItem*)CreateMagazine(2, "Time", 202));
    LibraryManager_AddItem(&manager, (LibraryItem*)CreateTextBook(3, "C语言程序设计", "清华大学出版社"));

    // 注册成员
    Member* alice = CreateMember("Alice");
    Member* bob = CreateMember("Bob");
    LibraryManager_RegisterMember(&manager, alice);
    LibraryManager_RegisterMember(&manager, bob);

    int choice;
    int itemId;
    char memberName[50];

    while (1) {
        printf("\n===== 图书馆管理系统 =====\n");
        printf("1. 显示物品目录\n");
        printf("2. 借阅物品\n");
        printf("3. 归还物品\n");
        printf("4. 显示成员借阅情况\n");
        printf("0. 退出\n");
        printf("请选择操作：");
        scanf("%d", &choice);

        switch (choice) {
            case 0:
                printf("感谢使用，再见！\n");
                // 释放内存（简化版，实际需更完善的内存管理）
                free(alice);
                free(bob);
                return 0;
            case 1:
                LibraryManager_ShowCatalog(&manager);
                break;
            case 2:
                printf("请输入成员姓名：");
                scanf("%s", memberName);
                Member* borrower = LibraryManager_FindMemberByName(&manager, memberName);
                if (borrower == NULL) {
                    printf("错误：成员不存在！\n");
                    break;
                }
                printf("请输入物品ID：");
                scanf("%d", &itemId);
                LibraryItem* itemToBorrow = LibraryManager_FindItemById(&manager, itemId);
                if (itemToBorrow == NULL) {
                    printf("错误：物品不存在！\n");
                    break;
                }
                Member_BorrowItem(borrower, itemToBorrow);
                break;
            case 3:
                printf("请输入成员姓名：");
                scanf("%s", memberName);
                borrower = LibraryManager_FindMemberByName(&manager, memberName);
                if (borrower == NULL) {
                    printf("错误：成员不存在！\n");
                    break;
                }
                printf("请输入物品ID：");
                scanf("%d", &itemId);
                itemToBorrow = LibraryManager_FindItemById(&manager, itemId);
                if (itemToBorrow == NULL) {
                    printf("错误：物品不存在！\n");
                    break;
                }
                Member_ReturnItem(borrower, itemToBorrow);
                break;
            case 4:
                printf("请输入成员姓名：");
                scanf("%s", memberName);
                borrower = LibraryManager_FindMemberByName(&manager, memberName);
                if (borrower == NULL) {
                    printf("错误：成员不存在！\n");
                    break;
                }
                LibraryItem** borrowedItems = Member_GetBorrowedItems(borrower);
                int count = Member_GetBorrowedCount(borrower);
                printf("\n===== %s 的借阅情况 =====\n", memberName);
                if (count == 0) {
                    printf("暂无借阅物品\n");
                } else {
                    for (int i = 0; i < count; i++) {
                        printf("%s\n", borrowedItems[i]->GetDetails(borrowedItems[i]));
                    }
                }
                printf("==========================\n");
                break;
            default:
                printf("错误：无效操作！\n");
        }
    }

    return 0;
}