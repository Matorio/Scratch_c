#ifndef SCRATCH_VAR
#define SCRATCH_VAR

#include <stdbool.h>

#define SVAR_VALUE_CAPACITY 120

struct ScratchVar
{
    char value[SVAR_VALUE_CAPACITY];
    int valueLenght;
};
typedef struct ScratchVar SVar;

// Basics

SVar SVarFromInt(int);
SVar SVarFromFloat(float);
SVar SVarFromString(const char*);
int SVarToInt(SVar);
float SVarToFloat(SVar);
bool SVarToBool(SVar);

// Operators

SVar SVarAdd(SVar, SVar);
SVar SVarSubtract(SVar, SVar);
SVar SVarMultiply(SVar, SVar);
SVar SVarDivide(SVar, SVar);
SVar SVarRound(SVar);

// Comparisons

bool SVarEquals(SVar, SVar);
bool SVarGreater(SVar, SVar);
bool SVarLess(SVar, SVar);

// Others

SVar SVarJoin(SVar, SVar);
char SVarLetterOf(int, SVar);
int  SVarLength(SVar);
bool SVarContainsChar(SVar, char);
bool SVarContainsString(SVar, const char*);
bool SVarContainsInt(SVar, int);
bool SVarContainsFloat(SVar, float);

#endif