// src/f4staging/f4blk_141db0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x141dbb030
namespace f4m_141dbb030 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141dbb030: hash a 64-bit value with the supplied seed.
uint32_t FUN_141dbb030(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141dbb030

// @f4 0x141dbb050
namespace f4m_141dbb050 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_141dbb050(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_141dbb050

// @f4 0x141dbb070
namespace f4m_141dbb070 {
class BSThread;
class bhkThreadMemoryRouter
{
public:
    ~bhkThreadMemoryRouter();
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    volatile long lRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pPointer;
        if (p && !_InterlockedDecrement(&p->lRefCount))
            delete p;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* pPointer;
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple& operator=(const BSTTuple& arRHS)
    {
        if (&arRHS != this) {
            First = arRHS.First;
            Second = arRHS.Second;
        }
        return *this;
    }
    T1 First;
    T2 Second;
};

struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry() { pNext = 0; }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    K Key;                          // +0x00
    V Value;                        // +0x08
    BSTScatterTableEntry* pNext;    // +0x18
};

template <class K, class V, unsigned int N, template <class> class HashPolicy>
struct BSTStaticHashMapBase
{
    template <class E>
    struct Allocator;
};

template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor
    {
        bool operator()(value_type& arValue)
        {
            rValue = arValue;
            return true;
        }
        value_type& rValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, F& arFunctor);

    unsigned int uiPad00;
    unsigned int uiCapacity;    // +0x04
    unsigned int uiFree;        // +0x08
    unsigned int uiLastFree;    // +0x0c
    entry_type* pSentinel;      // +0x10
};

typedef BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount>, unsigned int> RouterTuple;
typedef BSTScatterTableEntry<const BSThread*, RouterTuple, BSTScatterTableDefaultKVStorage> RouterEntry;
typedef BSTScatterTableTraits<const BSThread*, RouterTuple, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const BSThread*>,
    BSTStaticHashMapBase<const BSThread*, RouterTuple, 96, BSTScatterTableDefaultHashPolicy>::Allocator<RouterEntry>,
    128> RouterTraits;
typedef BSTScatterTableKernel<RouterTraits> RouterKernel;

// src: PC_PDB_2019 0x141dbb070
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, F& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (pEntry->pNext) {
            entry_type* pPrev = 0;
            do {
                if (pEntry->Key == arKey && arFunctor(pEntry->Value)) {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pSentinel) {
                        if (pPrev)
                            pPrev->pNext = pSentinel;
                        pEntry->~entry_type();
                    } else {
                        pEntry->~entry_type();
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pSentinel);
        }
    }
    return bRemoved;
}

template bool RouterKernel::ConditionalRemoveAt<RouterKernel::AlwaysMatchExtractValueFunctor>(RouterEntry*, unsigned int, const BSThread* const&, RouterKernel::AlwaysMatchExtractValueFunctor&);
}   // namespace f4m_141dbb070

// @f4 0x141dbb190
namespace f4m_141dbb190 {
void FUN_141dbbbf0(void* dest, void* src);

struct HashNode_141dbb190 {
    uint64_t key;       
    uint64_t unk08;     
    uint64_t unk10;     
    HashNode_141dbb190* next; 
};

struct HashTable_141dbb190 {
    uint32_t unk00;     
    uint32_t mask;      
    uint64_t unk08;     
    HashNode_141dbb190* end; 
};

struct ValueSlot_141dbb190 {
    uint64_t unk00;     
    uint32_t unk08;     
};

bool FUN_141dbb190(HashTable_141dbb190* table, HashNode_141dbb190* buckets, uint32_t hash, uint64_t* key, ValueSlot_141dbb190* out)
{
    HashNode_141dbb190* found = 0;

    if (buckets) {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        HashNode_141dbb190* node = (HashNode_141dbb190*)((char*)buckets + index * 32);
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
                if (!node)
                    break;
            } while (node != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        ValueSlot_141dbb190* slot = (ValueSlot_141dbb190*)&found->unk08;
        if (slot != (ValueSlot_141dbb190*)((char*)out + 0)) {
            FUN_141dbbbf0(out, slot);
            out->unk08 = slot->unk08;
        }
    }

    return result;
}
}   // namespace f4m_141dbb190

