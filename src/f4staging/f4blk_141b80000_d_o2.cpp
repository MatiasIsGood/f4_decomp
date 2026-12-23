// src/f4staging/f4blk_141b80000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include <new>

// @f4 0x141b8d3f0
namespace f4m_141b8d3f0 {
typedef uint64_t vfunc_t(...);

uint64_t FUN_141b6f0e0(uint8_t *, char *);
uint32_t FUN_141b8d290(uint8_t *, uint8_t *, uint8_t *);

uint32_t FUN_141b8d3f0(uint8_t *self,char *a1, uint8_t *a2, uint8_t **a3,bool a4,uint8_t *a5)
{
    uint32_t EVar1;
    uint8_t *v2;
    uint8_t s18[16];

    if (a4) {
        EVar1 = 8;
    }
    else {
        v2 = (uint8_t *)FUN_141b6f0e0(s18,a1);
        EVar1 = FUN_141b8d290(self,v2,a2);
        if (EVar1 == 0) {
            *a3 = (uint8_t *)self;
            if (a5 != (uint8_t *)0x0) {
                (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a5 + 8)))(a5,a1,self);
            }
        }
    }
    return EVar1;
}
}   // namespace f4m_141b8d3f0

// @f4 0x141b8d480
namespace f4m_141b8d480 {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;
class AsyncStream;
class Location;
class LocationTraverser;

// DoCreateAsyncStream is unsupported for this stream or location.
ErrorCode FUN_141b8d480(MemoryFileLocation*, const char*, BSTSmartPointer<AsyncStream>&, Location*&, bool, LocationTraverser*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b8d480

// @f4 0x141b8d490
namespace f4m_141b8d490 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;
class LocationTraverser;

// DoTraversePrefix is unsupported for this stream or location.
ErrorCode FUN_141b8d490(MemoryFileLocation*, const char*, LocationTraverser&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b8d490

// @f4 0x141b8d4a0
namespace f4m_141b8d4a0 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;
class Info;
class LocationTraverser;

// DoGetInfo is unsupported for this stream or location.
ErrorCode FUN_141b8d4a0(MemoryFileLocation*, const char*, Info&, LocationTraverser*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b8d4a0

// @f4 0x141b8d4b0
namespace f4m_141b8d4b0 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;
class Info;
class Location;

// DoGetInfo is unsupported for this stream or location.
ErrorCode FUN_141b8d4b0(MemoryFileLocation*, const char*, Info&, Location*&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b8d4b0

// @f4 0x141b8d4c0
namespace f4m_141b8d4c0 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;

// DoDelete is unsupported for this stream or location.
ErrorCode FUN_141b8d4c0(MemoryFileLocation*, const char*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b8d4c0

// @f4 0x141b8d4d0
namespace f4m_141b8d4d0 {
int FUN_141b8d4d0()
{
    return 0;
}
}   // namespace f4m_141b8d4d0

// @f4 0x141b8d4e0
namespace f4m_141b8d4e0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41d70(uint64_t, uint64_t);

uint32_t * FUN_141b8d4e0(int64_t argument1,uint64_t argument2)

{
  uint32_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint32_t *)FUN_141b0efd0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(argument1 + 0x18),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint32_t *)0x0) {
    *destination1 = 0;
    *(int64_t *)(destination1 + 2) = argument1;
    FUN_141b41d70((uint64_t)(destination1 + 4),(uint64_t)(argument2));
    return destination1;
  }
  return (uint32_t *)0x0;
}
}   // namespace f4m_141b8d4e0

// @f4 0x141b8d570
namespace f4m_141b8d570 {
extern "C" {
    extern uint8_t DAT_1438cc980[];
    extern uint32_t DAT_1438cce00;
    void __fastcall FUN_141b41e60(void* str);
    void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
    void __fastcall FUN_141b8e170(void* entry, uint32_t flags);
}

struct ResID_141b8d570 {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;

    __forceinline bool operator==(const ResID_141b8d570& o) const {
        uint64_t a = (static_cast<uint64_t>(ext) << 32) | file;
        uint64_t b = (static_cast<uint64_t>(o.ext) << 32) | o.file;
        return (a == b) & (dir == o.dir);
    }
};

struct RefObj_141b8d570 {
    volatile long refCount;
    uint8_t pad04[0x0c];
    void* str10;
};

struct SmartPtr_141b8d570 {
    RefObj_141b8d570* ptr;

    __forceinline void operator=(const SmartPtr_141b8d570& o) {
        RefObj_141b8d570* np = o.ptr;
        RefObj_141b8d570* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    FUN_141b41e60(&op->str10);
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(DAT_1438cc980, op, false);
                }
            }
        }
    }
};

