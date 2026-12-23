// src/f4staging/f4blk_140bc0000_b_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x140bcbdd0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140bcbdd0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140bcbdd0 (function name and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and layout names of the
// stand-in types; untouched ranges are gaps named by their offset)

enum LOCK_LEVEL
{
    LL_UNLOCKED = -1,
    LL_EASY = 0,
    LL_AVERAGE = 1,
    LL_HARD = 2,
    LL_VERYHARD = 3,
    LL_REQUIRES_KEY = 4,
    LL_INACCESSIBLE = 5,
    LL_TERMINAL = 6,
    LL_BARRED = 7,
    LL_CHAINED = 8,
    LL_COUNT = 9
};

class TESObjectREFR;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
// src: PDB 1.10.155 (struct OBJ_REFR: the size)
struct OBJ_REFR
{
    unsigned char unknown000[0x30];
};

// src: PDB 1.10.155 (class TESObject: its base in TESForm)
class TESObject : public TESForm
{
public:
};

// src: PDB 1.10.155 (class TESBoundObject: its base and the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (class TESObjectACTI: its base and the size, 0x148)
class TESObjectACTI : public TESBoundObject
{
public:
    unsigned char unknown068[0xe0];
};

// src: PDB 1.10.155 (class TESFurniture: its base and the size, 0x1a0)
class TESFurniture : public TESObjectACTI
{
public:
    struct EntryPointData;
    unsigned char unknown148[0x58];
};

// src: PDB 1.10.155 (class BGSTerminal: its base, GetHackDifficultyLockLevel and the size, 0x1e0)
class BGSTerminal : public TESFurniture
{
public:
    struct BodyTextItem;
    struct MenuItem;

    LOCK_LEVEL GetHackDifficultyLockLevel(TESObjectREFR* apRef);

    unsigned char unknown1a0[0x40];
};

// src: PDB 1.10.155 (class TESObjectREFR: its base in TESForm, the members after it, the size 0x110;
// the untouched base range is a gap named by its offset; GetFormID is TESForm's accessor in the PDB,
// declared here because the kit's TESForm does not declare it)
class TESObjectREFR : public TESForm
{
public:
    unsigned int GetFormID() const { return iFormID; }

    unsigned char unknown020[0x98];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    unsigned char unknown100[0x8];
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

// src: PDB 1.10.155 (class template NiPointer: the member and the conversion and dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) {}
    ~NiPointer() {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class BSFixedStringCS: the member and QString, the size 0x8)
class BSFixedStringCS
{
public:
    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (FixedLengthMemoryManagementPol: the member buffer, the constructor, the
// destructor and Deallocate)
template <class T, int CAPACITY>
class FixedLengthMemoryManagementPol
{
protected:
    FixedLengthMemoryManagementPol() {}
    ~FixedLengthMemoryManagementPol() {}
    void Deallocate(T*& arpArray) { arpArray = 0; }

public:
    T pMemberString[CAPACITY];
};

// src: PDB 1.10.155 (DynamicMemoryManagementPol: Allocate and Deallocate)
template <class T, int MAXLEN>
class DynamicMemoryManagementPol
{
protected:
    unsigned __int64 Allocate(unsigned __int64 uiSize, T*& arpArray);
    void Deallocate(T*& arpArray)
    {
        delete[] arpArray;
        arpArray = 0;
    }
};

// src: PDB 1.10.155 (class template BSStringT over its memory policy: the members, the constructor,
// the destructor, QString and operator+=)
template <class T, int CAPACITY, template <class, int> class TMemoryPolicy>
class BSStringT : private TMemoryPolicy<T, CAPACITY>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString)
            TMemoryPolicy<T, CAPACITY>::Deallocate(pString);
    }

    const T* QString() const { return pString ? pString : ""; }
    BSStringT& operator+=(const T* apString);

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (class template BSStaticStringT and its constructor)
template <int CAPACITY>
class BSStaticStringT : public BSStringT<char, CAPACITY, FixedLengthMemoryManagementPol>
{
public:
    BSStaticStringT() {}
};

namespace GamePlayFormulas
{
    unsigned int GetHackingWordLength(LOCK_LEVEL aeLockLevel, bool abHighEnd);
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int aMax);
}

namespace HackingGame
{
    // src: PDB 1.10.155 (struct WordMapping: the members, the size 0x10)
    struct WordMapping
    {
        BSFixedStringCS strWord;
        unsigned int uiPosition;
        bool bRemoved;
    };

