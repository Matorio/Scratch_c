#include <raylib-nuklear.h>
#include <raylib.h>
#include <stdio.h>
#include "Scratch_c/Sprite.h"

#define SPRITE_CAPAITY 300

static struct nk_context* nuklearContext;
static Font font;
static SSprite* sprites[SPRITE_CAPAITY];
static int spriteCount;
static int targetSprite = -1;

static void DrawUI(void);
static void DrawHierarchy(void);
static void DrawInspector(void);
static void DeleteSprites(void);

int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    //InitWindow(480, 360, "Scratch test");
    InitWindow(800, 450, "Scratch test");
    SetTargetFPS(30);
    font = LoadFont("Resources/Scratch_.ttf");
    int fontSize = 20;
    nuklearContext = InitNuklearEx(font, fontSize);

    while (!WindowShouldClose())
    {
        UpdateNuklear(nuklearContext);
        BeginDrawing();
        DrawUI();
        ClearBackground(BLANK);
        DrawNuklear(nuklearContext);
        EndDrawing();
    }
    DeleteSprites();
    UnloadNuklear(nuklearContext);
    CloseWindow();
    return 0;
}

static void DrawUI(void)
{
    DrawHierarchy();
    DrawInspector();
}

static void DrawHierarchy(void)
{
    if(!nk_begin(nuklearContext, "Hierarchy", nk_rect(0, 0, 200, GetScreenHeight()), 0))
    { return; }
    
    nk_layout_row_dynamic(nuklearContext, 25, 1);
    if(nk_button_label(nuklearContext, "Add sprite")) 
    {
        if(spriteCount <= SPRITE_CAPAITY)
        {   
            char spriteName[SSPRITE_MAX_NAME_CAPACITY];
            sprintf(spriteName, "Sprite %i", spriteCount+1);
            sprites[spriteCount] = SSpriteCreate(spriteName);
            TraceLog(LOG_INFO, "New sprite created!");
            spriteCount++;
        }
        else
        {
            TraceLog(LOG_WARNING, "Could not create sprite, there are already too much created.");
        }
    }

    nk_layout_row_dynamic(nuklearContext, 20, 1);
    for (int i = 0; i < spriteCount; i++)
    {
        if(!nk_button_label(nuklearContext, sprites[i]->name))
        {
            continue;
        }
        targetSprite = i;
    }
    
    nk_end(nuklearContext);
}

static void DrawInspector(void)
{
    const int width = 220;

    if(!nk_begin(nuklearContext, "Inspector", nk_rect(GetScreenWidth() - width, 0, width, GetScreenHeight()), 0))
    { return; }

    if(targetSprite >= 0)
    {
        SSprite* sprite = sprites[targetSprite];

        nk_layout_row_dynamic(nuklearContext, 25, 2);
        nk_label(nuklearContext, "Name:", NK_TEXT_ALIGN_LEFT);
        nk_edit_string(nuklearContext, NK_EDIT_FIELD, sprite->name, &sprite->nameLength, SSPRITE_MAX_NAME_CAPACITY, nk_filter_default);

        nk_layout_row_begin(nuklearContext, NK_STATIC, 30, 4);
        {
            nk_layout_row_push(nuklearContext, 10);
            nk_label(nuklearContext, "X:", NK_TEXT_ALIGN_LEFT);
            nk_layout_row_push(nuklearContext, 80);
            nk_edit_string(nuklearContext, NK_EDIT_SIMPLE, sprite->x.value, &sprite->x.valueLenght, SSPRITE_MAX_NAME_CAPACITY, nk_filter_float);

            nk_layout_row_push(nuklearContext, 10);
            nk_label(nuklearContext, "Y:", NK_TEXT_ALIGN_LEFT);
            nk_layout_row_push(nuklearContext, 80);
            nk_edit_string(nuklearContext, NK_EDIT_SIMPLE, sprite->y.value, &sprite->y.valueLenght, SSPRITE_MAX_NAME_CAPACITY, nk_filter_float);
        }
        nk_layout_row_end(nuklearContext);

        nk_layout_row_dynamic(nuklearContext, 25, 2);
        nk_label(nuklearContext, "Direction:", NK_TEXT_ALIGN_LEFT);
        nk_edit_string(nuklearContext, NK_EDIT_FIELD, sprite->direction.value, &sprite->direction.valueLenght, SSPRITE_MAX_NAME_CAPACITY, nk_filter_float);

        nk_layout_row_dynamic(nuklearContext, 25, 2);
        nk_label(nuklearContext, "Size:", NK_TEXT_ALIGN_LEFT);
        nk_edit_string(nuklearContext, NK_EDIT_FIELD, sprite->size.value, &sprite->size.valueLenght, SSPRITE_MAX_NAME_CAPACITY, nk_filter_float);

        nk_layout_row_dynamic(nuklearContext, 25, 2);
        nk_label(nuklearContext, "Variables:", NK_TEXT_ALIGN_LEFT);
        if(nk_button_label(nuklearContext, "Add var"))
        {
            SVar name = SVarFromInt(GetRandomValue(-1000, 1000));
            SVar value = SVarFromInt(GetRandomValue(0, 10));
            VarDicSet(sprite->vars, name.value, value);
        }
        for (size_t i = 0; i < sprite->vars->varCount; i++)
        {
            nk_label(nuklearContext, sprite->vars->items[i].key, NK_TEXT_ALIGN_LEFT);
            SVar* var = &sprite->vars->items[i].value;
            nk_edit_string(nuklearContext, NK_EDIT_FIELD, var->value, &var->valueLenght, SVAR_VALUE_CAPACITY, nk_filter_default);
        }
    }

    nk_end(nuklearContext);
}

static void DeleteSprites(void)
{
    for (int i = 0; i < spriteCount; i++)
    {
        TraceLog(LOG_INFO, "Deleting sprite: %s", sprites[i]->name);
        SSpriteDestroy(sprites[i]);
    }
    spriteCount = 0;
}