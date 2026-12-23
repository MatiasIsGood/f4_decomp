// src/f4staging/f4blk_1400d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x1400dd160
namespace f4m_1400dd160 {
struct IntegerArray
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void Clear()
    {
        if (entries)
            count = 0;
    }

    bool FUN_1400dd160(uint32_t requested);
};

bool FUN_141b10ff0(IntegerArray* array, uint32_t capacity, uint32_t stride);
bool FUN_141b11070(IntegerArray* array, uint32_t capacity, uint32_t count,
                   uint32_t insertAt, uint32_t insertCount, uint32_t stride);

bool IntegerArray::FUN_1400dd160(uint32_t requested)
{
    bool success = true;
    if (requested == 0)
    {
        Clear();
    }
    else if (requested == count)
    {
        success = requested == count;
    }
    else if (requested > capacity)
    {
        success = capacity == 0
            ? FUN_141b10ff0(this, requested, sizeof(*entries))
            : FUN_141b11070(this, requested, count, 0, 0, sizeof(*entries));
    }

    if (success)
        count = requested;
    return success;
}
}   // namespace f4m_1400dd160

// @f4 0x1400dd1f0
namespace f4m_1400dd1f0 {
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<float, BSTArrayHeapAllocator>
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool FloatArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 4  /* sizeof(float) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 4  /* sizeof(float) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1400dd1f0

// @f4 0x1400dd280
namespace f4m_1400dd280 {
struct BGSKeyword;  // BGSKeyword
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSKeyword*, BSScrapArrayAllocator>
struct BGSKeywordPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSKeywordPtrArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, sizeof(BGSKeyword*));
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, sizeof(BGSKeyword*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1400dd280

// @f4 0x1400dd310
namespace f4m_1400dd310 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1400dd310 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1400dd310(PointerArray_1400dd310* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1400dd310

// @f4 0x1400dd3a0
namespace f4m_1400dd3a0 {
struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSKeywordBoolArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1400dd3a0

// @f4 0x1400dd430
namespace f4m_1400dd430 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

bool FUN_141b10ff0(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTTuple<BSFixedString, BSFixedString> StringPair;

// src: PC_PDB_2019 0x1400dd430
template <>
bool BSTArray<StringPair, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            StringPair* it = (StringPair*)data;
            uint32_t n = size;
            if (n) {
                size_t i = n;
                do {
                    it->~StringPair();
                    ++it;
                } while (--i);
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = FUN_141b10ff0(this, aiNewSize, sizeof(StringPair));
            else
                ok = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(StringPair));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_1400dd430

// @f4 0x1400dd530
namespace f4m_1400dd530 {
class TESQuest;
class BGSRefAlias;
class TESPackage;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray;

struct BGSRefAliasInstanceData
{
    ~BGSRefAliasInstanceData() {}

    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pInstancedPackagesA;
};

void FUN_1400d9150(void* apArray, unsigned int auiStart, unsigned int auiCount);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = static_cast<T*>(data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }

    void Clear()
    {
        if (data != 0)
        {
            DestructItems(0, size);
            size = 0;
        }
    }

    bool SetSize(unsigned int aiNewSize);
};

// src: PC_PDB_2019 0x1400dd530
template <>
bool BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool bSuccess = true;
    if (aiNewSize == 0)
    {
        Clear();
    }
    else if (aiNewSize == size)
    {
        bSuccess = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                bSuccess = Allocate(aiNewSize, sizeof(BGSRefAliasInstanceData));
            else
                bSuccess = Reallocate(aiNewSize, size, 0, 0, sizeof(BGSRefAliasInstanceData));

            if (bSuccess)
                FUN_1400d9150(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            FUN_1400d9150(this, size, aiNewSize - size);
        }
    }

    if (bSuccess)
        size = aiNewSize;

    return bSuccess;
}
}   // namespace f4m_1400dd530

// @f4 0x1400dd5d0
namespace f4m_1400dd5d0 {
struct Array_1400dd5d0 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall FUN_141b10ff0(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall FUN_141b11070(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_1400dd5d0(uint64_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint64_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_1400dd5d0::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, a_newSize, sizeof(uint64_t));
        } else {
            ok = FUN_141b11070(this, a_newSize, size, 0, 0, sizeof(uint64_t));
        }
        if (ok) {
            ConstructRange_1400dd5d0(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_1400dd5d0(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_1400dd5d0

// @f4 0x1400dd6c0
namespace f4m_1400dd6c0 {
extern "C" {
bool __fastcall FUN_141b119a0(void* alloc, uint32_t newCap, uint32_t elemSize, uint32_t localBytes);
bool __fastcall FUN_141b11a60(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize, uint32_t localBytes);
void __fastcall FUN_1400d91c0(void* arr, uint32_t start, uint32_t count);
}

struct Arr_1400dd6c0 {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        uint8_t localBuf[0x10];
        void* heapData;
    };
    uint32_t uiSize;

    void* GetData() { return local ? static_cast<void*>(localBuf) : heapData; }


    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1400dd6c0
bool Arr_1400dd6c0::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (GetData()) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = FUN_141b119a0(this, auiNewSize, 0x10, 0x10);
            } else {
                bResult = FUN_141b11a60(this, auiNewSize, uiSize, 0, 0, 0x10, 0x10);
            }
            if (bResult) {
                FUN_1400d91c0(this, uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            FUN_1400d91c0(this, uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_1400dd6c0

// @f4 0x1400dd780
namespace f4m_1400dd780 {
namespace bst_ss_1400dd780 {

struct SmallAlloc {
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union {
        void* heapData;
        uint64_t inlineData[14];
    };
    __forceinline void* Data() {
        return (capacityAndFlags & 0x80000000u) ? static_cast<void*>(inlineData) : heapData;
    }
    __forceinline uint32_t Capacity() const {
        return capacityAndFlags & 0x7FFFFFFFu;
    }
};

struct Arr {
    SmallAlloc alloc;
    BSTArrayBase base;
};

} // namespace bst_ss_1400dd780

extern "C" bool FUN_141b119a0(bst_ss_1400dd780::SmallAlloc* alloc, uint32_t count, uint32_t itemSize, uint32_t inlineBytes);
extern "C" bool FUN_141b11a60(bst_ss_1400dd780::SmallAlloc* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t inlineBytes);
extern "C" void FUN_1400b2a20(bst_ss_1400dd780::Arr* self, uint32_t startIdx, uint32_t count);
extern "C" void FUN_1400d9200(bst_ss_1400dd780::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool FUN_1400dd780(bst_ss_1400dd780::Arr* self, uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (self->alloc.Data()) {
            FUN_1400b2a20(self, 0, self->base.size);
            self->base.size = 0;
        }
    } else if (newSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        uint32_t cap = self->alloc.Capacity();
        if (newSize > cap) {
            if (cap == 0) {
                ok = FUN_141b119a0(&self->alloc, newSize, 112, 112);
            } else {
                ok = FUN_141b11a60(&self->alloc, newSize, oldSize, 0, 0, 112, 112);
            }
            if (ok) {
                FUN_1400d9200(self, self->base.size, newSize - self->base.size);
            }
        } else if (newSize < oldSize) {
            FUN_1400b2a20(self, newSize, oldSize - newSize);
        } else {
            FUN_1400d9200(self, oldSize, newSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = newSize;
    }
    return ok;
}
}   // namespace f4m_1400dd780

// @f4 0x1400dd860
namespace f4m_1400dd860 {
// src: PC_PDB_2019 0x1400dd860

struct SubgraphHandle {
    uint64_t uiHandle;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(unsigned int auiCount, unsigned int auiItemSize, unsigned int auiAlignment);
    bool Reallocate(unsigned int auiMinCount, unsigned int auiFrontCount, unsigned int auiShiftCount,
                    unsigned int auiBackCount, unsigned int auiItemSize, unsigned int auiAlignment);

    // The block: the inline buffer while the flag bit is set, else the heap pointer.
    void* QBuffer() { return (uiCapacityAndFlags & 0x80000000) ? (void*)&pHeap : pHeap; }

    uint32_t uiCapacityAndFlags;
    void* pHeap;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
};

// Resizes the array, growing the block when needed and default-constructing new items.
template <>
bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8> >::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (QBuffer())
            size = 0;
    } else {
        unsigned int uiOldSize = size;
        if (aiNewSize == uiOldSize) {
            bResult = true;
        } else {
            unsigned int uiCapacity = uiCapacityAndFlags & 0x7fffffff;
            if (aiNewSize > uiCapacity) {
                if (uiCapacity == 0)
                    bResult = Allocate(aiNewSize, 8, 8);
                else
                    bResult = Reallocate(aiNewSize, uiOldSize, 0, 0, 8, 8);
                if (!bResult)
                    goto done;
                ConstructDefaultItems(size, aiNewSize - size);
            } else if (aiNewSize >= uiOldSize) {
                ConstructDefaultItems(uiOldSize, aiNewSize - uiOldSize);
            }
        }
    }
    size = aiNewSize;
done:
    return bResult;
}
}   // namespace f4m_1400dd860

// @f4 0x1400dd920
namespace f4m_1400dd920 {
struct StringHandle;
struct StringArray
{
    StringHandle* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;
};

void FUN_141b41e60(StringHandle* handle);
bool FUN_141b10ff0(StringArray* array, uint32_t capacity, uint32_t stride);
bool FUN_141b11070(StringArray* array, uint32_t capacity, uint32_t used,
                  uint32_t alignment, uint32_t allocationFlags, uint32_t stride);
void FUN_1400b2c20(StringArray* array, uint32_t start, uint32_t count);
void FUN_1400d9310(StringArray* array, uint32_t start, uint32_t count);

struct StringHandle
{
    void* entry;
};

bool FUN_1400dd920(StringArray* array, uint32_t requestedSize)
{
    bool success = true;
    if (requestedSize == 0)
    {
        StringHandle* entry = array->entries;
        if (entry)
        {
            const uint32_t size = array->size;
            if (size)
            {
                size_t remaining = size;
                do
                {
                    FUN_141b41e60(entry);
                    ++entry;
                } while (--remaining);
            }
            array->size = 0;
        }
    }
    else
    {
        const uint32_t size = array->size;
        if (requestedSize == size)
        {
            success = requestedSize == size;
        }
        else
        {
            const uint32_t capacity = array->capacity;
            if (requestedSize > capacity)
            {
                success = capacity == 0
                    ? FUN_141b10ff0(array, requestedSize, sizeof(StringHandle))
                    : FUN_141b11070(array, requestedSize, size, 0, 0, sizeof(StringHandle));
                if (!success)
                    goto finish;
                FUN_1400d9310(array, array->size, requestedSize - array->size);
            }
            else if (requestedSize < size)
            {
                FUN_1400b2c20(array, requestedSize, size - requestedSize);
            }
            else
            {
                FUN_1400d9310(array, size, requestedSize - size);
            }
        }
    }
    array->size = requestedSize;

finish:
    return success;
}
}   // namespace f4m_1400dd920

// @f4 0x1400dda10
namespace f4m_1400dda10 {
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<bool, BSScrapArrayAllocator>
struct BoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BoolArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 1  /* sizeof(bool) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 1  /* sizeof(bool) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1400dda10

// @f4 0x1400ddb50
namespace f4m_1400ddb50 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void FUN_141b11260(Record16* first, Record16* second, Record16* result, uint64_t size);

void FUN_1400ddb50(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    FUN_141b11260(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_1400ddb50

// @f4 0x1400ddb90
namespace f4m_1400ddb90 {
struct Element_1400ddb90
{
    uint64_t a;
    uint64_t b;
};

void FUN_141b11260(void* a, void* b, void* temp, uint64_t size);

struct SmallArray_1400ddb90
{
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t pad04;
    union
    {
        Element_1400ddb90* external;
        Element_1400ddb90 internal;
    };                                  // 0x08

    Element_1400ddb90* GetData() { return isLocal ? &internal : external; }

    void FUN_1400ddb90(uint32_t first, uint32_t second);
};

void SmallArray_1400ddb90::FUN_1400ddb90(uint32_t first, uint32_t second)
{
    Element_1400ddb90 temp;
    FUN_141b11260(GetData() + first, GetData() + second, &temp, sizeof(Element_1400ddb90));
}
}   // namespace f4m_1400ddb90

// @f4 0x1400ddbe0
namespace f4m_1400ddbe0 {
struct Record
{
    uint8_t unknown000[0x10];
};

void FUN_141b11260(void* object, void* source, Record* record, uint32_t size);

void FUN_1400ddbe0(void* object, void* source)
{
    Record record;
    FUN_141b11260(object, source, &record, sizeof(record));
}
}   // namespace f4m_1400ddbe0

// @f4 0x1400ddc00
namespace f4m_1400ddc00 {
void FUN_141b11260(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void FUN_1400ddc00(void* apA, void* apB)
{
	char acBuffer[16];
	FUN_141b11260(apA, apB, acBuffer, 16);
}
}   // namespace f4m_1400ddc00

// @f4 0x1400ddd10
namespace f4m_1400ddd10 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// class key unknown (no RTTI)
struct hknpBodyId {
    uint8_t data[0x4];  // src: reasoned (the size the code uses)
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hknpBodyId>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hknpBodyId)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1400ddd10

// @f4 0x1400ddd70
namespace f4m_1400ddd70 {
extern "C" void FUN_1414d7200(void* allocator, void* array, int32_t elementSize);

// src: reasoned name
void AppendHavokArrayDword(void* array, void* allocator, const uint32_t* value)
{
    unsigned char* storage = static_cast<unsigned char*>(array);
    int32_t& size = *reinterpret_cast<int32_t*>(storage + 8);
    const int32_t capacity = *reinterpret_cast<const int32_t*>(storage + 12) & 0x3fffffff;

    if (size == capacity)
        FUN_1414d7200(allocator, array, sizeof(*value));

    uint32_t* destination = *reinterpret_cast<uint32_t**>(storage) + size;
    if (destination)
        *destination = *value;

    ++size;
}
}   // namespace f4m_1400ddd70
