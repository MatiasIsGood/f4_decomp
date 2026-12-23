// src/f4staging/f4blk_140cf0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140cfa9c0
namespace f4m_140cfa9c0 {
class ScrapArray_140cfa9c0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct BSStringT_140cfa9c0
{
    char* pString;              // 0x00
    uint16_t sLen;              // 0x08
    uint16_t sMaxLen;           // 0x0a
    BSStringT_140cfa9c0(const BSStringT_140cfa9c0& src);
};

extern const char DAT_142c4bb83[];
bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);
bool FUN_140044040(BSStringT_140cfa9c0* self, const char* str, uint64_t maxLen);

inline BSStringT_140cfa9c0::BSStringT_140cfa9c0(const BSStringT_140cfa9c0& src)
    : pString(0), sLen(0), sMaxLen(0)
{
    FUN_140044040(this, src.pString ? src.pString : DAT_142c4bb83, 0);
}

bool FUN_140cfa9c0(ScrapArray_140cfa9c0* array, uint32_t index, const BSStringT_140cfa9c0* value)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    bool ok = FUN_141b10e10(&array->base, functor, data, capacity, index, 0x10);
    if (ok) {
        BSStringT_140cfa9c0* slot = &((BSStringT_140cfa9c0*)array->data)[index];
        if (slot)
            new (slot) BSStringT_140cfa9c0(*value);
    }
    return ok;
}
}   // namespace f4m_140cfa9c0
