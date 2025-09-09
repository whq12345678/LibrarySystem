#ifndef LIBRARY_ITEM_H
#define LIBRARY_ITEM_H

// 物品类型枚举
typedef enum {
    NOVEL,
    MAGAZINE,
    TEXTBOOK
} ItemType;

// 图书馆物品基类（抽象）
typedef struct {
    int id;
    char title[100];
    ItemType type;
    // 函数指针，指向子类的 GetDetails 实现
    char* (*GetDetails)(void*);
} LibraryItem;

// 初始化基类的函数
void LibraryItem_Init(LibraryItem* item, int id, const char* title, ItemType type);

#endif