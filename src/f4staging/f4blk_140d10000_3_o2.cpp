// src/f4staging/f4blk_140d10000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray_inst.h"

// @f4 0x140d131d0
namespace f4m_140d131d0 {
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
class TESObjectREFR;
template<class Object, class Handle>
class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

namespace {
class ASpaceRefData {
public:
    RefHandle reference;
    unsigned data;
    bool operator==(const RefHandle& other) const { return reference.value == other.value; }
};
}

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator> class BSTArray;
template<class T, unsigned N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const {
        const void* items = this->capacityAndFlags & 0x80000000u ? this->local : this->heap;
        return static_cast<const T*>(items)[i];
    }
};
template<class T, class V>
struct ArrayEqualFunctor {
    bool operator()(const T& item, const V& value) const { return item == value; }
};

template<class T, class F, class A, class V>
// src: PC_PDB_2019 0x140d131d0
unsigned Find(const BSTArray<T, A>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

template unsigned Find(const BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64> >&,
                       const RefHandle&, unsigned, const ArrayEqualFunctor<ASpaceRefData, RefHandle>&);
}   // namespace f4m_140d131d0

// @f4 0x140d13230
namespace f4m_140d13230 {
struct IdArrayOwner_140d13230 {
    uint32_t flags;               
    uint32_t unk04;               
    void* unk08;                  
    uint8_t unk10[0x38];          
    uint32_t count;               
};

uint32_t FUN_140d13230(IdArrayOwner_140d13230* owner, const uint32_t* id)
{
    uint32_t found = UINT32_MAX;
    uint32_t count = owner->count;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        uint64_t* items = (owner->flags & 0x80000000u)
            ? reinterpret_cast<uint64_t*>(&owner->unk08)
            : reinterpret_cast<uint64_t*>(owner->unk08);
        if (static_cast<uint32_t>(items[index]) == *id)
            found = index;
    }
    return found;
}
}   // namespace f4m_140d13230

