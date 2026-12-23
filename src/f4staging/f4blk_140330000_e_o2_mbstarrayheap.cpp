// src/f4staging/f4blk_140330000_e_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "ENUM_FORM_ID.h"
#include "BSTArray_inst.h"

// @f4 0x14033ef50
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_14033ef50 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// The form types used here (values from the game's code; the names are reasoned: ENUM_FORM_ID.h has no enumerators yet).
const ENUM_FORM_ID FORM_TYPE_CELL = static_cast<ENUM_FORM_ID>(0x3F);
const ENUM_FORM_ID FORM_TYPE_WORLDSPACE = static_cast<ENUM_FORM_ID>(0x4A);

// Only the cell flags are modelled (bit 0: interior; the offset is from the game's code, the names are reasoned).
class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char          unk20[0x20];
    unsigned char cCellFlags;   // 0x40
};

class TESObjectDOOR : public TESForm
{
public:
    bool RandomlyTeleportsTo(TESForm* apSpace);

    char                                      unk020[0x118];
    BSTArray<TESForm*, BSTArrayHeapAllocator> RandomTeleports;   // 0x138 (layout from the 2019 PC symbols)
};

// Index of the first item equal to the given one, or -1 (the array's inline search).
template <class T, class A>
inline unsigned int FindIndexOf(BSTArray<T, A>& arArray, const T& arItem)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (static_cast<T*>(arArray.QBuffer())[i] == arItem)
            uiIndex = i;
    }
    return uiIndex;
}

// The form's type as the game's enum (an inline accessor; its name is reasoned, the map has no copy of it).
inline ENUM_FORM_ID GetFormType(const TESForm* apForm)
{
    return static_cast<ENUM_FORM_ID>(apForm->cFormType);
}

// src: PC_PDB_2019 0x14033ef50
bool TESObjectDOOR::RandomlyTeleportsTo(TESForm* apSpace)
{
    bool bResult = false;
    if (apSpace)
    {
        switch (GetFormType(apSpace))
        {
        case FORM_TYPE_CELL:
            if (!static_cast<TESObjectCELL*>(apSpace)->IsInterior())
                break;
        case FORM_TYPE_WORLDSPACE:
            bResult = FindIndexOf(RandomTeleports, apSpace) != 0xFFFFFFFF;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_14033ef50
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
