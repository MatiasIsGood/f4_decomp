// SCRIPT_PARAMETER.h: SCRIPT_PARAMETER (shared/tesforms/gameplay/tesscriptshared.h, struct, 0x10)
// Prep wave, 6 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred. Data members only: static members and methods are left
// out (call a method you need through its FUN_<address> name).
// SCRIPT_PARAM_TYPE is declared, not defined (its enumerators are not in our PDB facts); a file may define it after this
// include (enum SCRIPT_PARAM_TYPE { ... };), which the compiler accepts.
#pragma once
#include "f4_common.h"

enum SCRIPT_PARAM_TYPE;

struct SCRIPT_PARAMETER
{
    const char* pParamName;   // 0x0
    SCRIPT_PARAM_TYPE eParamType;   // 0x8
    bool bOptional;   // 0xc
};
