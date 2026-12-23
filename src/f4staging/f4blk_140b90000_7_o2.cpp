// src/f4staging/f4blk_140b90000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140b97010
namespace f4m_140b97010 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b97010(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b97010

// @f4 0x140b97040
namespace f4m_140b97040 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140b97040(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b97040

// @f4 0x140b97060
namespace f4m_140b97060 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b97060(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b97060

// @f4 0x140b97090
namespace f4m_140b97090 {
// addr: 0x140b97090
// src: Fallout 4 PC_PDB_2019 0x140b97090 (BSTArray of TESObjectREFR handles, ForEach with a PipboyMenu lambda)
// BSTArray of TESObjectREFR handles, ForEach with the PipboyMenu lambda that
// notifies the travel marker state of every reference with map marker data.

struct BSHandleRefObject_140b97090 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class MapMarkerData_140b97090;

struct TESObjectREFR_140b97090 {
    char pad00[0x20];
    BSHandleRefObject_140b97090 handleRef;

};

template <class T>
struct NiPointer_140b97090 {
    T* m_pObject;

    NiPointer_140b97090() throw() : m_pObject(0) {}
    ~NiPointer_140b97090() throw() {
        if (m_pObject) {
            BSHandleRefObject_140b97090* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSPointerHandle_140b97090 {
    uint32_t m_handle;
};

// TESObjectREFR::GetMapMarkerData
MapMarkerData_140b97090* FUN_14047fcc0(TESObjectREFR_140b97090* apRef) throw();
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool FUN_14000ab60(BSPointerHandle_140b97090& arHandle, TESObjectREFR_140b97090*& arPointer) throw();
// TravelMarkerStateChange::NotifyOfChange
void FUN_140e96e20(const BSPointerHandle_140b97090& arHandle, const MapMarkerData_140b97090* apData, unsigned int auiValue, bool abFlag) throw();

struct NotifyLambda_140b97090 {
    unsigned int* m_pValue;

    void operator()(BSPointerHandle_140b97090 aHandle) const throw()
    {
        NiPointer_140b97090<TESObjectREFR_140b97090> spRef;
        {
            TESObjectREFR_140b97090* pRaw = 0;
            FUN_14000ab60(aHandle, pRaw);
            spRef.m_pObject = pRaw;
        }
        if (spRef.m_pObject) {
            MapMarkerData_140b97090* pData = FUN_14047fcc0(spRef.m_pObject);
            if (pData) {
                FUN_140e96e20(aHandle, pData, *m_pValue, false);
            }
        }
    }
};

struct HandleIterator_140b97090 {
    BSPointerHandle_140b97090* pCurrent;

    HandleIterator_140b97090(BSPointerHandle_140b97090* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const HandleIterator_140b97090& arOther) const { return pCurrent != arOther.pCurrent; }
    HandleIterator_140b97090& operator++() { ++pCurrent; return *this; }
    BSPointerHandle_140b97090& operator*() const { return *pCurrent; }
};

struct HandleArray_140b97090 {
    BSPointerHandle_140b97090* pData;
    unsigned int uiCapacity;
    unsigned int uiPad0C;
    unsigned int uiSize;

    HandleIterator_140b97090 begin() const
    {
        BSPointerHandle_140b97090* pResult = 0;
        if (uiSize)
            pResult = pData;
        return HandleIterator_140b97090(pResult);
    }

    HandleIterator_140b97090 end() const
    {
        if (uiSize == 0)
            return HandleIterator_140b97090(0);
        return HandleIterator_140b97090(pData + uiSize);
    }

    int FUN_140b97090(const NotifyLambda_140b97090& arFunctor) const;
};

int HandleArray_140b97090::FUN_140b97090(const NotifyLambda_140b97090& arFunctor) const
{
    HandleIterator_140b97090 kIter = begin();
    HandleIterator_140b97090 kEnd = end();
    for (; kIter != kEnd; ++kIter) {
        HandleIterator_140b97090& rIter = kIter;
        arFunctor(*rIter.pCurrent);
    }
    return 1;
}
}   // namespace f4m_140b97090

// @f4 0x140b97180
namespace f4m_140b97180 {
struct HashEntry16_140b97180 {
    uint16_t key;      
    uint16_t unk02;    
    uint32_t unk04;    
    uint64_t value;    
    HashEntry16_140b97180* next; 
};

struct HashTable16_140b97180 {
    uint32_t unk00;       
    uint32_t bucketCount; 
    uint32_t unk08;       
    uint32_t unk0c;       
    HashEntry16_140b97180* end;     
};

bool FUN_140b97180(HashTable16_140b97180* table, HashEntry16_140b97180* buckets, uint32_t hash, const uint16_t* key, uint64_t* out)
{
    HashEntry16_140b97180* found = 0;
    if (buckets != 0) {
        HashEntry16_140b97180* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint16_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_140b97180

// @f4 0x140b971f0
namespace f4m_140b971f0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140b971f0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140b971f0

// @f4 0x140b972b0
namespace f4m_140b972b0 {
struct ScatterEntry_140b972b0 {
    uint16_t key;
    uint64_t value;
    ScatterEntry_140b972b0* next;

    void Set(const uint16_t& newKey, const uint64_t& newValue, ScatterEntry_140b972b0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_140b972b0;
extern ScatterEntry_140b972b0* FUN_140b97c00(ScatterTable_140b972b0* table, ScatterEntry_140b972b0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_140b972b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140b972b0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_140b972b0* entries, uint32_t hash, const uint16_t* key, const uint64_t* value);
};

bool ScatterTable_140b972b0::InsertEntry(ScatterEntry_140b972b0* entries, uint32_t hash, const uint16_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140b972b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140b972b0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140b972b0* freeEntry = FUN_140b97c00(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140b972b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140b972b0), entry, sizeof(ScatterEntry_140b972b0));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140b972b0

// @f4 0x140b97420
namespace f4m_140b97420 {
extern "C" void FUN_141b107a0(void* out, uint32_t value, uint32_t zero);
extern "C" bool FUN_140b972b0(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void FUN_140b98190(void* self);

extern "C" void FUN_140b97420(void* self, void* a, void* b, void* c)
{
    uint32_t local;
    FUN_141b107a0(&local, *reinterpret_cast<uint16_t*>(a), 0);
    uint32_t r14d = local;
    while (!FUN_140b972b0(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), r14d, a, b, c)) {
        FUN_140b98190(self);
    }
}
}   // namespace f4m_140b97420

// @f4 0x140b975d0
namespace f4m_140b975d0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b979d0(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PipboyMenu creator with the UI, creating the UI on first use.  src: STRING "PipboyMenu"
Registration* FUN_140b975d0(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "PipboyMenu", FUN_140b979d0, argument);
    return registration;
}
}   // namespace f4m_140b975d0

// @f4 0x140b976f0
namespace f4m_140b976f0 {
// MemoryManager singleton state  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// BSTScatterTableKernel<...>::NoOpFunctor  // src: PDB 1.10.155
extern void FUN_140b97cd0(unsigned short* key, const char** value);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void FUN_141b0f2e0(unsigned char* buffer, void* block, bool zero);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(unsigned char* buffer, unsigned int* fence);

// BSTScatterTableEntry<unsigned short, const char*, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry {
    unsigned short Key;      // 0x00
    unsigned char pad02[6];  // 0x02
    const char* Value;       // 0x08
    ScatterEntry* pNext;     // 0x10
};                           // 0x18

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTableBase {
    unsigned char pad00[4];  // 0x00
    unsigned int uiSize;     // 0x04
    unsigned int uiFree;     // 0x08
    unsigned int uiLastFree; // 0x0c
    unsigned char pad10[16]; // 0x10
    ScatterEntry* pTable;    // 0x20
};

// BSTScatterTableBase<...>::~BSTScatterTableBase  // src: PDB 1.10.155
void FUN_140b976f0(ScatterTableBase* self)
{
    ScatterEntry* pTable = self->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = self->uiSize;
        while (i != 0)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                FUN_140b97cd0(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
            }
            ++pTable;
        }
        pTable = self->pTable;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pTable, false);
        self->uiSize = 0;
        self->uiFree = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
    }
    else
    {
        self->uiSize = 0;
        self->uiFree = 0;
        self->uiLastFree = 0;
    }
}
}   // namespace f4m_140b976f0

// @f4 0x140b97854
namespace f4m_140b97854 {
// src: RTTI PipboyMenu, reasoned names for the two base interfaces
struct PipboyMenuPrimary
{
    virtual void* FUN_140b97920(unsigned int flags) = 0;
    unsigned int refCount;
};

struct PipboyMenuSecondary
{
    virtual void* FUN_140b97920(unsigned int flags) = 0;
};

// src: RTTI PipboyMenu
// The secondary slot forwards to the same deleting destructor as the primary slot.
class PipboyMenu : public PipboyMenuPrimary, public PipboyMenuSecondary
{
public:
    virtual void* FUN_140b97920(unsigned int flags) override;

    template <class Count>
    explicit PipboyMenu(Count initialCount)
    {
        refCount = initialCount;
    }
};

template PipboyMenu::PipboyMenu(unsigned int);
}   // namespace f4m_140b97854

// @f4 0x140b97880
namespace f4m_140b97880 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct IdleInputEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UIdleInputEvent@@@@)
template <>
class BSTEventSink<IdleInputEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<IdleInputEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<IdleInputEvent>* object, unsigned int flags)
{
    object->BSTEventSink<IdleInputEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b97880

// @f4 0x140b978d0
namespace f4m_140b978d0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_140b978d0(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140b978d0

// @f4 0x140b97920
namespace f4m_140b97920 {
extern "C" void FUN_140b933b0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140b97920(unsigned int flag);
};

void *ObjectStub::FUN_140b97920(unsigned int flag)
{
    FUN_140b933b0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140b97920

// @f4 0x140b97960
namespace f4m_140b97960 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140b97960(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140b97960

// @f4 0x140b97a50
namespace f4m_140b97a50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b97a50(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b97a50

// @f4 0x140b97af0
namespace f4m_140b97af0 {
struct BSTScatterTableEntry
{
    uint16_t Key;
    uint8_t pad02[6];
    const char* Value;
    BSTScatterTableEntry* pNext;
};

class BSTScatterTableKernel
{
public:
    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, uint32_t aHashValue,
                                      const uint16_t& aKey) const;

private:
    uint8_t gap00;
    uint32_t uiSize;
    uint8_t pad08[8];
    const BSTScatterTableEntry* pTerminator;
};

// src: PC_PDB_2019 0x140b97af0
const BSTScatterTableEntry* BSTScatterTableKernel::GetAt(const BSTScatterTableEntry* apTable,
                                                         uint32_t aHashValue,
                                                         const uint16_t& aKey) const
{
    const BSTScatterTableEntry* result = nullptr;
    if (apTable != nullptr)
    {
        const BSTScatterTableEntry* entry = &apTable[aHashValue & (uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
            do
            {
                if (entry->Key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry != nullptr && entry != pTerminator);
        }
    }
    return result;
}
}   // namespace f4m_140b97af0

// @f4 0x140b97b50
namespace f4m_140b97b50 {
void FUN_141b107a0(uint32_t *hash, uint32_t key, uint32_t seed);

struct HashEntry_140b97b50 {
    uint16_t key;       
    uint16_t unk02;     
    uint32_t unk04;     
    uint64_t value;     
    HashEntry_140b97b50 *next;    
};

struct HashTable_140b97b50 {
    uint32_t unk000;      
    uint32_t mask;        
    uint32_t unk008;      
    uint32_t unk00c;      
    HashEntry_140b97b50 *end;       
    uint64_t unk018;      
    HashEntry_140b97b50 *buckets;   
};

bool FUN_140b97b50(HashTable_140b97b50 *table, const uint16_t *key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    HashEntry_140b97b50 *found = 0;
    HashEntry_140b97b50 *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry_140b97b50 *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140b97b50

// @f4 0x140b97c00
namespace f4m_140b97c00 {
// BSTScatterTableEntry<ushort, char*>: one slot of the hash table.
struct UshortCharEntry {
    uint16_t key;
    void* value;
    UshortCharEntry* next;
};

// BSTScatterTableKernel for keys ushort and values char*: the counts of a hash table.
struct UshortCharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UshortCharEntry* GetNewEntry(UshortCharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UshortCharEntry* UshortCharEntryKernel::GetNewEntry(UshortCharEntry* entries)
{
    UshortCharEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140b97c00

// @f4 0x140b97cd0
namespace f4m_140b97cd0 {
// Does nothing (an empty override or callback).
void FUN_140b97cd0()
{
}
}   // namespace f4m_140b97cd0

// @f4 0x140b97ce0
namespace f4m_140b97ce0 {
// src: REASONED compares the selected unsigned field with zero.
bool IsByteAt258Positive(const uint8_t* fields) {
    return fields[600] > 0;
}
}   // namespace f4m_140b97ce0

// @f4 0x140b97cf0
namespace f4m_140b97cf0 {
// Returns the object pointer it is given.
void* FUN_140b97cf0(void* object)
{
    return object;
}
}   // namespace f4m_140b97cf0

// @f4 0x140b97d00
namespace f4m_140b97d00 {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject_140b97d00;

UnkObject_140b97d00* FUN_140b97d00(UnkObject_140b97d00* self)
{
    return self;
}
}   // namespace f4m_140b97d00

// @f4 0x140b97d10
namespace f4m_140b97d10 {
struct Obj {
    char m_pad_0x0[0x1b0];
    void* m_value;
};

void* FUN_140b97d10(Obj* self) { return self->m_value; }
}   // namespace f4m_140b97d10

// @f4 0x140b97d20
namespace f4m_140b97d20 {
// movzx eax, byte ptr [rcx + 0x1c4]. // src: reasoned name

unsigned char FUN_140b97d20(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x1c4);
}
}   // namespace f4m_140b97d20

// @f4 0x140b97d30
namespace f4m_140b97d30 {
// FUN_140b97d30: whether the 32-bit value at +0x1A8 is not zero.
// src: reasoned (name unknown)
struct Object_140b97d30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint32_t value;  // 1A8

    bool FUN_140b97d30();
};

bool Object_140b97d30::FUN_140b97d30()
{
    return value != 0;
}
}   // namespace f4m_140b97d30

// @f4 0x140b97d40
namespace f4m_140b97d40 {
extern int DAT_145a682d8;
extern unsigned char DAT_145a682d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcf170();

void* FUN_140b97d40()
{
    if ((DAT_145a682d8 & 1) == 0)
    {
        DAT_145a682d8 = DAT_145a682d8 | 1;
        FUN_141b41d40(DAT_145a682d0, "QuickData");
        FUN_142936bcc(FUN_142bcf170);
    }
    return DAT_145a682d0;
}
}   // namespace f4m_140b97d40

// @f4 0x140b97da0
namespace f4m_140b97da0 {
extern int DAT_145a682e8;
extern unsigned char DAT_145a682e0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcf180();

void* FUN_140b97da0()
{
    if ((DAT_145a682e8 & 1) == 0)
    {
        DAT_145a682e8 = DAT_145a682e8 | 1;
        FUN_141b41d40(DAT_145a682e0, "QuickInventory");
        FUN_142936bcc(FUN_142bcf180);
    }
    return DAT_145a682e0;
}
}   // namespace f4m_140b97da0

// @f4 0x140b97e00
namespace f4m_140b97e00 {
extern int DAT_145a682f8;
extern unsigned char DAT_145a682f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcf190();

void* FUN_140b97e00()
{
    if ((DAT_145a682f8 & 1) == 0)
    {
        DAT_145a682f8 = DAT_145a682f8 | 1;
        FUN_141b41d40(DAT_145a682f0, "QuickMap");
        FUN_142936bcc(FUN_142bcf190);
    }
    return DAT_145a682f0;
}
}   // namespace f4m_140b97e00

// @f4 0x140b97e60
namespace f4m_140b97e60 {
extern int DAT_145a68308;
extern unsigned char DAT_145a68300[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcf1a0();

void* FUN_140b97e60()
{
    if ((DAT_145a68308 & 1) == 0)
    {
        DAT_145a68308 = DAT_145a68308 | 1;
        FUN_141b41d40(DAT_145a68300, "QuickRadio");
        FUN_142936bcc(FUN_142bcf1a0);
    }
    return DAT_145a68300;
}
}   // namespace f4m_140b97e60

// @f4 0x140b97ec0
namespace f4m_140b97ec0 {
extern int DAT_145a68318;
extern unsigned char DAT_145a68310[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcf1b0();

void* FUN_140b97ec0()
{
    if ((DAT_145a68318 & 1) == 0)
    {
        DAT_145a68318 = DAT_145a68318 | 1;
        FUN_141b41d40(DAT_145a68310, "QuickStats");
        FUN_142936bcc(FUN_142bcf1b0);
    }
    return DAT_145a68310;
}
}   // namespace f4m_140b97ec0

// @f4 0x140b97f30
namespace f4m_140b97f30 {
extern int DAT_145a68328;
extern unsigned char DAT_145a68320[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcf1c0();

void* FUN_140b97f30()
{
    if ((DAT_145a68328 & 1) == 0)
    {
        DAT_145a68328 = DAT_145a68328 | 1;
        FUN_141b41d40(DAT_145a68320, "Select");
        FUN_142936bcc(FUN_142bcf1c0);
    }
    return DAT_145a68320;
}
}   // namespace f4m_140b97f30

// @f4 0x140b97fe0
namespace f4m_140b97fe0 {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount);

void FUN_140b97fe0(EntryQueue* queue, void* item)
{
    if (!item)
        return;

    FUN_1400244d0(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == item)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace f4m_140b97fe0
