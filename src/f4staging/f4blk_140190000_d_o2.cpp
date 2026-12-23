// src/f4staging/f4blk_140190000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14019dcd0
namespace f4m_14019dcd0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14019dcd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14019dcd0

// @f4 0x14019dd50
namespace f4m_14019dd50 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14019dd50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14019dd50

// @f4 0x14019dde0
namespace f4m_14019dde0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14019dde0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14019dde0

// @f4 0x14019de00
namespace f4m_14019de00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14019de00(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14019de00

// @f4 0x14019de50
namespace f4m_14019de50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14019de50(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14019de50

// @f4 0x14019dea0
namespace f4m_14019dea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14019dea0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14019dea0

// @f4 0x14019df60
namespace f4m_14019df60 {
void FUN_14019df80(void* apThis);

void* FUN_14019df60(void* apThis)
{
	FUN_14019df80(apThis);
	return apThis;
}
}   // namespace f4m_14019df60

// @f4 0x14019df80
namespace f4m_14019df80 {
class BGSKeyword;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14019df80Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown14019df80Functor& functor, uint32_t count, uint32_t itemSize);

// A position in an array of keywords.
class Unknown14019df80Iterator {
public:
    explicit Unknown14019df80Iterator(const BGSKeyword* const* item) : item(item) {}
    const BGSKeyword* const& operator*() const { return *item; }
    Unknown14019df80Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown14019df80Iterator& other) const { return item != other.item; }

    const BGSKeyword* const* item;
};

// A BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >: one keyword in place; bit 31 of the capacity says
// the items are local.
class Unknown14019df80SmallArray {
public:
    const BGSKeyword* const* GetData() const
    {
        const BGSKeyword* const* pData;
        if (capacityAndFlag & 0x80000000) {
            pData = &local;
        } else {
            pData = heap;
        }
        return pData;
    }

    Unknown14019df80Iterator begin() const
    {
        const BGSKeyword* const* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = GetData();
        }
        return Unknown14019df80Iterator(first);
    }
    Unknown14019df80Iterator end() const
    {
        const BGSKeyword* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = GetData() + base.size;
        }
        return Unknown14019df80Iterator(last);
    }

    uint32_t capacityAndFlag;
    union {
        const BGSKeyword** heap;
        const BGSKeyword* local;
    };
    BSTArrayBase base;
};

// A BSTArray<const BGSKeyword*, BSScrapArrayAllocator>.
class Unknown14019df80 {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown14019df80Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(const BGSKeyword*));
    }

    void Add(const BGSKeyword* const& item)
    {
        Unknown14019df80Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(const BGSKeyword*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<const BGSKeyword**>(allocator.data) + index) const BGSKeyword*(item);
        }
    }

    // Copies the keywords of a small array.
    Unknown14019df80* FUN_14019df80(const Unknown14019df80SmallArray& aCopy);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x14019df80
Unknown14019df80* Unknown14019df80::FUN_14019df80(const Unknown14019df80SmallArray& aCopy)
{
    allocator.heap = nullptr;
    allocator.data = nullptr;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace f4m_14019df80
