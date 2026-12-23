// src/f4staging/f4blk_140a00000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140a0a030
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140a0a030 {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pItem = static_cast<T*>(Allocator::data) + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct ActiveEffectIcon
{
    uint32_t uiIcon;     // the icon's bit index
    uint32_t eSource;    // which of the four icon sets holds it
};

class PlayerActiveEffectIcons
{
public:
    void GetIconArray(BSScrapArray<ActiveEffectIcon>& arIcons) const;

    uint64_t uiIconFlags[4];
};

// src: PC_PDB_2019 0x140a0a030
void PlayerActiveEffectIcons::GetIconArray(BSScrapArray<ActiveEffectIcon>& arIcons) const
{
    uint64_t uiAll = 0;
    for (uint32_t i = 0; i < 4; ++i)
        uiAll |= uiIconFlags[i];
    ActiveEffectIcon kIcon;
    for (uint32_t i = 0; i < 64; ++i)
    {
        uint64_t uiBit = 1ull << i;
        if (uiAll & uiBit)
        {
            kIcon.uiIcon = i;
            for (uint32_t j = 0; j < 4; ++j)
            {
                if (uiIconFlags[j] & uiBit)
                    kIcon.eSource = j;
            }
            arIcons.Add(kIcon);
        }
    }
}
}   // namespace f4m_140a0a030
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