// @f4 0x140d13290
namespace f4m_140d13290 {
void FUN_141b10d00(void*);

void* FUN_140d13290(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140d13290

// @f4 0x140d13300
namespace f4m_140d13300 {
void FUN_141b10d00(void*);

void* FUN_140d13300(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140d13300

// @f4 0x140d13340
namespace f4m_140d13340 {
// FUN_140d13340: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140d13340 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140d13340 {
    void FUN_140d13340();

    SmallArrayAllocator_140d13340 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140d13340::FUN_140d13340()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140d13340

// @f4 0x140d133a0
namespace f4m_140d133a0 {
// FUN_140d133a0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140d133a0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140d133a0 {
    void FUN_140d133a0();

    SmallArrayAllocator_140d133a0 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140d133a0::FUN_140d133a0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140d133a0

// @f4 0x140d13480
namespace f4m_140d13480 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
public:
    uint32_t FUN_140d13480();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140d13480()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140d13480

// @f4 0x140d134f0
namespace f4m_140d134f0 {
// FUN_140d134f0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140d134f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

struct SmallArray_140d134f0 {
    void FUN_140d134f0(bool a_freeMemory);

    SmallArrayAllocator_140d134f0 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140d134f0::FUN_140d134f0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140d134f0

// @f4 0x140d13560
namespace f4m_140d13560 {
// Does nothing (an empty override or callback).
void FUN_140d13560()
{
}
}   // namespace f4m_140d13560

// @f4 0x140d13570
namespace f4m_140d13570 {
// An array that keeps small contents inline (high bit of the header set) and larger ones on the heap.
struct SmallArray {
    uint32_t header;
    uint32_t unk04;
    union {
        void* inlineItems[1];
        void** heapItems;
    };

    void** Begin() { return (header & 0x80000000) ? inlineItems : heapItems; }
};

// FUN_140d13570: returns the index of an iterator in the array.  src: reasoned name (placeholder kept)
ptrdiff_t FUN_140d13570(SmallArray* self, void** const* iterator)
{
    return *iterator - self->Begin();
}
}   // namespace f4m_140d13570

// @f4 0x140d135a0
namespace f4m_140d135a0 {
struct Entry;

// An array with inline storage, used when the top flag bit is set.  src: reasoned name
struct List {
    uint32_t flags;
    uint32_t unknown004;
    union {
        Entry** heap;
        Entry* local[8];
    };
    uint32_t count;

    Entry** FUN_140d135a0();
};

// Address of the last entry.
Entry** List::FUN_140d135a0()
{
    Entry** data = (flags & 0x80000000) ? local : heap;
    return &data[count - 1];
}
}   // namespace f4m_140d135a0

// @f4 0x140d135c0
namespace f4m_140d135c0 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8_140d135c0(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x48)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace f4m_140d135c0

// @f4 0x140d13620
namespace f4m_140d13620 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize8_140d13620(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x48);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x8);
    entries->size -= count;
}
}   // namespace f4m_140d13620

// @f4 0x140d136a0
namespace f4m_140d136a0 {
struct ASpaceRefData
{
    uint64_t value;
};

struct Iter
{
    ASpaceRefData* ptr;
    ~Iter() {
}Iter& operator=(const Iter& rhs_) { ptr = (&rhs_.ptr)[0]; return *this; }
    Iter(const Iter& rhs_) : ptr((&rhs_.ptr)[0]) {  }
    Iter() {}
};

void FUN_140d13620(void* array, uint32_t count, uint32_t flag);

struct Array
{
    uint32_t flags; // +0x0
    void* data; // +0x8
    uint8_t pad10[0x38]; // +0x10
    uint32_t count; // +0x48

    Iter RemoveAt(Iter aWhere);
    static __forceinline ASpaceRefData* GetEnd(Iter aWhere);
};

ASpaceRefData* Array::GetEnd(Iter aWhere)
{
    return (&aWhere.ptr)[0];
}

template<class T> inline T QLoad(const T& v) { return v; }

Iter Array::RemoveAt(Iter aWhere)
{
    ASpaceRefData* __restrict end = GetEnd(aWhere);
    auto t1 = (uint8_t*)this;
    ASpaceRefData* data;
    ASpaceRefData* inlineData = (ASpaceRefData*)(t1 + 8);
    if (flags & 0x80000000u)
        data = inlineData;
    else
        data = (ASpaceRefData*)this->data;

    uint32_t n = (uint32_t)(((uint8_t*)end - ((uint8_t*)data)) >> 3);
    FUN_140d13620(this, n, 1);

    Iter result;
    if (count == 0)
        (&result.ptr)[0] = 0;
    else
    {
        ASpaceRefData* tail;
        if (flags & 0x80000000u)
            tail = inlineData;
        else
            tail = (ASpaceRefData*)this->data;
        result.ptr = tail + n;
    }
    return result;
}
}   // namespace f4m_140d136a0

// @f4 0x140d13720
namespace f4m_140d13720 {
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
class TESObjectREFR;
template<class Object, class Handle>
class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

namespace {
class ASpaceRefData {
public:
    RefHandle reference;
    unsigned data;
    bool operator==(const RefHandle& other) const { return reference.value == other.value; }
};
}

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64> > ASpaceRefArray;
typedef BSTArrayIterator<ASpaceRefData> ASpaceRefIterator;

template<>
// src: PC_PDB_2019 0x140d13720
ASpaceRefIterator ASpaceRefArray::RemoveFast(ASpaceRefIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(ASpaceRefData));
    --size;
    return ASpaceRefIterator(*this, index);
}
}   // namespace f4m_140d13720

// @f4 0x140d137e0
namespace f4m_140d137e0 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize8(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x48);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x8);
    entries->size -= count;
}
}   // namespace f4m_140d137e0

// @f4 0x140d13840
namespace f4m_140d13840 {
class TESObjectREFR;

template <uint32_t N, uint32_t M>
struct BSUntypedPointerHandle
{
    uint32_t iBits;
};

template <class T, class Untyped>
struct BSPointerHandle
{
    BSPointerHandle() throw() : iBits(0) {}
    uint32_t iBits;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

// src: PC_PDB_2019 0x140d13840
template <>
bool BSTArray<RefHandle, BSScrapArrayAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (aiNewSize == size)
    {
        ok = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                ok = Allocate(aiNewSize, sizeof(RefHandle));
            else
                ok = Reallocate(aiNewSize, size, 0, 0, sizeof(RefHandle));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize >= size)
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_140d13840

// @f4 0x140d139b0
namespace f4m_140d139b0 {
// src: PC_PDB_2019 0x140d139b0
void FUN_141b10fd0(void* allocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(void* base);      // BSTArrayBase::BSTArrayBase

class BGSCreatedObjectManager;
extern BGSCreatedObjectManager* DAT_1458d0788; // BSTSingletonSDM<BGSCreatedObjectManager>::pinstanceS
extern unsigned int DAT_14378a7a0; // scatter table sentinel (0xdeadbeef)
extern unsigned int DAT_14378a7a4; // scatter table sentinel (0xdeadbeef)

struct ScatterTable_140d139b0
{
    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    ScatterTable_140d139b0(void* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(0) {}
};

struct Array_140d139b0
{
    void* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    Array_140d139b0()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(&uiSize);
    }
};

template <class T> class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { DAT_1458d0788 = (T*)this; }
    char pad[8];
};

struct SpinLock_140d139b0 : BSSpinLock
{
    SpinLock_140d139b0() { owningThread = 0; lockCount = 0; }
};

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager>
{
public:
    BGSCreatedObjectManager();
    Array_140d139b0 kArrayA;          // +0x08
    Array_140d139b0 kArrayB;          // +0x20
    ScatterTable_140d139b0 kTableA;   // +0x38
    ScatterTable_140d139b0 kTableB;   // +0x68
    ScatterTable_140d139b0 kTableC;   // +0x98
    SpinLock_140d139b0 kLock;         // +0xc8
};

BGSCreatedObjectManager::BGSCreatedObjectManager()
    : kTableA(&DAT_14378a7a4), kTableB(&DAT_14378a7a4), kTableC(&DAT_14378a7a0)
{
}
}   // namespace f4m_140d139b0

// @f4 0x140d13a60
namespace f4m_140d13a60 {
class BGSCreatedObjectManager;
extern BGSCreatedObjectManager* DAT_1458d0788;

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class MagicItemDataArray : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~MagicItemDataArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct BSTScatterTableBase_FUN_140d174c0 { ~BSTScatterTableBase_FUN_140d174c0() throw(); };
struct BSTScatterTableBase_FUN_140d17580 { ~BSTScatterTableBase_FUN_140d17580() throw(); };

struct MagicItemDataMap
{
    char pad00[8];
    BSTScatterTableBase_FUN_140d174c0 table;
    char pad08[0x30 - 8 - 1];
};

struct MagicItemSet
{
    char pad00[8];
    BSTScatterTableBase_FUN_140d17580 table;
    char pad08[0x30 - 8 - 1];
};

template <class T>
class BSTSingletonSDM
{
public:
    ~BSTSingletonSDM() throw() { DAT_1458d0788 = 0; }
};

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager>
{
public:
    ~BGSCreatedObjectManager() throw();
    void ClearAllData() throw();

    char pad00[8];
    MagicItemDataArray WeaponEnchantmentsA;     // 0x08
    MagicItemDataArray ArmorEnchantmentsA;      // 0x20
    MagicItemDataMap Potions;                   // 0x38
    MagicItemDataMap Poisons;                   // 0x68
    MagicItemSet QueuedDeleteMagicItems;        // 0x98
    char pad[8];
};

// src: PC_PDB_2019 0x140d13a60
BGSCreatedObjectManager::~BGSCreatedObjectManager() throw()
{
    ClearAllData();
}
}   // namespace f4m_140d13a60

// @f4 0x140d13b00
namespace f4m_140d13b00 {
class MagicItem : public TESForm {};
class TESDataHandler {
public:
  void ReleaseForm(TESForm *);
};
extern TESDataHandler *DAT_1458cf080;
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern void FUN_140d16c00(void *, void *);
extern void FUN_140d16710(void *, void *);

class BGSCreatedObjectManager {
  struct CreatedMagicItemData {
    MagicItem *pCreatedItem;
    unsigned uiCount;
  };
  struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    CreatedMagicItemData *begin() const {
      return empty() ? 0 : static_cast<CreatedMagicItemData *>(data);
    }
    CreatedMagicItemData *end() const {
      return empty() ? 0 : static_cast<CreatedMagicItemData *>(data) + size;
    }
  };
  struct FreeFunc {
    void operator()(CreatedMagicItemData &item) {
      MagicItem *form = item.pCreatedItem;
      DAT_1458cf080->ReleaseForm(form);
      delete form;
      item.pCreatedItem = 0;
    }
  };
  struct MapEntry {
    unsigned key;
    CreatedMagicItemData value;
    MapEntry *next;
  };
  struct ScatterKernel {
    char kernelState[4];
    unsigned uiSize, uiFree, uiLastFree;
    MapEntry *pTerminator;
  };
  struct HeapAllocator {};
  struct ScatterTable : ScatterKernel, HeapAllocator {
    char allocatorState[8];
    MapEntry *pTable;
    void clear(FreeFunc &freefunc, bool releaseMemory) {
      FUN_140d16710(this, &freefunc);
      if (pTable) {
        MapEntry *slot = pTable;
        for (unsigned i = uiSize; i; ++slot) {
          --i;
          if (slot->next) {
            extern void FUN_140d183f0(unsigned const &,
                                      CreatedMagicItemData const &);
            FUN_140d183f0(slot->key, slot->value);
            slot->next = 0;
          }
        }
        if (releaseMemory) {
          void *buffer = pTable;
          if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
          FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                        buffer, false);
          pTable = 0;
          uiSize = 0;
        }
      } else {
        uiSize = 0;
      }
      uiFree = uiLastFree = uiSize;
    }
  };
  struct MapBase {
    char mapState[8];
  };
  struct ItemMap : MapBase, ScatterTable {};
  char singleton;
  ItemArray WeaponEnchantmentsA, ArmorEnchantmentsA;
  ItemMap Potions, Poisons;
  char QueuedDeleteMagicItems[48];
  BSSpinLock DataLock;

public:
  void ClearAllData();
};

// src: PC_PDB_2019 0x140d13b00
void BGSCreatedObjectManager::ClearAllData() {
  FreeFunc freefunc;
  FUN_140d16c00(&freefunc, QueuedDeleteMagicItems);
  for (auto &item : WeaponEnchantmentsA)
    freefunc(item);
  if (WeaponEnchantmentsA.data) {
    WeaponEnchantmentsA.Deallocate();
    WeaponEnchantmentsA.size = 0;
  }
  for (auto &item : ArmorEnchantmentsA)
    freefunc(item);
  if (ArmorEnchantmentsA.data) {
    ArmorEnchantmentsA.Deallocate();
    ArmorEnchantmentsA.size = 0;
  }
  Potions.clear(freefunc, true);
  Poisons.clear(freefunc, true);
}
}   // namespace f4m_140d13b00

// @f4 0x140d13d30
namespace f4m_140d13d30 {
// src: PC_PDB_2019 0x140d13d30

class BGSCreatedObjectManager;
class BGSSaveGameBuffer;
class EffectItem;

class MagicItem : public TESForm {
public:
    uint8_t pad20[0x78];
    BSTArray<EffectItem*, BSTArrayHeapAllocator> EffectListA;
};

class EffectItem {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

class BGSSaveLoadBuffer {
public:
    char* pBuffer;
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveVariableSizedValue(uint32_t auiValue);

protected:
    void ExpandBuffer(uint32_t auiMinSize);

public:
    template <class T>
    void SaveBufferValue(T aValue) {
        uint32_t uiNewPos = iBufferPosition + static_cast<uint32_t>(sizeof(T));
        if (uiNewPos > iBufferSize) {
            ExpandBuffer(uiNewPos);
        }
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiNewPos;
    }

    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

template <class T, template <class, class> class Allocator>
class BSTSingletonSDMBase {};

template <class T>
class BSTSingletonSDMOpStaticBuffer {};

template <class T, template <class> class Storage = BSTSingletonSDMOpStaticBuffer>
class BSTSingletonSDM {
public:
    uint8_t pad00[1];
};

template <class Key, class Value>
struct BSTDefaultScatterTable {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    struct ConstIterator {
        const Entry* cur;
        const Entry* end;

