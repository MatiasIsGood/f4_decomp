// src/f4staging/f4blk_141b80000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x141b82030
namespace f4m_141b82030 {
// A callback that has nothing to give: clears the pointer it is handed in its fourth argument and returns 0.
// The first three arguments are not read.
int FUN_141b82030(void* a_unused1, void* a_unused2, void* a_unused3, void** a_out)
{
	*a_out = 0;
	return 0;
}
}   // namespace f4m_141b82030

// @f4 0x141b82150
namespace f4m_141b82150 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141b82150(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141b82150(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141b82150

// @f4 0x141b82210
namespace f4m_141b82210 {
// The lock's acquire and release entry points.  src: traced callees
extern "C" void FUN_141b10930(BSSpinLock* lock);
extern "C" void FUN_141b10bf0(BSSpinLock* lock);

// One hash bucket: a key, the stored value and the chain link.  src: reasoned name
struct HashNode {
    int32_t key;      // +0x00
    uint32_t pad04;   // +0x04
    void* value;      // +0x08
    HashNode* next;   // +0x10
};

// The hashed table and the lock that guards it.  src: reasoned name
struct HashTable {
    uint32_t field00;      // +0x00
    BSSpinLock lock;       // +0x04
    char pad00c[0x10];
    uint32_t bucketCount;  // +0x1c
    char pad020[8];
    HashNode* chainEnd;    // +0x28
    char pad030[0xc00];
    HashNode* buckets;     // +0xc30
};

// Holds the spin lock for the length of the enclosing scope.  src: reasoned name
class LockGuard {
public:
    // Acquires the lock through the reference; the member keeps it for release.
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { FUN_141b10930(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            FUN_141b10bf0(m_lock);
    }

    BSSpinLock* m_lock;
};

// Looks a key up under the table's lock and reports the stored value.
// src: reasoned name
bool FUN_141b82210(HashTable* self, int32_t key, void** out)
{
    LockGuard guard(self->lock);

    HashNode* found = NULL;
    HashNode* buckets = self->buckets;
    if (buckets != NULL) {
        HashNode* node = &buckets[key & (self->bucketCount - 1)];
        if (node != NULL) {
            if (node->next != NULL) {
                do {
                    if (node->key == key) {
                        found = node;
                        break;
                    }
                    node = node->next;
                } while (node != NULL && node != self->chainEnd);
            }
        }
    }

    bool ok = found != NULL;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_141b82210

// @f4 0x141b822d0
namespace f4m_141b822d0 {
// BSTScatterTableEntry<uint, BSResource::IEntryDB*>: one slot of the hash table.
struct UintBSResource_IEntryDBEntry {
    uint32_t key;
    void* value;
    UintBSResource_IEntryDBEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSResource::IEntryDB*: the counts of a hash table.
struct UintBSResource_IEntryDBEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSResource_IEntryDBEntry* GetNewEntry(UintBSResource_IEntryDBEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSResource_IEntryDBEntry* UintBSResource_IEntryDBEntryKernel::GetNewEntry(UintBSResource_IEntryDBEntry* entries)
{
    UintBSResource_IEntryDBEntry* entry = nullptr;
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
}   // namespace f4m_141b822d0

// @f4 0x141b82390
namespace f4m_141b82390 {
extern unsigned char DAT_145c07f60[];
extern void* DAT_145c07ec8;
void* FUN_141b80270(void*);

void FUN_141b82390()
{
    if (DAT_145c07ec8 == 0)
    {
        DAT_145c07ec8 = FUN_141b80270(DAT_145c07f60);
    }
}
}   // namespace f4m_141b82390

// @f4 0x141b823c0
namespace f4m_141b823c0 {
extern unsigned char DAT_145c08bd0[];
extern void* DAT_145c07ed8;
void* FUN_141b803d0(void*);

void FUN_141b823c0()
{
    if (DAT_145c07ed8 == 0)
    {
        DAT_145c07ed8 = FUN_141b803d0(DAT_145c08bd0);
    }
}
}   // namespace f4m_141b823c0

// @f4 0x141b82470
namespace f4m_141b82470 {
extern unsigned char DAT_145c07f20[];
extern void* DAT_145c07ec0;
void* FUN_141b80520(void*);

void FUN_141b82470()
{
    if (DAT_145c07ec0 == 0)
    {
        DAT_145c07ec0 = FUN_141b80520(DAT_145c07f20);
    }
}
}   // namespace f4m_141b82470

// @f4 0x141b824a0
namespace f4m_141b824a0 {
extern unsigned char DAT_145c07f60[];
extern void* DAT_145c07ec8;
void* FUN_141b80270(void*);

void FUN_141b824a0()
{
    if (DAT_145c07ec8 == 0)
    {
        DAT_145c07ec8 = FUN_141b80270(DAT_145c07f60);
    }
}
}   // namespace f4m_141b824a0

// @f4 0x141b824d0
namespace f4m_141b824d0 {
extern unsigned char DAT_145c08bd0[];
extern void* DAT_145c07ed8;
void* FUN_141b803d0(void*);

void FUN_141b824d0()
{
    if (DAT_145c07ed8 == 0)
    {
        DAT_145c07ed8 = FUN_141b803d0(DAT_145c08bd0);
    }
}
}   // namespace f4m_141b824d0

// @f4 0x141b82500
namespace f4m_141b82500 {
struct BSSpinLock_FUN_141b10910 : BSSpinLock {
    BSSpinLock_FUN_141b10910() throw();
};

extern void* DAT_145c07ed0;
extern char DAT_145c07f90[];
extern BSSpinLock_FUN_141b10910 DAT_145c07f94;
extern const char DAT_143847680[];
extern const void* DAT_145c07fb8;
extern uint64_t DAT_145c07fac;
extern uint32_t DAT_145c07fb4;
extern uint64_t DAT_145c08bc0;


void FUN_141b82500()
{
	if (!DAT_145c07ed0) {
		DAT_145c07ed0 = DAT_145c07f90;
		DAT_145c07f94.BSSpinLock_FUN_141b10910::BSSpinLock_FUN_141b10910();
		DAT_145c07ed0 = DAT_145c07f90;
		DAT_145c07fac = 0;
		DAT_145c07fb8 = DAT_143847680;
		DAT_145c07fb4 = 0;
		DAT_145c08bc0 = 0;
	}
}
}   // namespace f4m_141b82500

// @f4 0x141b825e0
namespace f4m_141b825e0 {
extern unsigned char DAT_145c07f20[];
extern void* DAT_145c07ec0;
void* FUN_141b80520(void*);

void FUN_141b825e0()
{
    if (DAT_145c07ec0 == 0)
    {
        DAT_145c07ec0 = FUN_141b80520(DAT_145c07f20);
    }
}
}   // namespace f4m_141b825e0

// @f4 0x141b82630
namespace f4m_141b82630 {
// The engine's fixed string; only its copy constructor is needed here.
// src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs) throw();

    void* handle;                    // 0x00
};

// A BSTArray of fixed strings with the heap allocator: data@0, capacity@8
// through the allocator, element count at 0x10 through the base.
// src: modding community (BSTArray)
struct BSFixedStringArray {
    BSTArrayHeapAllocator alloc;     // 0x00
    BSTArrayBase base;               // 0x10
};

extern "C" bool FUN_141b10e10(BSTArrayBase* apBase, BSTArrayBase::IAllocatorFunctor* apFunctor,
                              void* apData, uint32_t aCapacity, uint32_t aIndex, uint32_t aItemSize);

// Inserts a copy of the string at the given index.  src: reasoned name
// (BSTArray<BSFixedString, BSTArrayHeapAllocator>::Insert)
bool BSFixedStringArray_Insert(BSFixedStringArray* self, uint32_t index, const BSFixedString& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->alloc);
    bool inserted = FUN_141b10e10(&self->base, &functor, self->alloc.data, self->alloc.capacity,
                                  index, sizeof(BSFixedString));

    if (inserted) {
        BSFixedString* pElement = &((BSFixedString*)self->alloc.data)[index];
        if (pElement)
            new (pElement) BSFixedString(value);
    }

    return inserted;
}
}   // namespace f4m_141b82630

// @f4 0x141b82830
namespace f4m_141b82830 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_141b82830(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_141b82830(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_141b82830

// @f4 0x141b82870
namespace f4m_141b82870 {
struct GlobalService
{
    virtual void Destroy(unsigned flags);
};

extern GlobalService* DAT_145c07ec8;

void FUN_141b82870()
{
    if (DAT_145c07ec8)
    {
        DAT_145c07ec8->Destroy(0);
        DAT_145c07ec8 = 0;
    }
}
}   // namespace f4m_141b82870

// @f4 0x141b828a0
namespace f4m_141b828a0 {
// BSResource::`anonymous_namespace'::EventSources: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_EventSources {
public:
    virtual ~BSResource_Anonymous_namespace_EventSources();
};

extern BSResource_Anonymous_namespace_EventSources* g_145c07ed8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::`anonymous_namespace'::EventSources,BSTSingletonSDMOpStaticBuffer>
struct BSResource_Anonymous_namespace_EventSourcesSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_EventSourcesSDM::KillSDM()
{
    if (g_145c07ed8) {
        g_145c07ed8->~BSResource_Anonymous_namespace_EventSources();
        g_145c07ed8 = nullptr;
    }
}
}   // namespace f4m_141b828a0

// @f4 0x141b828d0
namespace f4m_141b828d0 {
extern void* DAT_145c07ed0;

void FUN_141b80780(void* object);

void FUN_141b828d0()
{
    void* object = DAT_145c07ed0;
    if (object != 0)
    {
        FUN_141b80780((char*)object + 0x18);
        DAT_145c07ed0 = 0;
    }
}
}   // namespace f4m_141b828d0

// @f4 0x141b82900
namespace f4m_141b82900 {
// Polymorphic singleton owned by a global pointer.
class GlobalSingletonObject {
public:
    virtual ~GlobalSingletonObject();
};

extern GlobalSingletonObject* DAT_145c07eb8;

// src: reasoned name; destroys the global singleton in place and clears the pointer.
void ShutdownGlobalSingleton()
{
    if (DAT_145c07eb8) {
        DAT_145c07eb8->~GlobalSingletonObject();
        DAT_145c07eb8 = 0;
    }
}
}   // namespace f4m_141b82900

// @f4 0x141b82930
namespace f4m_141b82930 {
// BSResource::`anonymous_namespace'::GlobalPaths: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_GlobalPaths {
public:
    virtual ~BSResource_Anonymous_namespace_GlobalPaths();
};

extern BSResource_Anonymous_namespace_GlobalPaths* g_145c07ec0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::`anonymous_namespace'::GlobalPaths,BSTSingletonSDMOpStaticBuffer>
struct BSResource_Anonymous_namespace_GlobalPathsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_GlobalPathsSDM::KillSDM()
{
    if (g_145c07ec0) {
        g_145c07ec0->~BSResource_Anonymous_namespace_GlobalPaths();
        g_145c07ec0 = nullptr;
    }
}
}   // namespace f4m_141b82930

// @f4 0x141b82960
namespace f4m_141b82960 {
// BSResource::`anonymous_namespace'::DevNull: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_DevNull {
public:
    virtual ~BSResource_Anonymous_namespace_DevNull();
};

extern BSResource_Anonymous_namespace_DevNull* g_145c07ec8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::DevNull,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::DevNull>>>
struct BSResource_Anonymous_namespace_DevNullSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_DevNullSDMBase::KillSDM()
{
    if (g_145c07ec8) {
        g_145c07ec8->~BSResource_Anonymous_namespace_DevNull();
        g_145c07ec8 = nullptr;
    }
}
}   // namespace f4m_141b82960

// @f4 0x141b82990
namespace f4m_141b82990 {
// BSResource::`anonymous_namespace'::EventSources: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_EventSources {
public:
    virtual ~BSResource_Anonymous_namespace_EventSources();
};

extern BSResource_Anonymous_namespace_EventSources* g_145c07ed8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::EventSources,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::EventSources>>>
struct BSResource_Anonymous_namespace_EventSourcesSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_EventSourcesSDMBase::KillSDM()
{
    if (g_145c07ed8) {
        g_145c07ed8->~BSResource_Anonymous_namespace_EventSources();
        g_145c07ed8 = nullptr;
    }
}
}   // namespace f4m_141b82990

// @f4 0x141b829c0
namespace f4m_141b829c0 {
extern void* DAT_145c07ed0;

void FUN_141b80780(void* object);

void FUN_141b829c0()
{
    void* object = DAT_145c07ed0;
    if (object != 0)
    {
        FUN_141b80780((char*)object + 0x18);
        DAT_145c07ed0 = 0;
    }
}
}   // namespace f4m_141b829c0

// @f4 0x141b829f0
namespace f4m_141b829f0 {
// BSResource::`anonymous_namespace'::GlobalLocations: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_GlobalLocations {
public:
    virtual ~BSResource_Anonymous_namespace_GlobalLocations();
};

extern BSResource_Anonymous_namespace_GlobalLocations* g_145c07eb8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::GlobalLocations,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::GlobalLocations>>>
struct BSResource_Anonymous_namespace_GlobalLocationsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_GlobalLocationsSDMBase::KillSDM()
{
    if (g_145c07eb8) {
        g_145c07eb8->~BSResource_Anonymous_namespace_GlobalLocations();
        g_145c07eb8 = nullptr;
    }
}
}   // namespace f4m_141b829f0

// @f4 0x141b82a20
namespace f4m_141b82a20 {
// BSResource::`anonymous_namespace'::GlobalPaths: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_GlobalPaths {
public:
    virtual ~BSResource_Anonymous_namespace_GlobalPaths();
};

extern BSResource_Anonymous_namespace_GlobalPaths* g_145c07ec0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::GlobalPaths,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::GlobalPaths>>>
struct BSResource_Anonymous_namespace_GlobalPathsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_GlobalPathsSDMBase::KillSDM()
{
    if (g_145c07ec0) {
        g_145c07ec0->~BSResource_Anonymous_namespace_GlobalPaths();
        g_145c07ec0 = nullptr;
    }
}
}   // namespace f4m_141b82a20

// @f4 0x141b82a50
namespace f4m_141b82a50 {
// src: PC_PDB_2019 0x141b82a50
// BSResource::`anonymous namespace'::GlobalPaths::MakeName (BSResource/BSResource.cpp): copies a path with its separators
// normalised and makes sure it ends in a separator.

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    void* pData;   // 00 BSStringPool::Entry*
};

namespace BSResource
{
    unsigned int QPathSeparator();

    namespace
    {
        // src: PC_PDB_2019
        class GlobalPaths
        {
        public:
            void MakeName(BSFixedString& aResult, const char* apPath);
        };

        void GlobalPaths::MakeName(BSFixedString& aResult, const char* apPath)
        {
            char buffer[260];
            const char* pSrc = apPath;
            char* pDest = buffer;
            unsigned int uiLeft = 258;
            for (int c = *pSrc; c && uiLeft--; c = *++pSrc)
            {
                if (c == '/' || c == '\\')
                    *pDest = char(QPathSeparator());
                else
                    *pDest = char(c);
                ++pDest;
            }
            if (pSrc > apPath)
            {
                if (pDest[-1] == '/' || pDest[-1] == '\\')
                {
                    pDest[-1] = char(QPathSeparator());
                }
                else
                {
                    *pDest++ = char(QPathSeparator());
                    *pDest = 0;
                }
            }
            aResult = buffer;
        }
    }
}
}   // namespace f4m_141b82a50

// @f4 0x141b82b10
namespace f4m_141b82b10 {
class Job_141b82b10 {
public:
    virtual void Slot00();
    virtual int Slot01();
    bool done;  // 08
};

// src: reasoned; runs the job once (slot 1) and marks it done on success; returns the job result. Name unknown.
int FUN_141b82b10(Job_141b82b10* job)
{
    if (!job->done) {
        int result = job->Slot01();
        if (result == 0) {
            job->done = true;
        }
        return result;
    }
    return 0;
}
}   // namespace f4m_141b82b10

// @f4 0x141b82b40
namespace f4m_141b82b40 {
struct BSTEventSinkBSResource_NameFoundEvent;  // BSTEventSink<BSResource::NameFoundEvent>

// BSTArray<BSTEventSink<BSResource::NameFoundEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_NameFoundEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_NameFoundEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSResource_NameFoundEvent*));
}
}   // namespace f4m_141b82b40

