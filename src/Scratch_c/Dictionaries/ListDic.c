#include <stdlib.h>
#include <string.h>
#include "ListDic.h"

#define DEFAULT_CAPACITY 10

SListDic* ListDicCreate(void)
{
    SListDic* dic = malloc(sizeof(SListDic));
    if(dic == NULL)
    {
        return NULL;
    }
    dic->capacity = DEFAULT_CAPACITY;
    dic->listCount = 0;
    dic->items = malloc(sizeof(SListDicItem) * dic->capacity);
    if(dic->items == NULL)
    {
        free(dic);
        return NULL;
    }
    return dic;
}

void ListDicDestroy(SListDic* dic)
{
    for (int i = 0; i < dic->listCount; i++)
    {
        SListDestroy(dic->items[i].value);
        free(dic->items[i].key);
    }
    free(dic->items);
    free(dic);
}


void ListDicSet(SListDic* dic, const char* key, SList* value)
{
    for (int i = 0; i < dic->listCount; i++)
    {
        if(strcmp(dic->items[i].key, key) == 0)
        {
            dic->items[i].value = value;
            return;
        }
    }
    
    int newCapacity = dic->capacity * 2;
    SListDicItem* newItems = realloc(dic->items,  newCapacity);
    if(newItems == NULL)
    {
        return;
    }
    dic->items = newItems;
    dic->capacity = newCapacity;
    
    SListDicItem item;
    item.key = calloc(strlen(key) + 1, sizeof(char));
    strcpy(item.key, key);
    item.value = value;

    dic->items[dic->listCount] = item;
    dic->listCount++;
}

SList* ListDicGet(SListDic* dic, const char* key)
{
    for (int i = 0; i < dic->listCount; i++)
    {
        if(strcmp(dic->items[i].key, key) == 0)
        {
            return dic->items[i].value;
        }
    }
    return NULL;
}

void ListDicRemove(SListDic* dic, const char*  key)
{
    int removing = -1;
    for (int i = 0; i < dic->listCount; i++)
    {
        if(strcmp(dic->items[i].key, key) == 0)
        {
            removing = i;
            break;
        }
    }

    if(removing == -1)
    { return; }
    SListDestroy(dic->items[removing].value);

    for (int i = removing; removing < dic->listCount-1; i++)
    {
        dic->items[i]=dic->items[i+1];
    }
    dic->items--;
}

bool ListDicContains(SListDic* dic, const char* key)
{
    for (int i = 0; i < dic->listCount; i++)
    {
        if(strcmp(dic->items[i].key, key) == 0)
        {
            return true;
        }
    }    
    return false;
}