        ConstIterator(const Entry* aCur, const Entry* aEnd) : cur(aCur), end(aEnd) {}

        ConstIterator& operator++() {
            do {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }

        bool operator!=(const ConstIterator& aOther) const {
            return cur != aOther.cur;
        }

        bool GetValue(Value& aOut) const {
            if (!cur) {
                return false;
            }
            const uint64_t* pSrc = reinterpret_cast<const uint64_t*>(&cur->value);
            uint64_t uiLo = pSrc[0];
            uint64_t uiHi = pSrc[1];
            uint64_t* pDst = reinterpret_cast<uint64_t*>(&aOut);
            pDst[0] = uiLo;
            pDst[1] = uiHi;
            return true;
        }
    };

    uint8_t pad00[0x08];
    uint32_t uiUnknown08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFreeIndex;
    void* pSentinel;
    void* pUnknown20;
    Entry* pEntries;

    uint32_t size() const {
        return uiSize - uiFreeCount;
    }

    ConstIterator begin() const {
        const Entry* cur = 0;
        const Entry* endPtr = 0;
        if (pEntries) {
            endPtr = pEntries + uiSize;
            cur = pEntries;
            while ((cur < endPtr) ? !cur->next : false) {
                ++cur;
            }
        }
        return ConstIterator(cur, endPtr);
    }

