#include "Member.h"
#include <string.h>
#include <stdio.h>

void Member_Init(Member* member, const char* name) {
    strncpy(member->name, name, 49);
    member->name[49] = '\0';
    member->borrowedCount = 0;
}

int Member_BorrowItem(Member* member, LibraryItem* item) {
    if (member->borrowedCount >= MAX_BORROWED_ITEMS) {
        printf("错误：你已借满 %d 件物品，无法再借！\n", MAX_BORROWED_ITEMS);
        return 0;
    }
    member->borrowedItems[member->borrowedCount++] = item;
    printf("成功借阅：%s\n", item->GetDetails(item));
    return 1;
}

int Member_ReturnItem(Member* member, LibraryItem* item) {
    for (int i = 0; i < member->borrowedCount; i++) {
        if (member->borrowedItems[i] == item) {
            // 移除物品（后面的元素前移）
            for (int j = i; j < member->borrowedCount - 1; j++) {
                member->borrowedItems[j] = member->borrowedItems[j + 1];
            }
            member->borrowedCount--;
            printf("成功归还：%s\n", item->GetDetails(item));
            return 1;
        }
    }
    printf("错误：你没有借阅该物品！\n");
    return 0;
}

LibraryItem** Member_GetBorrowedItems(Member* member) {
    return member->borrowedItems;
}

int Member_GetBorrowedCount(Member* member) {
    return member->borrowedCount;
}