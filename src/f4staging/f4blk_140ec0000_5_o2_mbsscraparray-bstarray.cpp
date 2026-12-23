// src/f4staging/f4blk_140ec0000_5_o2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "TESForm.h"

// @f4 0x140ec5440
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140ec5440 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140ec5440 (function name, parameter)
// src: PDB 1.10.155 (class, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (class, members, the methods called)
class TES
{
public:
    bool IsCellLoaded(class TESObjectCELL* apCell, bool abLoad);
    void MoveInteriorCellToBufferPosition(TESObjectCELL* apCell, unsigned int auiIndex);
    void PreloadInterior(TESObjectCELL* apCell);
    void RemoveCellFromInteriorBuffer(TESObjectCELL* apCell);

    uint8_t unknown000[0x138];
};

// src: PDB 1.10.155 (class, member, the method called)
class ExteriorCellLoader
{
public:
    void TryCancelInterior(unsigned int auiFormID);

    uint8_t unknown000[0x38];
};

// a .data global with no name in the shared map: the game world (tes, src: PDB 1.10.155)
extern TES* DAT_145aa4288;

// a .data global with no name in the shared map: the exterior loader (pExteriorCellLoader, src: PDB 1.10.155)
extern ExteriorCellLoader* DAT_1459d66b0;

// src: PDB 1.10.155 (base, member; the size, 0xf0)
class TESObjectCELL : public TESForm
{
public:
    bool GetPersistentCell() const { return (sCellFlags & 1) != 0; }

    uint8_t unknown020[0x20];
    unsigned short sCellFlags;  // 40
    uint8_t unknown042[0xae];
};


template <class T, class TAllocator>
class BSTArray;

// src: PDB 1.10.155 (class template over the kit's allocator and base: operator[] and Add)
template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    unsigned int Add(const T& arItem);
};

// @f4-second-body 0x140109130
template <class T>
unsigned int BSTArray<T, BSScrapArrayAllocator>::Add(const T& arItem)
{
    unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), this->QAllocSize(), sizeof(T));
    if (uiIndex != 0xffffffff)
        new (static_cast<T*>(this->data) + uiIndex) T(arItem);
    return uiIndex;
}

// src: PDB 1.10.155 (base; the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};


// src: PDB 1.10.155 (struct template, the equality call)
template <class TFirst, class TSecond>
struct ArrayEqualFunctor
{
    bool operator()(const TFirst& arLeft, const TSecond& arRight) const { return arLeft == arRight; }
};

// src: PDB 1.10.155 (function templates Find over a BSTArray, with their parameters)
template <class T, class TFunctor, class TAllocator, class TValue>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TValue& arValue, unsigned int aiStartIndex,
                  const TFunctor& arFunctor)
{
    unsigned int uiIndex = 0xffffffff;
    unsigned int uiElement = aiStartIndex;
    for (; uiElement < arArray.QSize() && uiIndex == 0xffffffff; ++uiElement)
    {
        if (arFunctor(arArray[uiElement], arValue)) uiIndex = uiElement;
    }
    return uiIndex;
}

template <class T, class TAllocator, class TValue>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TValue& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<T, TValue>());
}

// The lambda of PlayerCharacter::PreloadLinkedAreas, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda type, the captures in order)
struct lambda_419f76bc90a632146dd129c2b9430481
{
    BSScrapArray<TESObjectCELL*>& cellA;
    unsigned int& uiintindex;
    unsigned int& uimaxints;

    void operator()(TESObjectCELL* apInt) const;
};

// src: PC_PDB_2019 0x140ec5440
void lambda_419f76bc90a632146dd129c2b9430481::operator()(TESObjectCELL* apInt) const
{
    if (apInt && apInt->GetPersistentCell() && Find(cellA, apInt) == 0xffffffff)
    {

        if (uiintindex < uimaxints)
        {
            if (DAT_145aa4288->IsCellLoaded(apInt, false))
                DAT_145aa4288->MoveInteriorCellToBufferPosition(apInt, uiintindex);
            else
                DAT_145aa4288->PreloadInterior(apInt);

            cellA.Add(apInt);
            ++uiintindex;
        }
        else
        {
            DAT_1459d66b0->TryCancelInterior(apInt->iFormID);
            if (DAT_145aa4288->IsCellLoaded(apInt, false))
                DAT_145aa4288->RemoveCellFromInteriorBuffer(apInt);
        }
    }
}
}   // namespace f4m_140ec5440
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