    ConstIterator end() const {
        const Entry* endPtr = pEntries ? pEntries + uiSize : 0;
        return ConstIterator(endPtr, endPtr);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public Table<Key, Value> {
};

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, template <class> class HashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTSet {
public:
    uint8_t pad00[0x30];
};

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer> {
public:
    struct CreatedMagicItemData {
        MagicItem* pItem;
        uint32_t uiRefCount;
    };

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSTArray<CreatedMagicItemData, BSTArrayHeapAllocator> WeaponEnchantmentsA;
    BSTArray<CreatedMagicItemData, BSTArrayHeapAllocator> ArmorEnchantmentsA;
    BSTHashMap<unsigned int, CreatedMagicItemData, BSTDefaultScatterTable> Potions;
    BSTHashMap<unsigned int, CreatedMagicItemData, BSTDefaultScatterTable> Poisons;
    BSTSet<MagicItem*, BSTScatterTableDefaultHashPolicy> QueuedDeleteMagicItems;
    BSSpinLock DataLock;
};

namespace MagicItemCreationHelpers {
    void SaveCreatedItem(BGSSaveGameBuffer* apSaveGameBuffer, const BGSCreatedObjectManager::CreatedMagicItemData& aData);
}

static __forceinline void SaveCreatedItemInline(BGSSaveGameBuffer* apSaveGameBuffer, const BGSCreatedObjectManager::CreatedMagicItemData& aData) {
    if (aData.pItem) {
        apSaveGameBuffer->SaveFormID(aData.pItem, 0);
        apSaveGameBuffer->SaveBufferValue<uint32_t>(aData.uiRefCount);
        uint32_t uiEffectCount = aData.pItem->EffectListA.size;
        apSaveGameBuffer->SaveVariableSizedValue(uiEffectCount);
        for (uint32_t i = 0; i < uiEffectCount; ++i) {
            if (i < aData.pItem->EffectListA.size) {
                EffectItem* pEffect = static_cast<EffectItem* const*>(aData.pItem->EffectListA.data)[i];
                if (pEffect) {
                    pEffect->SaveGame(apSaveGameBuffer);
                }
            }
        }
    }
}

void BGSCreatedObjectManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    uint32_t uiWeaponCount = WeaponEnchantmentsA.size;
    apSaveGameBuffer->SaveVariableSizedValue(uiWeaponCount);
    for (uint32_t i = 0; i < uiWeaponCount; ++i) {
        MagicItemCreationHelpers::SaveCreatedItem(
            apSaveGameBuffer,
            static_cast<const CreatedMagicItemData*>(WeaponEnchantmentsA.data)[i]);
    }

    uint32_t uiArmorCount = ArmorEnchantmentsA.size;
    apSaveGameBuffer->SaveVariableSizedValue(uiArmorCount);
    for (uint32_t i = 0; i < uiArmorCount; ++i) {
        MagicItemCreationHelpers::SaveCreatedItem(
            apSaveGameBuffer,
            static_cast<const CreatedMagicItemData*>(ArmorEnchantmentsA.data)[i]);
    }

    CreatedMagicItemData createdData;
    CreatedMagicItemData* apData[1] = { &createdData };
    apSaveGameBuffer->SaveVariableSizedValue(Potions.size());
    for (BSTHashMap<unsigned int, CreatedMagicItemData, BSTDefaultScatterTable>::ConstIterator it = Potions.begin();
         it != Potions.end();
         ++it) {
        if (it.GetValue(*apData[0])) {
            SaveCreatedItemInline(apSaveGameBuffer, *apData[0]);
        }
    }

    apSaveGameBuffer->SaveVariableSizedValue(Poisons.size());
    for (BSTHashMap<unsigned int, CreatedMagicItemData, BSTDefaultScatterTable>::ConstIterator it = Poisons.begin();
         it != Poisons.end();
         ++it) {
        if (it.GetValue(*apData[0])) {
            SaveCreatedItemInline(apSaveGameBuffer, *apData[0]);
        }
    }
}
}   // namespace f4m_140d13d30
