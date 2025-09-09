#include "LibraryItem.h"
#include <string.h>

void LibraryItem_Init(LibraryItem* item, int id, const char* title, ItemType type) {
    item->id = id;
    strncpy(item->title, title, 99);
    item->title[99] = '\0';
    item->type = type;
}