// @f4 0x141dbb230
namespace f4m_141dbb230 {
struct RefCountedBlock;
void FUN_141dd6350(RefCountedBlock*);
void FUN_141b0f2e0(void*,void*,bool);
void FUN_141b0f450(void*,int*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct Object_141dbb230 {
    void* key;
    void* value;
    uint64_t unk10;
    void* unk18;
};

struct Table_141dbb230 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t pad[0x1008];
    Object_141dbb230* entries;
};

typedef void (*Callback_141dbb230)(Object_141dbb230*, void** value);

void FUN_141dbb230(Table_141dbb230* table, Callback_141dbb230 callback, bool freeEntries)
{
    Object_141dbb230* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        while (remaining--)
        {
            if (entry->unk18 != 0)
            {
                callback(entry, &entry->value);
                void* object = entry->value;
                entry->unk18 = 0;
                if (object != nullptr && _InterlockedDecrement((long*)object) == 0)
                {
                    FUN_141dd6350((RefCountedBlock*)object);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450((void*)&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0((void*)&DAT_1438cc980, object, 0);
                }
            }
            ++entry;
        }
        if (freeEntries)
        {
            table->count = 0;
            table->entries = nullptr;
        }
    }
    else
    {
        table->count = 0;
    }
    table->unk08 = table->count;
    table->unk0c = table->count;
}
}   // namespace f4m_141dbb230