    void Reset();
    void ChooseGameWords();

    template <int CAPACITY>
    void MakeHexString(unsigned __int64 auiMemAddress, BSStaticStringT<CAPACITY>& arStringOUT);
}

// src: PDB 1.10.155 (globals the shared map does not name, read and written through their addresses)
extern NiPointer<TESObjectREFR> DAT_145a68e40;  // TerminalMenuUtils::spTerminalRef
extern BGSTerminal* DAT_145a68c38;  // TerminalMenuUtils::pTerminalObj
extern unsigned int DAT_145a68d54;  // HackingGame::uiWordSize
extern BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator> DAT_145a68e98;  // HackingGame::GameWordMap
extern BSStringT<char, -1, DynamicMemoryManagementPol> DAT_145a68ee0;  // HackingGame::strGameBoard
extern unsigned int DAT_145a68f40;  // the function-local static uiGarbageSize
extern unsigned int DAT_145a68f44;  // its guard
extern const char DAT_142d26a60[];  // the garbage characters

namespace HackingGame
{
    // src: PC_PDB_2019 0x140bcbdd0
    void GenerateGameBoard()
    {
        if ((DAT_145a68f44 & 1) == 0)
        {
            DAT_145a68f44 |= 1;
            DAT_145a68f40 = 30;
        }

        Reset();
        DAT_145a68d54 = GamePlayFormulas::GetHackingWordLength(
            DAT_145a68c38->GetHackDifficultyLockLevel(DAT_145a68e40),
            (DAT_145a68e40->GetFormID() & 1) != 0);
        ChooseGameWords();

        unsigned __int64 uiSeed = reinterpret_cast<unsigned __int64>(static_cast<TESObjectREFR*>(DAT_145a68e40));
        char strSmallBuffer[2] = { ' ', 0 };
        char strLargeBuffer[2] = { ' ', 0 };
        char tempChar[2] = "";
        unsigned int uiWordIndex = 0;
        BSStaticStringT<21> strboardPiece[16][2];

        unsigned int uiCol = 0;
        unsigned int uiCharIndex = 0;
        // Q14: the first board piece of the current column, kept for the bytes (the PDB lists no such local)
        BSStaticStringT<21>* pColPiece = &strboardPiece[0][0];
        while (uiCharIndex < 0x180)
        {
            for (unsigned int uiRow = 0; uiRow < 16; ++uiRow)
            {
                BSStaticStringT<21>& rPiece = pColPiece[uiRow * 2];
                MakeHexString<21>(uiSeed, rPiece);
                uiSeed += 12;
                rPiece += strSmallBuffer;

                for (unsigned int uiChar = 0; uiChar < 12; ++uiChar)
                {
                    // Q14: the board character, kept for the bytes (the PDB lists no such local)
                    char cChar;
                    if (uiWordIndex < DAT_145a68e98.size)
                    {
                        if (uiCharIndex >= DAT_145a68e98[uiWordIndex].uiPosition + DAT_145a68d54)
                            ++uiWordIndex;
                        if (uiWordIndex < DAT_145a68e98.size &&
                            DAT_145a68e98[uiWordIndex].uiPosition <= uiCharIndex &&
                            uiCharIndex <= DAT_145a68e98[uiWordIndex].uiPosition - 1 + DAT_145a68d54)
                        {
                            // Q14: the chosen word's characters, kept for the bytes (the PDB lists no such local)
                            const char* pcWord = DAT_145a68e98[uiWordIndex].strWord.QString();
                            cChar = pcWord[uiCharIndex - DAT_145a68e98[uiWordIndex].uiPosition];
                        }
                        else
                            cChar = DAT_142d26a60[BSRandom::UnsignedInt(DAT_145a68f40)];
                    }
                    else
                        cChar = DAT_142d26a60[BSRandom::UnsignedInt(DAT_145a68f40)];
                    tempChar[0] = cChar;
                    rPiece += tempChar;
                    ++uiCharIndex;
                }
                rPiece += (uiCol == 1) ? "\n" : strLargeBuffer;
            }
            ++uiCol;
            ++pColPiece;
        }

        for (unsigned int uiRow = 0; uiRow < 16; ++uiRow)
            for (unsigned int uiCol = 0; uiCol < 2; ++uiCol)
                DAT_145a68ee0 += strboardPiece[uiRow][uiCol].QString();
    }
}
}   // namespace f4m_140bcbdd0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
