#ifndef SCRATCH_LIST_DICTIONARY
#define SCRATCH_LIST_DICTIONARY

#include <stdbool.h>
#include "../List.h"

struct ScratchListDictionaryItem
{
    char* key;
    SList* value;
};
typedef struct ScratchListDictionaryItem SListDicItem;

struct ScratchListDictionary
{
    SListDicItem* items;
    int listCount;
    int capacity;
};

typedef struct ScratchListDictionary SListDic;

SListDic* ListDicCreate(void);
void ListDicDestroy(SListDic*);

void ListDicSet(SListDic*, const char*, SList*);
SList* ListDicGet(SListDic*, const char*);
void ListDicRemove(SListDic*, const char*);
bool ListDicContains(SListDic*, const char*);

#endif