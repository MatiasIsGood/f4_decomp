#include "f4_common.h"

// src: PC_PDB_2019 0x14296cb00
int StartsWithChar(const wchar_t* text, wchar_t character)
{
    if (text && *text == character)
        return 1;
    return 0;
}