// @f4 0x141b82b70
namespace f4m_141b82b70 {
struct BSFixedString;  // BSFixedString

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSFixedStringArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSFixedString) */);
}
}   // namespace f4m_141b82b70

// @f4 0x141b82ba0
namespace f4m_141b82ba0 {
// Does nothing (an empty override or callback).
void FUN_141b82ba0()
{
}
}   // namespace f4m_141b82ba0

// @f4 0x141b82bb0
namespace f4m_141b82bb0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b82bb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141b82bb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141b82bb0;
class Unknown141b82bb0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141b82bb0 {
public:
    virtual ~UnknownSink141b82bb0();
    virtual int ProcessEvent(const UnknownEvent141b82bb0* event, Unknown141b82bb0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141b82bb0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141b82bb0*> sinks;
    BSTArray<UnknownSink141b82bb0*> pendingRegisters;
    BSTArray<UnknownSink141b82bb0*> pendingUnregisters;
    int8_t notifying;

    void FUN_141b82bb0(const UnknownEvent141b82bb0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141b82bb0::FUN_141b82bb0(const UnknownEvent141b82bb0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141b82bb0

// @f4 0x141b82eb0
namespace f4m_141b82eb0 {
extern "C" void* FUN_141b71750(void* self);
extern "C" void FUN_141b717a0(void* self, void* a, void* b, void* c);
extern "C" void FUN_141b71640(void* self);

extern "C" void FUN_141b82eb0(void* self, void* a, void* b)
{
    void* local;
    void* result = FUN_141b71750(&local);
    FUN_141b717a0(result, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8), a, b);
    FUN_141b71640(local);
}
}   // namespace f4m_141b82eb0

// @f4 0x141b82f00
namespace f4m_141b82f00 {
extern char DAT_145c07f60;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b82f00() const;
};

const void* BGSProcedureRangeExecState::FUN_141b82f00() const
{
    return &DAT_145c07f60;
}
}   // namespace f4m_141b82f00

// @f4 0x141b82f10
namespace f4m_141b82f10 {
extern char DAT_145c08bd0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b82f10() const;
};

const void* BGSProcedureRangeExecState::FUN_141b82f10() const
{
    return &DAT_145c08bd0;
}
}   // namespace f4m_141b82f10

// @f4 0x141b82f20
namespace f4m_141b82f20 {
extern char DAT_145c07f90;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b82f20() const;
};

const void* BGSProcedureRangeExecState::FUN_141b82f20() const
{
    return &DAT_145c07f90;
}
}   // namespace f4m_141b82f20