struct RmEntry_141b8d570 {
    ResID_141b8d570 key;
    uint32_t pad0c;
    SmartPtr_141b8d570 val;
    RmEntry_141b8d570* next;
};

struct OutFunctor_141b8d570 {
    SmartPtr_141b8d570* outVal;
};

struct RmTable_141b8d570 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry_141b8d570* sentinel;

    // Removes a matching resource ID entry from the scatter table and extracts its smart-pointer value.
    // src: PC_PDB_2019 0x141b8d570
    bool ConditionalRemoveAt(RmEntry_141b8d570* entries, uint32_t hash, const ResID_141b8d570& key, OutFunctor_141b8d570& out);
};

bool RmTable_141b8d570::ConditionalRemoveAt(RmEntry_141b8d570* entries, uint32_t hash, const ResID_141b8d570& key, OutFunctor_141b8d570& out) {
    bool removed = false;
    if (entries) {
        RmEntry_141b8d570* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ResID_141b8d570 k = key;
            RmEntry_141b8d570* prev = 0;
            do {
                if (cur->key == k) {
                    *out.outVal = cur->val;
                    RmEntry_141b8d570* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        FUN_141b8e170(cur, 0);
                    } else {
                        FUN_141b8e170(cur, 0);
                        memcpy_s(cur, sizeof(RmEntry_141b8d570), next, sizeof(RmEntry_141b8d570));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141b8d570

// @f4 0x141b8d700
namespace f4m_141b8d700 {
// Looks up the object for the first three arguments.  src: reasoned name
extern "C" void* FUN_141b8e730(void* a1, void* a2, void* a3);

// Applies the object's sub-record.  src: reasoned name
extern "C" void FUN_141b8e0b0(void* a5, void* aSub);

// Applies the sub-record when the lookup succeeds.
// src: reasoned name
bool FUN_141b8d700(void* a1, void* a2, void* a3, void* a4, void* a5)
{
    void* obj = (void*)FUN_141b8e730(a1, a2, a3);
    bool ok = obj != NULL;
    if (ok)
        FUN_141b8e0b0(a5, (char*)obj + 0x10);

    return ok;
}
}   // namespace f4m_141b8d700

// @f4 0x141b8d730
namespace f4m_141b8d730 {
struct OwnedObject;

struct RefCounted_141b8d730;
struct SlotEntry_141b8d730;
struct SlotTable_141b8d730;
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);
void FUN_141b0f450(uint64_t*, int*);
void FUN_141b41e60(void*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct RefCounted_141b8d730 {
    long refCount;
    uint32_t unk04;
    uint64_t unk08;
    void* unk10;
};

struct SlotEntry_141b8d730 {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_141b8d730* ref;
    int64_t unk18;
};

struct SlotTable_141b8d730 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    SlotEntry_141b8d730* entries;
};

int FUN_141b8d730(SlotTable_141b8d730* self, void (*callback)(SlotEntry_141b8d730*, void*), bool freeAll)
{
    SlotEntry_141b8d730* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk18 != 0)
            {
                callback(entry, &entry->ref);
                RefCounted_141b8d730* ref = entry->ref;
                entry->unk18 = 0;
                if (ref != nullptr)
                {
                    if (_InterlockedDecrement(&ref->refCount) == 0)
                    {
                        FUN_141b41e60(&ref->unk10);
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)ref, 0);
                    }
                }
            }
            ++entry;
        }
        if (freeAll)
        {
            SlotEntry_141b8d730* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_141b8d730

// @f4 0x141b8d840
namespace f4m_141b8d840 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
void __fastcall FUN_141b41e60(void*);
void __fastcall FUN_141b0f450(char*, uint32_t*);
void __fastcall FUN_141b0f2e0(void*, void*, bool);
}

struct MemBufObj {
    volatile long refCount;
    uint8_t pad04[0xc];
    const char* name;
};
struct SmartBufPtr {
    MemBufObj* ptr;
    __forceinline SmartBufPtr(const SmartBufPtr& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }
    __forceinline SmartBufPtr& operator=(const SmartBufPtr& o) {
        MemBufObj* np = o.ptr;
        MemBufObj* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    FUN_141b41e60(&op->name);
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(DAT_1438cc980, op, false);
                }
            }
        }
        return *this;
    }
};
struct ScatterKey {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
    __forceinline ScatterKey(const ScatterKey& o) : file(o.file), ext(o.ext), dir(o.dir) {}
};
typedef SmartBufPtr ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    uint32_t pad0c;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ScatterKey& k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall FUN_141b8e820(void* table, ScatterEntry* entries);
void __fastcall FUN_141b10740(uint32_t* outHash, const void* buf, uint32_t len, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x141b8d840
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool result = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            result = true;
        } else {
            uint64_t k01 = (static_cast<uint64_t>(key.ext) << 32) | key.file;
            uint32_t k2 = key.dir;
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if ((static_cast<uint8_t>(((static_cast<uint64_t>(cur->key.ext) << 32) | cur->key.file) == k01) & static_cast<uint8_t>(cur->key.dir == k2))) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                result = true;
            } else {
                ScatterEntry* spare = FUN_141b8e820(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b10740(&homeHash, &slot->key, 12, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141b8d840

// @f4 0x141b8daa0
namespace f4m_141b8daa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_141b10740(void*, void*, int, int);
unsigned char FUN_141b8d840(void*, void*, int, void*, void*, void*);
void FUN_141b8e970(void*);

void FUN_141b8daa0(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    int tmp;
    FUN_141b10740(&tmp, apArg2, 0 + 0xc, 0);
    int value = tmp;
    if ((FUN_141b8d840(apArg1, apArg1->m20, tmp, apArg2, apArg3, apArg4)) == 0)
    {
        do
        {
            FUN_141b8e970(apArg1);
        } while ((FUN_141b8d840(apArg1, apArg1->m20, value, apArg2, apArg3, apArg4)) == 0);
    }
}
}   // namespace f4m_141b8daa0

// @f4 0x141b8db30
namespace f4m_141b8db30 {
void FUN_141b8dbb0(void* apThis);

void* FUN_141b8db30(void* apThis)
{
	FUN_141b8dbb0(apThis);
	return apThis;
}
}   // namespace f4m_141b8db30

// @f4 0x141b8db50
namespace f4m_141b8db50 {
void FUN_141b8dbb0(void*);

void* FUN_141b8db50(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141b8dbb0(ptr);
    return apArg1;
}
}   // namespace f4m_141b8db50

// @f4 0x141b8db70
namespace f4m_141b8db70 {
void FUN_141b8dbb0(void*);

void* FUN_141b8db70(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141b8dbb0(ptr);
    return apArg1;
}
}   // namespace f4m_141b8db70

// @f4 0x141b8db90
namespace f4m_141b8db90 {
void FUN_141b8dbb0(void* apThis);

void* FUN_141b8db90(void* apThis)
{
	FUN_141b8dbb0(apThis);
	return apThis;
}
}   // namespace f4m_141b8db90

// @f4 0x141b8dbb0
namespace f4m_141b8dbb0 {
class BGSObjectInstance
{
public:
    void* pForm;
    void* pInstanceData;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    uint32_t uiPad14;
    BSTScatterTableEntry* pNext;
};

extern uint32_t DAT_143848750;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(char* apBuffer, uint32_t* apInitFence);
extern void* FUN_141b0efd0(void* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* AllocateMemory(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, auiSize, 0, false);
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint8_t ucPad;

    Entry* Allocate(uint32_t auiSize)
    {
        return static_cast<Entry*>(AllocateMemory(static_cast<size_t>(auiSize) * sizeof(Entry)));
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;

    static uint32_t NextPowerOfTwo(uint32_t auiSize)
    {
        if (auiSize)
        {
            uint32_t uiPower = 1;
            uint32_t uiShift = 31;
            while (uiPower < auiSize && uiShift--)
            {
                uiPower <<= 1;
            }
            return uiPower;
        }
        return 0;
    }

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t uiCap = NextPowerOfTwo(auiSize);
        uiSize = uiCap;
        uiFreeCount = uiCap;
        uiFreeOffset = uiCap;
        pSentinel = reinterpret_cast<entry_type*>(&DAT_143848750);
    }

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

protected:
    BSTScatterTableBase(uint32_t auiSize);

    entry_type* pTable;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* p;
};

namespace BSResource
{
    struct ID
    {
        uint32_t uiValue;
    };
    class MemoryFileBuffer;
}

typedef BSTScatterTableTraits<
    BSResource::ID,
    BSTSmartPointer<BSResource::MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSResource::ID>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSTSmartPointer<BSResource::MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
    8>
    ObjectInstanceTableTraits;

// src: PC_PDB_2019 0x141049ae0
template <>
BSTScatterTableBase<ObjectInstanceTableTraits>::BSTScatterTableBase(unsigned int auiSize)
    : BSTScatterTableKernel<ObjectInstanceTableTraits>(auiSize),
      pTable(auiSize ? Allocate(uiSize) : 0)
{
    if (auiSize && pTable)
    {
        uint32_t uiCount = uiSize;
        entry_type* pEntry = pTable;
        while (uiCount--)
        {
            pEntry->pNext = 0;
            ++pEntry;
        }
    }
}
}   // namespace f4m_141b8dbb0

// @f4 0x141b8dda0
namespace f4m_141b8dda0 {
// src: reasoned name (builds a form-attribute entry bound to a name).

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& source) throw();

    uint8_t m_auData[0x08];
};

struct AttributeEntry
{
    int32_t m_iType;         // 0x00
    uint8_t m_auGap04[0x04];
    void* m_pOwner;          // 0x08
    BSFixedString m_kName;   // 0x10

    AttributeEntry(void* owner, const BSFixedString& name);
};

AttributeEntry::AttributeEntry(void* owner, const BSFixedString& name)
    : m_iType(0)
    , m_pOwner(owner)
    , m_kName(name)
{
}
}   // namespace f4m_141b8dda0

