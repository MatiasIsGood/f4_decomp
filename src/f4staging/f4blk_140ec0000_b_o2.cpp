// src/f4staging/f4blk_140ec0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x140ecba40
namespace f4m_140ecba40 {
struct Val {
    Val(const Val& o) : v(o.v) {}
    uint32_t v;
};

struct Entry {
    Entry(const Val& _a, float _b) : a(_a), b(_b) {}
    Val a;
    float b;
};

class Array {
public:
    Entry* data;
    void FUN_140ecba40(uint32_t start, uint32_t count, const Val& val, float fval);
};

void Array::FUN_140ecba40(uint32_t start, uint32_t count, const Val& val, float fval)
{
    Entry* p = data + start;
    for (uint32_t i = 0; i < count; ++i) {
        new (p) Entry(val, fval);
        ++p;
    }
}
}   // namespace f4m_140ecba40

// @f4 0x140ecbcb0
namespace f4m_140ecbcb0 {
extern "C" void FUN_140ee46e0();
extern "C" void FUN_140ed39b0(void* self, void* fn, bool flag);
extern "C" void FUN_140ecfe50(void* self, void* ptr);

extern "C" void FUN_140ecbcb0(void* self, void* other)
{
    if (self == other) {
        return;
    }
    FUN_140ed39b0(reinterpret_cast<uint8_t*>(other) + 8, reinterpret_cast<void*>(&FUN_140ee46e0), true);
    void* tmp = other;
    FUN_140ecfe50(reinterpret_cast<uint8_t*>(self) + 8, &tmp);
}
}   // namespace f4m_140ecbcb0

// @f4 0x140ecbd00
namespace f4m_140ecbd00 {
class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140ecbd00Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::SetAllocSize)
bool FUN_141b10f40(BSTArrayBase* base, Unknown140ecbd00Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
class Unknown140ecbd00Handle {
public:
    Unknown140ecbd00Handle(const Unknown140ecbd00Handle& arHandle) : iBits(arHandle.iBits) {}
    Unknown140ecbd00Handle& operator=(const Unknown140ecbd00Handle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    uint32_t iBits;
};

// A position in an array.
class Unknown140ecbd00Iterator {
public:
    explicit Unknown140ecbd00Iterator(Unknown140ecbd00Handle* item) : item(item) {}
    Unknown140ecbd00Handle& operator*() const { return *item; }
    Unknown140ecbd00Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140ecbd00Iterator& other) const { return item != other.item; }

    Unknown140ecbd00Handle* item;
};

// A BSTArray of reference handles on the scrap heap.  src: PC_PDB_2019 BSScrapArray
class Unknown140ecbd00ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown140ecbd00Handle& operator[](uint32_t index) { return static_cast<Unknown140ecbd00Handle*>(pBuffer)[index]; }

    // src: f4decomp_symbols.json (BSTArray<BSPointerHandle<TESObjectREFR,...>,BSScrapArrayAllocator>::SetSize)
    bool FUN_140d13840(uint32_t auiSize);
};

// A BSTArray of reference handles on the heap allocator.  src: PC_PDB_2019 0x140ecbd00
class Unknown140ecbd00Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140ecbd00Iterator begin()
    {
        Unknown140ecbd00Handle* first = nullptr;
        if (size) {
            first = static_cast<Unknown140ecbd00Handle*>(data);
        }
        return Unknown140ecbd00Iterator(first);
    }
    Unknown140ecbd00Iterator end()
    {
        Unknown140ecbd00Handle* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140ecbd00Handle*>(data) + size;
        }
        return Unknown140ecbd00Iterator(last);
    }

    // Copies every handle of this array into arDestArray; false when arDestArray cannot grow.
    bool FUN_140ecbd00(Unknown140ecbd00ScrapArray& arDestArray);
};

bool Unknown140ecbd00Array::FUN_140ecbd00(Unknown140ecbd00ScrapArray& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        arDestArray.FUN_140d13840(size);
        return true;
    } else {
        if (arDestArray.uiAllocSize < size) {
            Unknown140ecbd00Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &arDestArray;
            if (!FUN_141b10f40(&arDestArray, functor, arDestArray.uiAllocSize, size, sizeof(Unknown140ecbd00Handle))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown140ecbd00Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.uiAllocSize, sizeof(Unknown140ecbd00Handle));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown140ecbd00Handle(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140ecbd00

// @f4 0x140ecbe90
namespace f4m_140ecbe90 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140ecbe90(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140ecbe90

// @f4 0x140ecbee0
namespace f4m_140ecbee0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ecbee0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ecbee0

// @f4 0x140ecbf30
namespace f4m_140ecbf30 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140ecbf30(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140ecbf30

// @f4 0x140ecbf80
namespace f4m_140ecbf80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ecbf80(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ecbf80

// @f4 0x140ecbfd0
namespace f4m_140ecbfd0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140ecbfd0(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140ecbfd0
