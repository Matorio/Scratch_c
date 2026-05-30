#include <stdlib.h>
#include <string.h>

#include "Sprite.h"

SSprite* SSpriteCreate(const char* name)
{
    SSprite* sprite = malloc(sizeof(SSprite));
    if(sprite == NULL)
    {
        return NULL;
    }
    strncpy(sprite->name, name, SSPRITE_MAX_NAME_CAPACITY);
    sprite->nameLength = (int)strlen(sprite->name);
    //sprite->x = 0;
    //sprite->y = 0;
    sprite->x = SVarFromFloat(0);
    sprite->y = SVarFromFloat(0);
    sprite->direction = SVarFromFloat(90);
    sprite->size = SVarFromFloat(100);
    sprite->isVisible = true;

    sprite->vars = VarDicCreate();
    sprite->lists = ListDicCreate();
    
    return sprite;
}

void SSpriteDestroy(SSprite* s)
{
    VarDicDestroy(s->vars);
    ListDicDestroy(s->lists);
    free(s);
}

void SSPriteSetVar(SSprite* sprite, const char* name, SVar value)
{
    VarDicSet(sprite->vars, name, value);
}

bool SSPriteContainsVar(SSprite* sprite, const char* name)
{
    return VarDicContains(sprite->vars, name);
}

void SSPriteRemoveVar(SSprite* sprite, const char* name)
{   
    VarDicRemove(sprite->vars, name);
}