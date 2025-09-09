#ifndef LIBRARY_MANAGER_H
#define LIBRARY_MANAGER_H

#include "LibraryItem.h"
#include "Member.h"

#define MAX_ITEMS 100
#define MAX_MEMBERS 50

typedef struct {
    LibraryItem* catalog[MAX_ITEMS];
    int itemCount;
    Member* members[MAX_MEMBERS];
    int memberCount;
} LibraryManager;

// 初始化图书馆管理器
void LibraryManager_Init(LibraryManager* manager);
// 添加物品
void LibraryManager_AddItem(LibraryManager* manager, LibraryItem* item);
// 注册成员
void LibraryManager_RegisterMember(LibraryManager* manager, Member* member);
// 显示所有物品
void LibraryManager_ShowCatalog(LibraryManager* manager);
// 按ID查找物品
LibraryItem* LibraryManager_FindItemById(LibraryManager* manager, int id);
// 按姓名查找成员
Member* LibraryManager_FindMemberByName(LibraryManager* manager, const char* name);

#endif