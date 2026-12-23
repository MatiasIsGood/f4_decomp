// src/f4staging/f4blk_140bc0000_d_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140bcdb50
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140bcdb50 {
// src: PC_PDB_2019 0x140bcdb50 (function name and its parameter)
// src: PDB 1.10.155 (namespace HackingGame, enumeration DIRECTION_VAL, struct WordMapping; class, struct, member and layout names of the stand-in types)
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class and its member); a private stand-in until include/ has it
class BSFixedStringCS
{
public:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (enumeration DIRECTION_VAL and its enumerators)
enum DIRECTION_VAL
{
    DV_NONE = 0,
    DV_UP = 1,
    DV_RIGHT = 2,
    DV_DOWN = 3,
    DV_LEFT = 4
};

namespace HackingGame
{
    // src: PDB 1.10.155 (struct and its members)
    struct WordMapping
    {
        BSFixedStringCS strWord;
        unsigned int uiPosition;
        bool bRemoved;
        uint8_t unknown00d[3];
    };

    extern unsigned int DAT_145a68d50; // HackingGame::uiCurIndex (src: PDB 1.10.155; no map name)
    extern unsigned int DAT_145a68d54; // HackingGame::uiWordSize (src: PDB 1.10.155; no map name)
    extern unsigned int DAT_143782938; // HackingGame::uiCurWordIndex (src: PDB 1.10.155; no map name)
    extern unsigned char DAT_145a68d46; // HackingGame::ucFlags (src: PDB 1.10.155; no map name)
}

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the element access)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

namespace HackingGame
{
    extern BSTArray<WordMapping, BSTArrayHeapAllocator> DAT_145a68e98; // HackingGame::GameWordMap (src: PDB 1.10.155; no map name)

    // src: PC_PDB_2019 0x140bcdf10 (GetColNum and its parameter)
    unsigned int GetColNum(unsigned int auiIndex);

    // src: PC_PDB_2019 0x140bcdb50 (MoveSelection and its parameter)
    void MoveSelection(DIRECTION_VAL aeDirection);
}

extern float DAT_142d27274;
extern float DAT_142c49180;

// src: PC_PDB_2019 0x140bcdb50 (MoveSelection and its parameter)
void HackingGame::MoveSelection(DIRECTION_VAL aeDirection)
{
    unsigned int uiCurIndex; // Q14: the current index copy, kept for the bytes (the PDB lists no such local); 485 B with it, 504 B reading the index global directly
    int iDelta; // Q14: the selection delta, kept for the bytes (the PDB lists no such local); 485 B with it, 622 B applying each case's move directly to the index copy

    switch (aeDirection)
    {
    case DV_UP:
        uiCurIndex = DAT_145a68d50;
        if (uiCurIndex % 192 < 12)
            return;
        iDelta = -12;
        break;

    case DV_RIGHT:
    {
        uiCurIndex = DAT_145a68d50;
        if ((uiCurIndex + 1) % 12 != 0)
        {
            iDelta = 1;
            if (DAT_143782938 < DAT_145a68e98.size)
            {
                unsigned int uiRemaining = 11 - uiCurIndex % 12; // Q14: the cells left in the row, kept for the bytes (the PDB lists no such local); 485 B with it, 516 B spelling the expression inline
                iDelta = static_cast<int>(DAT_145a68e98[DAT_143782938].uiPosition - uiCurIndex + DAT_145a68d54);
                if (DAT_145a68e98[DAT_143782938].uiPosition - uiCurIndex + DAT_145a68d54 > uiRemaining)
                {
                    if (GetColNum(uiCurIndex) >= 1)
                        return;
                    iDelta = static_cast<int>(uiRemaining) + 181;
                }
            }
        }
        else
        {
            if (uiCurIndex >= 0x180)
                return;
            if (static_cast<unsigned int>(uiCurIndex * DAT_142d27274 * DAT_142c49180) >= 1)
                return;
            iDelta = 181;
        }
        break;
    }

    case DV_DOWN:
        uiCurIndex = DAT_145a68d50;
        if (uiCurIndex % 192 >= 180)
            return;
        iDelta = 12;
        break;

    case DV_LEFT:
    {
        uiCurIndex = DAT_145a68d50;
        unsigned int uiColumn = uiCurIndex % 12; // Q14: the column within the row, kept for the bytes (the PDB lists no such local); 485 B with it, 491 B spelling the expression inline
        if (uiColumn != 0)
        {
            iDelta = -1;
            if (DAT_143782938 < DAT_145a68e98.size)
            {
                unsigned int uiOffset = uiCurIndex - DAT_145a68e98[DAT_143782938].uiPosition + 1; // Q14: the distance from the word start, kept for the bytes (the PDB lists no such local); 485 B with it, 494 B spelling the distance inline
                iDelta = static_cast<int>(uiOffset);
                if (uiOffset <= uiColumn)
                {
                    iDelta = -static_cast<int>(uiOffset);
                }
                else
                {
                    if (GetColNum(uiCurIndex) == 0)
                        return;
                    iDelta = -181 - static_cast<int>(uiColumn);
                }
            }
        }
        else
        {
            if (uiCurIndex < 0x180 && static_cast<unsigned int>(uiCurIndex * DAT_142d27274 * DAT_142c49180) == 0)
                return;
            iDelta = -181;
        }
        break;
    }

    default:
        return;
    }

    if (iDelta != 0)
        uiCurIndex += iDelta;
    if (iDelta != 0)
    {
        DAT_145a68d46 |= 2;
        DAT_145a68d50 = uiCurIndex;
    }
}
}   // namespace f4m_140bcdb50
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