// @f4 0x141dbb320
namespace f4m_141dbb320 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSThread;
struct RouterObject {
    volatile long refCount;
};
struct RouterPtr {
    RouterObject* pPtr;
    RouterPtr(const RouterPtr& arOther) : pPtr(arOther.pPtr) {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->refCount);
    }
    RouterPtr& FUN_141dbbbf0(const RouterPtr& arOther);
};
struct RouterValue {
    RouterPtr router;
    unsigned int uiCount;
    RouterValue(const RouterValue& arOther) : router(arOther.router), uiCount(arOther.uiCount) {}
    RouterValue& operator=(const RouterValue& arOther) {
        if (&arOther != this) {
            router.FUN_141dbbbf0(arOther.router);
            uiCount = arOther.uiCount;
        }
        return *this;
    }
};
struct HandlePair {
    BSThread const* key;
    RouterValue value;
    HandlePair(BSThread const* const& aKey, const RouterValue& aValue) : key(aKey), value(aValue) {}
};
struct HandleEntry {
    HandlePair pair;
    HandleEntry* next;
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* FUN_141dbc0b0(HandleEntry* apEntries);
    bool FUN_141dbb320(HandleEntry* apTable, unsigned int auiHashValue, BSThread const* const& aKey, const RouterValue& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x141dbb320
bool HandleKernel::FUN_141dbb320(HandleEntry* apTable, unsigned int auiHashValue, BSThread const* const& aKey, const RouterValue& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            new (&pEntry->pair) HandlePair(aKey, aValue);
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->pair.key == aKey) {
                    pIter->pair.value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = FUN_141dbc0b0(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->pair.key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        new (&pFree->pair) HandlePair(aKey, aValue);
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        new (&pEntry->pair) HandlePair(aKey, aValue);
                                    pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_141dbb320

// @f4 0x141dbb4d0
namespace f4m_141dbb4d0 {
extern "C" {
void FUN_141b10830(unsigned int* outSlot, void*, unsigned int);
unsigned char FUN_141dbb320(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void FUN_141dbc650(void* self);
}

struct EntryOwner_141dbb4d0
{
    char pad_0[0x1018];
    void* entryList_1018;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_141dbb4d0(EntryOwner_141dbb4d0* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    FUN_141b10830(&slot, *item, 0);
    index = slot;
    result = FUN_141dbb320(self, self->entryList_1018, index, item, arg3, arg4);
    while (result == 0)
    {
        FUN_141dbc650(self);
        result = FUN_141dbb320(self, self->entryList_1018, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_141dbb4d0

// @f4 0x141dbb8c0
namespace f4m_141dbb8c0 {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct RefCountedData_140ed8d00_141dbb8c0 {
    volatile long refCount;
};

void FUN_141dd6350(RefCountedData_140ed8d00_141dbb8c0* data);

struct RefHolder_140ed8d00_141dbb8c0 {
    uint64_t unk00;
    RefCountedData_140ed8d00_141dbb8c0* data;
};

void FUN_141dbb8c0(RefHolder_140ed8d00_141dbb8c0* holder)
{
    RefCountedData_140ed8d00_141dbb8c0* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        FUN_141dd6350(data);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_141dbb8c0

// @f4 0x141dbb920
namespace f4m_141dbb920 {
// FUN_141dbb920: clears the cached pointer and drops the shared block's reference; the last
// reference tears down the block and returns the block to the small-block pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedBlock
{
    void FUN_141dd6350();

    long refCount;
};

struct SharedHandle
{
    void FUN_141dbb920();

    void* unk00;
    SharedBlock* block;
    void* unk10;
    void* cached;
};

void SharedHandle::FUN_141dbb920()
{
    SharedBlock* shared = block;
    cached = 0;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
        shared->FUN_141dd6350();
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, shared, 0);
    }
}
}   // namespace f4m_141dbb920

// @f4 0x141dbb980
namespace f4m_141dbb980 {
// Does nothing (an empty override or callback).
void FUN_141dbb980()
{
}
}   // namespace f4m_141dbb980

// @f4 0x141dbb990
namespace f4m_141dbb990 {
extern void* DAT_1465442f0;

void FUN_141dbb990()
{
    DAT_1465442f0 = 0;
}
}   // namespace f4m_141dbb990

// @f4 0x141dbb9a0
namespace f4m_141dbb9a0 {
extern void* DAT_1465442f0;

void FUN_141dbb9a0()
{
    DAT_1465442f0 = 0;
}
}   // namespace f4m_141dbb9a0

// @f4 0x141dbb9b0
namespace f4m_141dbb9b0 {
// Does nothing (an empty override or callback).
void FUN_141dbb9b0()
{
}
}   // namespace f4m_141dbb9b0

// @f4 0x141dbb9c0
namespace f4m_141dbb9c0 {
struct RefCountedBlock;

// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock_141dbb9c0
{
    volatile long refCount;
};
void FUN_141dd6350(RefCountedBlock*);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_141dbb9c0(RefCountedBlock_141dbb9c0** slot)
{
    RefCountedBlock_141dbb9c0* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_141dd6350((RefCountedBlock*)object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141dbb9c0

// @f4 0x141dbba40
namespace f4m_141dbba40 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_141dd6350(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_141dbba40(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_141dd6350(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141dbba40

// @f4 0x141dbbab0
namespace f4m_141dbbab0 {
extern unsigned char DAT_142e43738[];  // HavokThreadMemorySink vftable
extern unsigned char DAT_142e137f0[];  // BSTEventSink<BSThreadEvent::ThreadEvent> vftable
extern unsigned char DAT_1438cc980[];  // MemoryManager buffer
extern unsigned DAT_1438cce00;         // MemoryManager init fence
extern unsigned DAT_143853c8c;         // thread-memory map size
extern unsigned DAT_143853c90;         // thread-memory map free count
extern unsigned DAT_143853c94;         // thread-memory map last free count
extern void* DAT_143854ca0;            // thread-memory map table
extern void* DAT_1465442f0;            // singleton instance pointer

// Thread-local allocation tag at .tls + 0x9c0.
extern "C" __declspec(thread) int DAT_146a8c9c0;

extern void FUN_141b1d080(void* apSink);                        // BSThreadEvent::UnregisterSink
extern void FUN_141dbc250(void* apKey, void* apValue);          // map slot functor
extern void FUN_141dd6350(void* apRouter);                      // bhkThreadMemoryRouter::~bhkThreadMemoryRouter
extern void FUN_141b0f450(void* apBuffer, void* apFence);       // MemoryManager::UpdateInitState
extern void FUN_141b0f2e0(void* apBuffer, void* apObject, bool abZero); // MemoryManager::Deallocate

// One slot of the thread-memory router map.  src: PDB 1.10.155
struct RouterTableEntry
{
    const void* pKey;              // 0x00  BSThread const*
    void* pRouter;                 // 0x08  BSTSmartPointer<bhkThreadMemoryRouter>
    unsigned int uiHash;           // 0x10
    char pad[4];                   // 0x14
    RouterTableEntry* pNext;       // 0x18
};

// Saves the thread-local allocation tag on construction.
struct ThreadMemorySinkTagGuard
{
    int saved;
    ThreadMemorySinkTagGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 50; }
};

struct HavokThreadMemorySink
{
    void* __vftable;  // 0x00
};

// ~HavokThreadMemorySink  // src: PC_PDB_2019 0x141dbbab0
void FUN_141dbbab0(HavokThreadMemorySink* self)
{
    self->__vftable = (void*)DAT_142e43738;
    ThreadMemorySinkTagGuard guard;

    FUN_141b1d080(DAT_1465442f0);

    RouterTableEntry* pTable = (RouterTableEntry*)DAT_143854ca0;
    unsigned int uiSize;
    if (pTable != nullptr)
    {
        uiSize = DAT_143853c8c;
        if (uiSize != 0)
        {
            do
            {
                --uiSize;
                if (pTable->pNext != nullptr)
                {
                    FUN_141dbc250(&pTable->pKey, &pTable->pRouter);
                    void* pRouter = pTable->pRouter;
                    pTable->pNext = nullptr;
                    if (pRouter != nullptr &&
                        _InterlockedDecrement((long*)pRouter) == 0)
                    {
                        FUN_141dd6350(pRouter);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(DAT_1438cc980, pRouter, false);
                    }
                }
                ++pTable;
            } while (uiSize != 0);
            uiSize = DAT_143853c8c;
        }
    }
    else
    {
        uiSize = 0;
        DAT_143853c8c = 0;
    }

    DAT_143853c90 = uiSize;
    DAT_143853c94 = uiSize;
    DAT_146a8c9c0 = guard.saved;
    DAT_1465442f0 = nullptr;
    self->__vftable = (void*)DAT_142e137f0;
}
}   // namespace f4m_141dbbab0

// @f4 0x141dbbbf0
namespace f4m_141dbbbf0 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141dd6350(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_141dbbbf0(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_141dd6350(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_141dbbbf0

// @f4 0x141dbbc70
namespace f4m_141dbbc70 {
// Intrusive ref-counted smart pointer assignment (refcount at offset 0); frees the old object when its count reaches zero.

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct RefCountedObject
{
    volatile long refCount;
};

void FUN_141dd6350(RefCountedObject* a_object);

struct RefCountedPtr_141dbbc70
{
    RefCountedObject* ptr;
};

RefCountedPtr_141dbbc70* FUN_141dbbc70(RefCountedPtr_141dbbc70* a_this, RefCountedObject* a_rhs)
{
    RefCountedObject* old = a_this->ptr;
    if (a_rhs != old) {
        if (a_rhs) {
            _InterlockedIncrement(&a_rhs->refCount);
        }
        a_this->ptr = a_rhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            FUN_141dd6350(old);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return a_this;
}
}   // namespace f4m_141dbbc70

// @f4 0x141dbbce0
namespace f4m_141dbbce0 {
void FUN_141dbbbf0(void* target, const void* source);

// Assigns the source to the target: the common part with FUN_141dbbbf0 and the 32-bit value at +0x8, unless both are
// the same object; returns the target.
char* FUN_141dbbce0(char* target, const char* source)
{
    if (source != target) {
        FUN_141dbbbf0(target, source);
        *reinterpret_cast<uint32_t*>(target + 8) = *reinterpret_cast<const uint32_t*>(source + 8);
    }
    return target;
}
}   // namespace f4m_141dbbce0

// @f4 0x141dbbd30
namespace f4m_141dbbd30 {
void FUN_141dbbbf0(void* target, const void* source);

// Assigns the source to the object the holder points to (FUN_141dbbbf0 and the 32-bit value at +0x8), unless it is
// that object; answers true.
bool FUN_141dbbd30(char** holder, void* unused, const char* source)
{
    char* target = *holder;
    if (source != target) {
        FUN_141dbbbf0(target, source);
        *reinterpret_cast<uint32_t*>(target + 8) = *reinterpret_cast<const uint32_t*>(source + 8);
    }
    return true;
}
}   // namespace f4m_141dbbd30

// @f4 0x141dbbd70
namespace f4m_141dbbd70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141dd6350(void*, int);

Object* FUN_141dbbd70(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m8;
    apArg1->m18 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            FUN_141dd6350(value, apArg2);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141dbbd70

// @f4 0x141dbbe20
namespace f4m_141dbbe20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141dbbab0(void*, int);

void* FUN_141dbbe20(void* apArg1, int apArg2)
{
    FUN_141dbbab0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141dbbe20

// @f4 0x141dbbe80
namespace f4m_141dbbe80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141dd6350(void*, int);

void* FUN_141dbbe80(void* apArg1, int apArg2)
{
    FUN_141dd6350(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141dbbe80

// @f4 0x141dbbfa0
namespace f4m_141dbbfa0 {
struct Arg1;
struct Object;
struct Local8;

struct Arg1
{
	unsigned __int64 u0;
};

struct Member8_Object
{
	char data[0x1018];
	unsigned __int64 u1018;
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

void FUN_141b10830(void*, unsigned __int64, unsigned int);
void FUN_141dbb190(void*, unsigned __int64, unsigned int, Arg1*, unsigned __int64);

void FUN_141dbbfa0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Member8_Object* t = &apThis->k8;
	Local8 kLocal8;
	FUN_141b10830(&kLocal8, apArg1->u0, 0);
	FUN_141dbb190(t, t->u1018, kLocal8.u0, apArg1, auiArg2);
}
}   // namespace f4m_141dbbfa0
