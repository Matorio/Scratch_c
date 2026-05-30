#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#ifdef _WIN32
    #include <string.h>
    #define stricmp _stricmp
#else
    #include <strings.h>
    #define stricmp strcasecmp
#endif

#include "Var.h"

// Basics

SVar SVarFromInt(int value)
{
    SVar out = { 0 };
    snprintf(out.value, SVAR_VALUE_CAPACITY, "%i", value);
    out.valueLenght = strlen(out.value);
    return out;
}

SVar SVarFromFloat(float value)
{
    SVar out = { 0 };
    snprintf(out.value, SVAR_VALUE_CAPACITY, "%g", value);
    out.valueLenght = strlen(out.value);
    return out;
}

SVar SVarFromString(const char* value)
{
    SVar out = { 0 };
    snprintf(out.value, SVAR_VALUE_CAPACITY, "%s", value);
    out.valueLenght = strlen(out.value);
    return out;
}


int SVarToInt(SVar var)
{
    return atoi(var.value);
}

float SVarToFloat(SVar var)
{
    return (float)atof(var.value);
}

bool SVarToBool(SVar var)
{
    return SVarToInt(var) != 0.0f || stricmp(var.value, "true") == 0;
}

// Operators

SVar SVarAdd(SVar v1, SVar v2)
{
    float sum = SVarToFloat(v1) + SVarToFloat(v2);
    return SVarFromFloat(sum);
}

SVar SVarSubtract(SVar v1, SVar v2)
{
    float sub = SVarToFloat(v1) - SVarToFloat(v2);
    return SVarFromFloat(sub);
}

SVar SVarMultiply(SVar v1, SVar v2)
{
    float mul = SVarToFloat(v1) * SVarToFloat(v2);
    return SVarFromFloat(mul);
}

SVar SVarDivide(SVar v1, SVar v2)
{
    float num1 = SVarToFloat(v1);
    float num2 = SVarToFloat(v2);
    float div;
    if(num2 == 0)
    {
        div = INFINITY;
    }
    else
    {
        div = num1 / num2;
    }
    return SVarFromFloat(div);
}

SVar SVarRound(SVar var)
{
    float rounded = roundf(SVarToFloat(var));
    return SVarFromFloat(rounded);
}

// Comparisons

bool SVarEquals(SVar v1, SVar v2)
{
    return strcmp(v1.value, v2.value) == 0;
}

bool SVarGreater(SVar v1, SVar v2)
{
    char* end1;
    char* end2;
    double num1 = strtod(v1.value, &end1);
    double num2 = strtod(v2.value, &end2);
    bool numbers = *end1 == '\0' && *end2 == '\0';

    if(numbers)
    {
        return num1 > num2;
    }
    return strlen(v1.value) > strlen(v2.value);
}

bool SVarLess(SVar v1, SVar v2)
{
    char* end1;
    char* end2;
    double num1 = strtod(v1.value, &end1);
    double num2 = strtod(v2.value, &end2);
    bool numbers = *end1 == '\0' && *end2 == '\0';

    if(numbers)
    {
        return num1 < num2;
    }
    return strlen(v1.value) < strlen(v2.value);
}

// Others

SVar SVarJoin(SVar v1, SVar v2)
{
    SVar out = { 0 };
    strcpy(out.value, v1.value);
    strncat(out.value, v2.value, SVAR_VALUE_CAPACITY - strlen(out.value));
    out.valueLenght = strlen(out.value);
    return out;
}

char SVarLetterOf(int i, SVar v)
{
    if(i >= 0 && i < SVAR_VALUE_CAPACITY)
    {
        return v.value[i];
    }
    return '\0';
}

int SVarLength(SVar v)
{
    return (int)strlen(v.value);
}

bool SVarContainsChar(SVar v, char c)
{
    return strchr(v.value, c) != NULL;
}

bool SVarContainsString(SVar v, const char* t)
{
    return strstr(v.value, t) != NULL;
}

bool SVarContainsInt(SVar v, int value)
{
    char text[SVAR_VALUE_CAPACITY] = { 0 };
    snprintf(text, SVAR_VALUE_CAPACITY, "%i", value);
    return strstr(v.value, text) != NULL;
}

bool SVarContainsFloat(SVar v, float value)
{
    char text[SVAR_VALUE_CAPACITY] = { 0 };
    snprintf(text, SVAR_VALUE_CAPACITY, "%g", value);
    return strstr(v.value, text) != NULL;
}
