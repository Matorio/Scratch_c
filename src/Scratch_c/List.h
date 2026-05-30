#ifndef SCRATCH_LIST
#define SCRATCH_LIST

#include "Var.h"

struct ScratchList
{
    SVar* items;
    int count;
    int capacity;
};
typedef struct ScratchList SList;

SList* SListCreate(int);
void SListDestroy(SList*);

void SListAddVar(SList*, SVar);
void SListAddInt(SList*, int);
void SListAddFloat(SList*, float);
void SListAddString(SList*, const char*);

void SListRemoveVar(SList*, SVar);
void SListRemoveInt(SList*, int);
void SListRemoveFloat(SList*, float);
void SListRemoveAt(SList*, int);

void SListClear(SList*);
void SListInsert(SList*, SVar, int);
int SListIndexOf(SList*, SVar);
int SListLastIndexOf(SList*, SVar);

SVar SListAt(SList*, int);

#endif