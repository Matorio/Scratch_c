#ifndef SCRATCH_SPRITE
#define SCRATCH_SPRITE

#include "Dictionaries/VarDic.h"
#include "Dictionaries/ListDic.h"
#include <stdbool.h>

#define SSPRITE_MAX_NAME_CAPACITY 40

struct ScratchSprite
{
    char name[SSPRITE_MAX_NAME_CAPACITY];
    int nameLength;

    SVar x;
    SVar y;
    SVar direction;
    SVar size;
    bool isVisible;

    SListDic* lists;
    SVarDic* vars;
};
typedef struct ScratchSprite SSprite;

SSprite* SSpriteCreate(const char*);
void SSpriteDestroy(SSprite*);

void SSPriteSetVar(SSprite*, const char*, SVar);
bool SSPriteContainsVar(SSprite*, const char*);
void SSPriteRemoveVar(SSprite*, const char*);

#endif