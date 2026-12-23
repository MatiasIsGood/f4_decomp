// src/f4staging/f4blk_140cf0000_6_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>

// @f4 0x140cf6800
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140cf6800 {
// Source: disassembly of 0x140cf6800 (port of the twin 0x1412a5600 shape; Set body as in the twin's match) + PC_PDB_2019 facts: pdb_function name, params and locals (ptokContext, buff),
// pdb_class BSStringT<char,-1,DynamicMemoryManagementPol> layout; shared BSTArray.h / MemoryManager.h; map callee names.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 DynamicMemoryManagementPol<char,-1> (empty policy base)
template <class T, int N>
class DynamicMemoryManagementPol {
protected:
    uint64_t Allocate(uint64_t auiCount, T*& arpString);   // src: PC_PDB_2019 DynamicMemoryManagementPol::Allocate (map name, 0x140043110)
    // src: reasoned (the policy's release of a string block, the pair of PC_PDB_2019 DynamicMemoryManagementPol::Allocate)
    void Free(T* apString) { MemoryManager::Instance().Deallocate(apString, false); }
};

// @f4-second-body 0x140043110
// src: PC_PDB_2019 DynamicMemoryManagementPol::Allocate (body from the game's disassembly of 0x140043110)
template <class T, int N>
uint64_t DynamicMemoryManagementPol<T, N>::Allocate(uint64_t auiCount, T*& arpString)
{
    if (auiCount > (uint64_t)N)
        auiCount = (uint64_t)N;
    T* pString = static_cast<T*>(MemoryManager::Instance().Allocate(auiCount, 0, false));   // src: reasoned (the new block)
    arpString = pString;
    return pString ? auiCount : 0;
}

// src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol> (bscore/bsstring.h:459, 16 bytes)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N> {
public:
    BSStringT(const T* apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
    BSStringT(BSStringT&& arString) : sLen(arString.sLen)
    {
        unsigned short usMaxLen = arString.sMaxLen;   // src: reasoned (the taken max length); Q14: held so the source is cleared before the copy is stored, as the game's store order shows
        arString.sLen = 0;
        arString.sMaxLen = 0;
        sMaxLen = usMaxLen;
        T* pTaken = arString.pString;   // src: reasoned (the taken buffer); Q14: same store order
        arString.pString = 0;
        pString = pTaken;
    }
    ~BSStringT()
    {
        if (pString) {
            this->Free(pString);
            pString = 0;
        }
    }
    bool Set(const T* apString, uint64_t auiLength);

    T* pString;               // 0x00
    unsigned short sLen;      // 0x08
    unsigned short sMaxLen;   // 0x0a
};

// src: PC_PDB_2019 bscore/bstarray.h:255 (BSTArray<T, Allocator> : Allocator, BSTArrayBase; flag-only copy of BSTArray_inst.h)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));   // src: reasoned (index of the new slot)
        new (static_cast<T*>(Allocator::QBuffer()) + uiIndex) T(static_cast<T&&>(arItem));
        return uiIndex;
    }
    void Clear(bool abFreeMemory)
    {
        if (Allocator::QBuffer()) {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiStartIndex, uint32_t auiCount)
    {
        if (auiCount) {
            T* pItem = static_cast<T*>(Allocator::QBuffer()) + auiStartIndex;   // src: reasoned (the item being destroyed)
            for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
                pItem->~T();
        }
    }
};

// src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>::Set (map name of 0x140044040), body from its disassembly
// @f4-second-body 0x140044040
template <class T, int N, template <class, int> class Pol>
bool BSStringT<T, N, Pol>::Set(const T* apString, uint64_t auiLength)
{
    uint64_t uiLen = apString ? strlen(apString) : 0;   // src: reasoned (length of the new text)
    if (!auiLength)   // Q14: the length parameter reused as the wanted size, branch order as in the game
        auiLength = uiLen + 1;
    else
        ++auiLength;
    uint64_t uiSize = auiLength;   // src: reasoned (bytes wanted, the null included)
    T* pOldString = pString;   // src: reasoned (the buffer before a reallocation, freed after the copy)
    if (uiSize > sMaxLen) {
        uint64_t uiAllocated = this->Allocate(uiSize, pString);   // src: reasoned (bytes the policy gave back)
        sMaxLen = (unsigned short)(uiAllocated <= 0xffff ? uiAllocated : 0xffff);   // Q14: clamp written in the game's compare order
        if (sMaxLen < uiSize)
            uiSize = sMaxLen;
    }
    if (uiSize <= uiLen)
        uiLen = uiSize - 1;
    if (pString) {
        if (apString) {
            if (sMaxLen >= 1) {
                uint64_t uiDestSize = sMaxLen < uiLen ? sMaxLen : uiLen;   // src: reasoned (the size passed to the copy)
                if (apString + uiLen > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLen);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLen);
                pString[uiLen] = 0;
                sLen = (unsigned short)(uiLen <= 0xffff ? uiLen : 0xffff);
            } else {
                sLen = 0;
            }
        } else if (uiSize) {
            *pString = 0;
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
        if (pOldString != pString && pOldString)
            this->Free(pOldString);
    }
    return uiLen != 0;
}

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;   // src: reasoned (short name for the PDB string type)

extern "C" const char DAT_142c4bb83[];

namespace BSStringUtilities {
template <class String, class Allocator>
void Split(const char* apString, const char* apSplitOn, BSTArray<String, Allocator>& arSplitStrings, bool abAllowEmptyFields);

// src: PC_PDB_2019 0x140cf6800
template <>
void Split<BSString, BSScrapArrayAllocator>(const char* apString, const char* apSplitOn, BSTArray<BSString, BSScrapArrayAllocator>& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t uiLen = (uint32_t)strlen(apString) + 1;   // src: reasoned (buffer length, null included)
    MemoryManager::AutoScrapBuffer buff(uiLen, 8);
    char* pBuffer = static_cast<char*>(buff.pPtr);   // src: reasoned (the scrap copy that strtok_s cuts up)
    strcpy_s(pBuffer, uiLen, apString);
    arSplitStrings.Clear(true);

    if (abAllowEmptyFields && uiLen > 1 && apSplitOn && *apString == *apSplitOn)
        arSplitStrings.Add(BSString(DAT_142c4bb83));

    char* ptokContext = 0;
    for (char* pToken = strtok_s(pBuffer, apSplitOn, &ptokContext); pToken; pToken = strtok_s(0, apSplitOn, &ptokContext)) {   // src: reasoned (the current token)
        arSplitStrings.Add(BSString(pToken));
        if (abAllowEmptyFields) {
            for (; *ptokContext && strchr(apSplitOn, *ptokContext); ++ptokContext) {
                *ptokContext = 0;
                arSplitStrings.Add(BSString(ptokContext));
            }
        }
    }

    if (abAllowEmptyFields && uiLen > 1 && strchr(apSplitOn, apString[uiLen - 2]))
        arSplitStrings.Add(BSString(DAT_142c4bb83));
}
}
}   // namespace f4m_140cf6800
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
