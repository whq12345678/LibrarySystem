#include "LibraryManager.h"
#include <stdio.h>

void LibraryManager_Init(LibraryManager* manager) {
    manager->itemCount = 0;
    manager->memberCount = 0;
}

void LibraryManager_AddItem(LibraryManager* manager, LibraryItem* item) {
    if (manager->itemCount < MAX_ITEMS) {
        manager->catalog[manager->itemCount++] = item;
    } else {
        printf("错误：图书馆物品已满，无法添加！\n");
    }
}

void LibraryManager_RegisterMember(LibraryManager* manager, Member* member) {
    if (manager->memberCount < MAX_MEMBERS) {
        manager->members[manager->memberCount++] = member;
    } else {
        printf("错误：图书馆成员已满，无法注册！\n");
    }
}

void LibraryManager_ShowCatalog(LibraryManager* manager) {
    printf("\n===== 图书馆物品目录 =====\n");
    for (int i = 0; i < manager->itemCount; i++) {
        printf("%d: %s\n", manager->catalog[i]->id, manager->catalog[i]->GetDetails(manager->catalog[i]));
    }
    printf("==========================\n");
}

LibraryItem* LibraryManager_FindItemById(LibraryManager* manager, int id) {
    for (int i = 0; i < manager->itemCount; i++) {
        if (manager->catalog[i]->id == id) {
            return manager->catalog[i];
        }
    }
    return NULL;
}

Member* LibraryManager_FindMemberByName(LibraryManager* manager, const char* name) {
    for (int i = 0; i < manager->memberCount; i++) {
        if (strcmp(manager->members[i]->name, name) == 0) {
            return manager->members[i];
        }
    }
    return NULL;
}