#include "LibraryItem.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 教科书类的结构（继承基类）
typedef struct {
    LibraryItem base;
    char publisher[50];
} TextBook;

// 教科书的 GetDetails 实现
char* TextBook_GetDetails(void* self) {
    TextBook* textbook = (TextBook*)self;
    char* details = (char*)malloc(200 * sizeof(char));
    sprintf(details, "教科书: %s, 出版商: %s", textbook->base.title, textbook->publisher);
    return details;
}

// 初始化教科书
void TextBook_Init(TextBook* textbook, int id, const char* title, const char* publisher) {
    LibraryItem_Init(&textbook->base, id, title, TEXTBOOK);
    strncpy(textbook->publisher, publisher, 49);
    textbook->publisher[49] = '\0';
    textbook->base.GetDetails = TextBook_GetDetails;
}