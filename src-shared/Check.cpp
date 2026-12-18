#include "Check.h"
#include <iostream>
#define CONST_ENCRYPT_MODE OBF_MODE_THREADLOCAL
#include "obfuscate.h"
#include "obfusheader.h"

bool Check(int code, const char* string)
{
    const int check = (200);
    //printf("%s\n", OBF("FISCH"));
    return code == 200 && inline_strcmp(string, (const char*)AY_OBFUSCATE("fisch")) == 0;
    //return code == 200 && ;
}