// @f4 0x141b82f30
namespace f4m_141b82f30 {
extern char DAT_145c07ee0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b82f30() const;
};

const void* BGSProcedureRangeExecState::FUN_141b82f30() const
{
    return &DAT_145c07ee0;
}
}   // namespace f4m_141b82f30

// @f4 0x141b82f40
namespace f4m_141b82f40 {
extern char DAT_145c07f20;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b82f40() const;
};

const void* BGSProcedureRangeExecState::FUN_141b82f40() const
{
    return &DAT_145c07f20;
}
}   // namespace f4m_141b82f40

// @f4 0x141b82f50
namespace f4m_141b82f50 {
extern void* DAT_145c07ec8;

void* FUN_141b82f50()
{
    return DAT_145c07ec8;
}
}   // namespace f4m_141b82f50

// @f4 0x141b82f60
namespace f4m_141b82f60 {
extern void* DAT_145c07ed8;

void* FUN_141b82f60()
{
    return DAT_145c07ed8;
}
}   // namespace f4m_141b82f60

// @f4 0x141b82f70
namespace f4m_141b82f70 {
extern void* DAT_145c07ed0;

void* FUN_141b82f70()
{
    return DAT_145c07ed0;
}
}   // namespace f4m_141b82f70

// @f4 0x141b82f80
namespace f4m_141b82f80 {
extern void* DAT_145c07eb8;

void* FUN_141b82f80()
{
    return DAT_145c07eb8;
}
}   // namespace f4m_141b82f80

