#ifndef SCRATCH_VAR_DICTIONARY
#define SCRATCH_VAR_DICTIONARY

#include <stdbool.h>
#include "../Var.h"

struct ScratchVarDictionaryItem
{
    char* key;
    SVar value;
};
typedef struct ScratchVarDictionaryItem SVarDicItem;

struct ScratchVarDictionary
{
    SVarDicItem* items;
    int varCount;
    int capacity;
};

typedef struct ScratchVarDictionary SVarDic;

SVarDic* VarDicCreate(void);
void VarDicDestroy(SVarDic*);

void VarDicSet(SVarDic*, const char*, SVar);
SVar* VarDicGetRef(SVarDic*, const char*);
SVar VarDicGet(SVarDic*, const char*);
void VarDicRemove(SVarDic*, const char*);
bool VarDicContains(SVarDic*, const char*);

#endif