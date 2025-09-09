#ifndef MEMBER_H
#define MEMBER_H

#include "LibraryItem.h"

#define MAX_BORROWED_ITEMS 3

typedef struct {
    char name[50];
    LibraryItem* borrowedItems[MAX_BORROWED_ITEMS];
    int borrowedCount;
} Member;

// 初始化成员
void Member_Init(Member* member, const char* name);
// 借书
int Member_BorrowItem(Member* member, LibraryItem* item);
// 还书
int Member_ReturnItem(Member* member, LibraryItem* item);
// 获取已借物品
LibraryItem** Member_GetBorrowedItems(Member* member);
// 获取已借物品数量
int Member_GetBorrowedCount(Member* member);

#endif