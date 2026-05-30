#include <stdlib.h>
#include <string.h>

#include "VarDic.h"

#define DEFAULT_CAPACITY 10

SVarDic* VarDicCreate(void)
{
    SVarDic* dic = malloc(sizeof(SVarDic));
    if(dic == NULL)
    {
        return NULL;
    }
    dic->capacity = DEFAULT_CAPACITY;
    dic->varCount = 0;
    dic->items = malloc(sizeof(SVarDicItem) * dic->capacity);
    if(dic->items == NULL)
    {
        free(dic);
        return NULL;
    }
    return dic;
}

void VarDicDestroy(SVarDic* dic)
{
    for (int i = 0; i < dic->varCount; i++)
    {
        free(dic->items[i].key);
    }
    free(dic->items);
    free(dic);
}


void VarDicSet(SVarDic* dic, const char* key, SVar value)
{
    for (int i = 0; i < dic->varCount; i++)
    {
        if(strcmp(dic->items[i].key, key) == 0)
        {
            dic->items[i].value = value;
            return;
        }
    }
    
    int newCapacity = dic->capacity * 2;
    SVarDicItem* newItems = realloc(dic->items,  newCapacity * sizeof(SVarDicItem));
    if(newItems == NULL)
    {
        return;
    }
    dic->items = newItems;
    dic->capacity = newCapacity;
    
    SVarDicItem item;
    item.key = (char*)calloc(strlen(key) + 1, sizeof(char));
    strcpy(item.key, key);
    item.value = value;

    dic->items[dic->varCount] = item;
    dic->varCount++;
}

SVar* VarDicGetRef(SVarDic* dic, const char* key)
{
    for (int i = 0; i < dic->varCount; i++)
    {
        if(strcmp(dic->items[i].key, key) == 0)
        {
            return &dic->items[i].value;
        }
    }
    return NULL;
}

SVar VarDicGet(SVarDic* dic, const char* key)
{
    SVar* v = VarDicGetRef(dic, key);
    if(v == NULL)
    {
        return (SVar){0};
    }
    return *v;
}

void VarDicRemove(SVarDic* dic, const char*  key)
{
    int removing = -1;
    for (int i = 0; i < dic->varCount; i++)
    {
        if(strcmp(dic->items[i].key, key) == 0)
        {
            removing = i;
            break;
        }
    }

    if(removing == -1)
    { return; }

    for (int i = removing; removing < dic->varCount-1; i++)
    {
        dic->items[i]=dic->items[i+1];
    }
    dic->items--;
}

bool VarDicContains(SVarDic* dic, const char* key)
{
    for (int i = 0; i < dic->varCount; i++)
    {
        if(strcmp(dic->items[i].key, key) == 0)
        {
            return true;
        }
    }    
    return false;
}
