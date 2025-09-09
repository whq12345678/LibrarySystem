#include "LibraryItem.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 小说类的结构（继承基类）
typedef struct {
    LibraryItem base;
    char author[50];
} Novel;

// 小说的 GetDetails 实现
char* Novel_GetDetails(void* self) {
    Novel* novel = (Novel*)self;
    char* details = (char*)malloc(200 * sizeof(char));
    sprintf(details, "小说: %s, 作者: %s", novel->base.title, novel->author);
    return details;
}

// 初始化小说
void Novel_Init(Novel* novel, int id, const char* title, const char* author) {
    LibraryItem_Init(&novel->base, id, title, NOVEL);
    strncpy(novel->author, author, 49);
    novel->author[49] = '\0';
    novel->base.GetDetails = Novel_GetDetails;
}