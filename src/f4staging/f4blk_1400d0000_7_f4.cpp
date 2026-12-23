// src/f4staging/f4blk_1400d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1400d7f40
namespace f4m_1400d7f40 {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400d7f40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESForm;

// A pair of values.  src: PC_PDB_2019 BSTTuple<BSFixedString,TESForm*>
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// BSTArray<BSTTuple<BSFixedString,TESForm*>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown1400d7f40Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSTTuple<BSFixedString,TESForm*>, BSTArrayHeapAllocator>::Add.  src: PC_PDB_2019 0x1400d7f40
    uint32_t FUN_1400d7f40(const BSTTuple<BSFixedString, TESForm*>& aValue);
};

uint32_t Unknown1400d7f40Array::FUN_1400d7f40(const BSTTuple<BSFixedString, TESForm*>& aValue)
{
    Unknown1400d7f40Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSTTuple<BSFixedString, TESForm*>));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<BSTTuple<BSFixedString, TESForm*>*>(data) + index) BSTTuple<BSFixedString, TESForm*>(aValue);
    }
    return index;
}
}   // namespace f4m_1400d7f40