// @f4 0x141b82f90
namespace f4m_141b82f90 {
extern void* DAT_145c07ec0;

void* FUN_141b82f90()
{
    return DAT_145c07ec0;
}
}   // namespace f4m_141b82f90

// @f4 0x141b82fa0
namespace f4m_141b82fa0 {
extern void* DAT_145c07ec8;

void* FUN_141b82fa0()
{
    return DAT_145c07ec8;
}
}   // namespace f4m_141b82fa0

// @f4 0x141b82fb0
namespace f4m_141b82fb0 {
extern void* DAT_145c07ed8;

void* FUN_141b82fb0()
{
    return DAT_145c07ed8;
}
}   // namespace f4m_141b82fb0

// @f4 0x141b82fc0
namespace f4m_141b82fc0 {
extern void* DAT_145c07ed0;

void* FUN_141b82fc0()
{
    return DAT_145c07ed0;
}
}   // namespace f4m_141b82fc0

// @f4 0x141b82fd0
namespace f4m_141b82fd0 {
extern void* DAT_145c07eb8;

void* FUN_141b82fd0()
{
    return DAT_145c07eb8;
}
}   // namespace f4m_141b82fd0

// @f4 0x141b82fe0
namespace f4m_141b82fe0 {
extern void* DAT_145c07ec0;

void* FUN_141b82fe0()
{
    return DAT_145c07ec0;
}
}   // namespace f4m_141b82fe0

// @f4 0x141b82ff0
namespace f4m_141b82ff0 {
extern char DAT_145c07ec8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b82ff0() const;
};

const void* BGSProcedureRangeExecState::FUN_141b82ff0() const
{
    return &DAT_145c07ec8;
}
}   // namespace f4m_141b82ff0
