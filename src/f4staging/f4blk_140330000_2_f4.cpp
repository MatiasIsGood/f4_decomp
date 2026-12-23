// src/f4staging/f4blk_140330000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140332660
namespace f4m_140332660 {
extern const void* const DAT_142c496c8[];

// The allocator functor for the length of one call. When it goes out of scope the functor's destructor
// leaves the table of its base class (BSTArrayBase::IAllocatorFunctor, at DAT_142c496c8) in the object.
template <class Allocator>
struct BSTArrayAllocatorFunctorScope {
    BSTArrayAllocatorFunctorScope(Allocator* allocator) : functor(allocator) {}
    ~BSTArrayAllocatorFunctorScope() { *reinterpret_cast<const void* const**>(&functor) = DAT_142c496c8; }

    BSTArrayAllocatorFunctor<Allocator> functor;
};

// The engine's dynamic array.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(data); }
    const T* GetData() const { return static_cast<const T*>(data); }
    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int uiIndex) const { return GetData()[uiIndex]; }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    // Makes room for one more element and returns its index, or -1 when the array could not grow.
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctorScope<Allocator> scope(this);
        unsigned int uiIndex = capacity;
        uiIndex = BSTArrayBase::AddUninitialized(scope.functor, uiIndex, sizeof(T));
        return uiIndex;
    }

    unsigned int Add(const T& arValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF) {
            new (GetData() + uiIndex) T(arValue);
        }
        return uiIndex;
    }
};

class TESObjectARMA;

class TESObjectARMO {
public:
    // The values of one armor instance.
    struct InstanceData {
        const InstanceData& operator=(const InstanceData& arOther);

        char unk00[0x58];
    };

    // One of the armor's models, with the index it is attached at.
    struct ArmorAddon {
        unsigned short usIndex;
        TESObjectARMA* pArmorAddon;
    };

    void CopyHelper(TESObjectARMO* apCopy);

    char unk000[0x250];
    InstanceData Data;
    BSTArray<ArmorAddon> ModelArray;
};

// src: PC_PDB_2019 0x140332660
void TESObjectARMO::CopyHelper(TESObjectARMO* apCopy)
{
    Data = apCopy->Data;
    ModelArray.Clear();
    for (unsigned int i = 0; i < apCopy->ModelArray.GetSize(); ++i) {
        ModelArray.Add(apCopy->ModelArray[i]);
    }
}
}   // namespace f4m_140332660
