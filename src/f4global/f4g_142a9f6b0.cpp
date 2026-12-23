#include "f4_common.h"
#include <stdlib.h>

// src: PC_PDB_2019 0x142a9f6b0
// PositionPlayerJob::`dynamic initializer for 'JList''

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
};

class BSEventFlag;

extern "C" { extern char DAT_145aa43b8[]; }
extern "C" void FUN_141b50290(void*, const BSFixedString&, unsigned char, unsigned int, unsigned int, unsigned int, bool, ::BSEventFlag*, bool);
extern "C" void FUN_142bd9a50();

void init_PositionPlayerJob_JList()
{
    FUN_141b50290(DAT_145aa43b8, BSFixedString("PositionPlayerJobList"), 1, 1, 1, 0, false, 0, false);
    atexit(FUN_142bd9a50);
}
