#include <stdlib.h>
#include <math.h>
#include <assert.h>

#include "List.h"

SList* SListCreate(int capacity)
{
    SList* list = malloc(sizeof(SList));

    if(list == NULL)
    { return NULL; }

    if(capacity < 0)
    { capacity = abs(capacity); }

    list->items = calloc(capacity, sizeof(SVar));
    if(list->items == NULL)
    {
        free(list);
        return NULL;
    }
    list->count = 0;
    list->capacity = capacity;

    return list;
}

void SListDestroy(SList* list)
{
    assert(list!= NULL);
    free(list->items);
    free(list);
}

void SListAddVar(SList* list, SVar var)
{
    assert(list!= NULL);
    if(list->count >= list->capacity)
    {
        int newCapacity = (list->capacity + 1) * 2;
        SVar* newSpace = realloc(list->items, newCapacity * sizeof(SVar));

        if(newSpace == NULL)
        { return; }

        list->items = newSpace;
        list->capacity = newCapacity;
    }

    list->items[list->count] = var;
    list->count++;
}

void SListAddInt(SList* list, int value)
{
    SListAddVar(list, SVarFromInt(value));
}

void SListAddFloat(SList* list, float value)
{
    SListAddVar(list, SVarFromFloat(value));
}

void SListAddString(SList* list, const char* value)
{
    SListAddVar(list, SVarFromString(value));
}

void SListRemoveVar(SList* list, SVar var)
{
    assert(list!= NULL);
    for (int i = 0; i < list->count; i++)
    {
        if(SVarEquals(list->items[i], var))
        {
            SListRemoveAt(list, i+1);
            break;
        }
    }
}

void SListRemoveInt(SList* list, int val)
{
    SListRemoveVar(list, SVarFromInt(val));
}

void SListRemoveFloat(SList* list, float val)
{
    SListRemoveVar(list, SVarFromFloat(val));
}

void SListRemoveString(SList* list, const char* val)
{
    SListRemoveVar(list, SVarFromString(val));
}

void SListRemoveAt(SList* list, int index)
{
    assert(list!= NULL);
    index--;
    if(index < 0 || index >= list->count)
    { return; }

    list->items[index] = (SVar){ 0 };

    for (int i = index; i < list->count-1; i++)
    {
        list->items[i] = list->items[i+1];
    }

    list->count--;
}

void SListClear(SList* list)
{
    assert(list!= NULL);
    list->count = 0;
}

void SListInsert(SList* list, SVar v, int index)
{
    assert(list!= NULL);
    index--;
    if(index < 0 || index >= list->count)
    {
        return;
    }
    
    SVar last = list->items[list->count - 1];
    SListAddVar(list, last);

    for (int i = list->count - 1; i > index; i--)
    {
        list->items[i] = list->items[i-1];
    }
    list->items[index] = v;
}

int SListIndexOf(SList* list, SVar var)
{
    assert(list!= NULL);
    for (int i = 0; i < list->count; i++)
    {
        if(SVarEquals(list->items[i], var))
        { return ++i; }
    }
    return -1;
}

int SListLastIndexOf(SList* list, SVar var)
{
    assert(list!= NULL);
    int index = -1;
    for (int i = 0; i < list->count; i++)
    {
        if(SVarEquals(list->items[i], var))
        { index = i; }
    }
    return ++index;
}

SVar SListAt(SList* list, int i)
{
    assert(list != NULL);
    i--;
    if(i < 0 || i >= list->count)
    {
        return (SVar){0};
    }
    return list->items[i];
}