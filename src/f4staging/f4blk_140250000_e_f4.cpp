// src/f4staging/f4blk_140250000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14025e360
namespace f4m_14025e360 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14025e360Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

namespace NVFlex {

struct DebrisTemplate;

// A BSTArray<DebrisTemplate*>.  src: PC_PDB_2019 (BSTArray<NVFlex::DebrisTemplate*> copy constructor)
struct Unknown14025e360TemplateArray {
    Unknown14025e360TemplateArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Unknown14025e360TemplateArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140260820(Unknown14025e360TemplateArray* array, const Unknown14025e360TemplateArray& other);

// A BSTArray<BSTArray<DebrisTemplate*>>.
struct Unknown14025e360Array {
    Unknown14025e360TemplateArray* Data() const { return static_cast<Unknown14025e360TemplateArray*>(allocator.data); }

    void Add(const Unknown14025e360TemplateArray& item)
    {
        Unknown14025e360Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown14025e360TemplateArray));
        functor.vtable = DAT_142c496c8;
        Unknown14025e360TemplateArray* slot = Data() + index;
        if (slot) {
            FUN_140260820(slot, item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown14025e360Array DAT_1458e10e8;

void LoadDebrisPrefs();
void InitDebris();

// Fills the debris template table with 24 empty template lists, then loads the debris preferences.
// src: PC_PDB_2019 0x14025e360
void InitDebris()
{
    for (int i = 0; i < 24; ++i) {
        Unknown14025e360TemplateArray empty;
        DAT_1458e10e8.Add(empty);
    }
    LoadDebrisPrefs();
}

}
}   // namespace f4m_14025e360
