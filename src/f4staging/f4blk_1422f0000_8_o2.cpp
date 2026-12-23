// src/f4staging/f4blk_1422f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422f8e10
namespace f4m_1422f8e10 {
namespace Scaleform {
namespace GFx {
namespace TextKeyMap {
struct KeyMapEntry {
    unsigned int Action;
    unsigned int KeyCode;
    unsigned int SpecKeysPressed;
    unsigned int mState;
};
}
}
template<class T, int N> struct AllocatorGH {};
struct ArrayDefaultPolicy {};

template<class T, class A, class P>
struct ArrayData {
    T* Data;
    unsigned __int64 Size;
    void Resize(unsigned __int64);
};

template<class T>
struct ArrayBase {
    T Data;
    void InsertAt(unsigned __int64 index, Scaleform::GFx::TextKeyMap::KeyMapEntry const& val);
};
}

void __cdecl FUN_142936d6e(void* dst, const void* src, unsigned __int64 n);

// src: PC_PDB_2019 0x1422f8e10
void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy> >::InsertAt(unsigned __int64 index, Scaleform::GFx::TextKeyMap::KeyMapEntry const& val)
{
    Data.Resize(Data.Size + 1);
    unsigned __int64 size = Data.Size;
    if (index < size - 1) {
        FUN_142936d6e(Data.Data + index + 1, Data.Data + index, (size - index - 1) * sizeof(Scaleform::GFx::TextKeyMap::KeyMapEntry));
    }
    Scaleform::GFx::TextKeyMap::KeyMapEntry* dest = Data.Data + index;
    if (dest) *dest = val;
}
}   // namespace f4m_1422f8e10

// @f4 0x1422f8ec0
namespace f4m_1422f8ec0 {
// Empty stub: returns immediately without touching any state.
void FUN_1422f8ec0() {
}
}   // namespace f4m_1422f8ec0
