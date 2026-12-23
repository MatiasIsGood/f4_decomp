// src/f4staging/f4blk_140020000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14002e3f0
namespace f4m_14002e3f0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The allocator of a BSTSmallArray with 8 bytes of local storage: the top bit of the capacity says the items sit in
// the local storage.  src: RTTI (BSTSmallArrayHeapAllocator<8>)
struct Unknown14002e3f0Allocator {
    uint32_t capacity;
    union {
        void* data;
        const char* local;
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown14002e3f0Functor {
    const void* const* vtable;
    Unknown14002e3f0Allocator* allocator;
};

// A BSTSmallArray<BSFixedString, 1>.
struct Unknown14002e3f0Array {
    BSFixedString* Data()
    {
        BSFixedString* items;
        if (allocator.capacity & 0x80000000) {
            items = reinterpret_cast<BSFixedString*>(&allocator.local);
        } else {
            items = static_cast<BSFixedString*>(allocator.data);
        }
        return items;
    }

    uint32_t FUN_14002e3f0(const BSFixedString& string);

    Unknown14002e3f0Allocator allocator;
    BSTArrayBase base;
};

// Appends a copy of string; returns its index, or -1 when there is no room.
uint32_t Unknown14002e3f0Array::FUN_14002e3f0(const BSFixedString& string)
{
    Unknown14002e3f0Functor functor;
    functor.vtable = DAT_142c4b9d0;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(BSFixedString));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (&Data()[index]) BSFixedString(string);
    }
    return index;
}
}   // namespace f4m_14002e3f0

// @f4 0x14002e8e0
namespace f4m_14002e8e0 {
class BSFixedString;
extern void FUN_141b41e60(BSFixedString*);
extern void FUN_141b10fc0(BSTArrayBase*);
class BSTSmallArrayHeapAllocatorCore;
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore* self);

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() { FUN_141b41e60(this); }
};
class BSTSmallArrayHeapAllocatorCore {
protected:
    unsigned capacity;
};
template<class T, unsigned Count>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore {
    union {
        T* heap;
        unsigned char local[sizeof(T) * Count];
    };
    BSTArrayBase elements;
    T* GetData() { return capacity >> 31 ? reinterpret_cast<T*>(local) : heap; }
public:
    ~BSTSmallArray() {
        if (GetData()) {
            unsigned size = elements.size;
            T* item = GetData();
            if (size) {
                size_t remaining = size;
                do {
                    item->~T();
                    ++item;
                } while (--remaining);
            }
            FUN_141b11be0(this);
            elements.size = 0;
        }
        FUN_141b10fc0(&elements);
    }
};
struct ImportantEventData {
    BSFixedString EventName;
    BSTSmallArray<BSFixedString, 1> ClipGeneratorNameA;
    bool bMotionDriven;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14002e8e0
void BSTArray<ImportantEventData, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ImportantEventData* item = static_cast<ImportantEventData*>(data) + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~ImportantEventData();
            ++item;
        } while (--remaining);
    }
}
}   // namespace f4m_14002e8e0
