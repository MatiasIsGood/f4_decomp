// src/f4staging/f4blk_142110000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x14211b780
namespace f4m_14211b780 {
// src: PC_PDB_2019 0x14211b780 (BSMenu/DebugText.cpp)
// DebugText::GetDebugText: copies the text printed at (afX, afY) with the given justification into apBuf, looking at
// the queued print data first and then at the fixed table of debug text lines.

// src: PC_PDB_2019 (BSStringT<char>)
class BSStringT
{
public:
    unsigned int GetLength() const { return sLen == 0xFFFF ? (unsigned int)strlen(pString) : sLen; }
    const char* c_str() const { return pString ? pString : ""; }

    char* pString;          // 00
    unsigned short sLen;    // 08
    unsigned short sMaxLen; // 0a
};

// src: PC_PDB_2019 (DebugTextData)
struct DebugTextData
{
    float fX;                // 00
    float fY;                // 04
    int iJustify;            // 08
    float fTimer;            // 0c
    unsigned int uiColor;    // 10
    BSStringT Text;          // 18
    float fRed;              // 28
    float fGreen;            // 2c
    float fBlue;             // 30
    float fAlpha;            // 34
    float fScale;            // 38
    float fTimeLeft;         // 3c
    int iFont;               // 40
    int iLine;               // 44

    bool Matches(float afX, float afY, int aiJustify) const
    {
        return fX == afX && fY == afY && iJustify == aiJustify;
    }
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) const { return ((T*)data)[auiIndex]; }
};

// src: PC_PDB_2019 (IDebugText)
class IDebugText
{
public:
    virtual ~IDebugText();
};

// src: PC_PDB_2019 (DebugText)
class DebugText : public IDebugText
{
public:
    struct sPrintData
    {
        DebugTextData* pData;   // 00
    };

    bool GetDebugText(char* apBuf, float afX, float afY, int aiJustify);

    void* xFloatingTextList[3];            // 08 NiTList<DebugTextData*>
    BSTArray<sPrintData*> xPrintData;      // 20
};

extern DebugTextData DAT_146578a30[200];   // the fixed table of debug text lines

// src: PC_PDB_2019 0x14211b780
bool DebugText::GetDebugText(char* apBuf, float afX, float afY, int aiJustify)
{
    bool bFound = false;
    *apBuf = 0;
    for (unsigned int i = 0; !bFound && i < xPrintData.size; ++i)
    {
        DebugTextData* pData = xPrintData[i]->pData;
        if (pData->Matches(afX, afY, aiJustify))
        {
            if (pData->Text.GetLength())
                strncpy(apBuf, pData->Text.c_str(), 0x7FE);
            bFound = true;
        }
    }
    for (int i = 0; !bFound && i < 200; ++i)
    {
        DebugTextData* pData = &DAT_146578a30[i];
        if (pData->Matches(afX, afY, aiJustify))
        {
            if (pData->Text.GetLength())
                strncpy(apBuf, pData->Text.c_str(), 0x7FE);
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace f4m_14211b780

// @f4 0x14211b8e0
namespace f4m_14211b8e0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_146578a34[];
extern unsigned char DAT_146578a48[];
extern unsigned char DAT_14657c274[];

__int64 FUN_14211b8e0(__int64 obj, float x, float x2, int value)
{
    unsigned int value2;
    unsigned int index;
    unsigned int index2;
    __int64 ptr;
    __int64 cursor;
    __int64 ptr2;
    __int64 cursor2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    value2 = *(int*)((char*)obj + 0x30);
    index = 0;
    index2 = index;
    if (value2 != 0) {
        ptr = *(__int64*)((char*)obj + 0x20);
        cursor = ptr;
        do {
            ptr2 = *(__int64*)*(__int64*)cursor;
            if (!(x != *(float*)ptr2)) {
                if (!(x2 != *(float*)((char*)ptr2 + 4))) {
                    if (*(int*)((char*)ptr2 + 8) == (int)(unsigned int)value) goto done;
                }
            }
            ++index2;
            cursor += 8;
        } while (index2 < value2);
    }
    cursor2 = (__int64)DAT_146578a34;
    do {
        if (!(x != *(float*)((char*)cursor2 - 4))) {
            if (!(x2 != *(float*)cursor2)) {
                if (*(int*)((char*)cursor2 + 4) == (int)(unsigned int)value) goto done2;
            }
        }
        cursor2 += 72;
        ++index;
    } while (cursor2 < (__int64)DAT_14657c274);
    return 0;
    done:
    value3 = *(__int64*)((char*)*(__int64*)*(__int64*)((char*)ptr + (__int64)index2 * 8) + 0x18);
    return value3 != 0 ? value3 : (__int64)DAT_142c4bb83;
    done2:
    value4 = (int)index;
    value5 = *(__int64*)((char*)(__int64)DAT_146578a48 + (value4 + (value4 << 3)) * 8);
    return value5 != 0 ? value5 : (__int64)DAT_142c4bb83;
}
}   // namespace f4m_14211b8e0
