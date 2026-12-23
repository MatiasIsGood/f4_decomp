#include "f4_common.h"

// src: PC_PDB_2019 0x140050580
// Shared/FormComponents/BGSMod_Template.cpp

class BGSKeyword;

namespace BSStreamer
{
class ScrapStreamer
{
public:
    unsigned long long unk00;   // 0x00
    unsigned int uiSize;        // 0x08
    unsigned int uiUnk0C;       // 0x0c
    unsigned char* pCursor;     // 0x10
    unsigned short usVersion;   // 0x18
    unsigned short usUnk1A;     // 0x1a
    unsigned int uiUnk1C;       // 0x1c

    template <typename T>
    ScrapStreamer& operator>>(T& value)
    {
        unsigned char* pValue = reinterpret_cast<unsigned char*>(&value);
        for (unsigned int i = 0; i < sizeof(T); ++i)
            *pValue++ = *pCursor++;
        return *this;
    }
};
} // namespace BSStreamer

namespace BGSMod
{
namespace Container
{
struct Data
{
    void* pUnk00;               // 0x00
    void* pUnk08;               // 0x08
    unsigned int uiUnk10;       // 0x10
    unsigned int uiUnk14;       // 0x14

    void Load(BSStreamer::ScrapStreamer& arStream);
};
} // namespace Container

namespace Template
{
class Item
{
public:
    struct Data : Container::Data
    {
        BGSKeyword** pNameKeywordA;     // 0x18
        unsigned short usLevelMin;      // 0x20
        unsigned short usLevelMax;      // 0x22
        unsigned short usParent;        // 0x24
        unsigned char cTierStartLevel;  // 0x26
        unsigned char cAltLevelsPerTier;// 0x27
        unsigned char cKeywords;        // 0x28
        bool bDefault;                  // 0x29
        bool bFullNameEditorOnly;       // 0x2a

        void Load(BSStreamer::ScrapStreamer& arStream);
    };
};
} // namespace Template
} // namespace BGSMod

extern "C"
{
    void FUN_141b0f450(char* cbuffer, unsigned int* fence);
    void* FUN_141b0efd0(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

void BGSMod::Template::Item::Data::Load(BSStreamer::ScrapStreamer& arStream)
{
    BGSMod::Container::Data::Load(arStream);

    arStream >> usLevelMin;
    arStream >> usLevelMax;
    arStream >> usParent;
    arStream >> bDefault;
    arStream >> cKeywords;

    if (cKeywords)
    {
        pNameKeywordA = new BGSKeyword*[cKeywords];
        for (unsigned int i = 0; i < cKeywords; ++i)
        {
            unsigned int uiid;
            arStream >> uiid;
            pNameKeywordA[i] = (BGSKeyword*)(uintptr_t)uiid;
        }
    }
    else
    {
        pNameKeywordA = 0;
    }

    if (arStream.usVersion >= 0x5b)
    {
        arStream >> cTierStartLevel;
        arStream >> cAltLevelsPerTier;
    }
}