// @f4 0x141b8ded0
namespace f4m_141b8ded0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141b8ded0 {
    uint8_t unk00[0x10];
    void* ptr10;
};

struct RefCounted_141b8ded0 {
    volatile long refCount;
    uint8_t unk04[0xc];
};

extern "C" void FUN_141b8ded0(Cls_141b8ded0* self)
{
    RefCounted_141b8ded0* obj = static_cast<RefCounted_141b8ded0*>(self->ptr10);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_141b41e60(reinterpret_cast<uint8_t*>(obj) + 0x10);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_141b8ded0

// @f4 0x141b8df30
namespace f4m_141b8df30 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141b8df30 {
    uint8_t unk00[0x10];
    void* ptr10;
    void* ptr18;
};

struct RefCounted_141b8df30 {
    volatile long refCount;
    uint8_t unk04[0xc];
};

extern "C" void FUN_141b8df30(Cls_141b8df30* self)
{
    RefCounted_141b8df30* obj = static_cast<RefCounted_141b8df30*>(self->ptr10);
    self->ptr18 = nullptr;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_141b41e60(reinterpret_cast<uint8_t*>(obj) + 0x10);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_141b8df30

// @f4 0x141b8dfb0
namespace f4m_141b8dfb0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14016f680 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_141b8dfb0(RefCounted_14016f680** self)
{
    RefCounted_14016f680* obj = *self;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_141b41e60(reinterpret_cast<uint8_t*>(obj) + 0x10);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_141b8dfb0
