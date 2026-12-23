#include "f4_common.h"
#include <string.h>

inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// src: PC_PDB_2019 0x140cf33f0

class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(const char* text);
    void* pData;
};

extern "C" BSFixedString DAT_1458d4170;
extern "C" unsigned int DAT_1458d4178;
extern "C" void DAT_142b57d10();
extern "C" char DAT_142c4bb83[];
extern "C" char DAT_142d38000[];
extern "C" char DAT_142c50118[];
extern "C" char DAT_142d38004[];
extern "C" const char* DAT_143731888;
extern "C" const char* DAT_1437318a0;
extern "C" unsigned int DAT_143789b18;
extern "C" unsigned int DAT_143789b1c;

namespace {
void TranslatePlayerIDToPlayerNameSuffix(unsigned __int64 aPlayerID, BSFixedString& arNameSuffix)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(&DAT_142b57d10);
    }

    arNameSuffix = DAT_1458d4170;

    uint64_t highFlags = aPlayerID >> 32;
    if (!highFlags)
        return;

    char buffer[0x104];
    memset(buffer, 0, 0x104);
    strcat_s(buffer, 0x104, DAT_142d38000);

    bool hasFirst = false;
    if (highFlags & DAT_143789b18)
    {
        strcat_s(buffer, 0x104, DAT_143731888);
        hasFirst = true;
    }

    if (highFlags & DAT_143789b1c)
    {
        if (hasFirst)
            strcat_s(buffer, 0x104, DAT_142c50118);
        strcat_s(buffer, 0x104, DAT_1437318a0);
    }

    strcat_s(buffer, 0x104, DAT_142d38004);
    arNameSuffix = buffer;
}
} // namespace
