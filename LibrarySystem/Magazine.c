#include "LibraryItem.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 杂志类的结构（继承基类）
typedef struct {
    LibraryItem base;
    int issueNumber;
} Magazine;

// 杂志的 GetDetails 实现
char* Magazine_GetDetails(void* self) {
    Magazine* magazine = (Magazine*)self;
    char* details = (char*)malloc(200 * sizeof(char));
    sprintf(details, "杂志: %s, 期号: %d", magazine->base.title, magazine->issueNumber);
    return details;
}

// 初始化杂志
void Magazine_Init(Magazine* magazine, int id, const char* title, int issueNumber) {
    LibraryItem_Init(&magazine->base, id, title, MAGAZINE);
    magazine->issueNumber = issueNumber;
    magazine->base.GetDetails = Magazine_GetDetails;
}