// src/f4staging/f4blk_141640000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x14164b080
namespace f4m_14164b080 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14164b080(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14164b080

// @f4 0x14164b0d0
namespace f4m_14164b0d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14164b0d0(ManagedObject* const& object)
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
}   // namespace f4m_14164b0d0

// @f4 0x14164b130
namespace f4m_14164b130 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_14164b130(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_14164b130

// @f4 0x14164b1a0
namespace f4m_14164b1a0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14164b1a0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_14164b1a0(HashTableHeader_14164b1a0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14164b1a0

// @f4 0x14164b210
namespace f4m_14164b210 {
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

void FUN_14164b210(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_14164b210

// @f4 0x14164b2d0
namespace f4m_14164b2d0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_14164c180(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_14164b2d0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_14164b2d0(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_14164c180(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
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
}   // namespace f4m_14164b2d0

// @f4 0x14164b440
namespace f4m_14164b440 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14164c6b0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14164b2d0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14164b440(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14164b2d0(table, table->entries, keyHash, key, value, extra)) {
        FUN_14164c6b0(table);
    }
}
}   // namespace f4m_14164b440

// @f4 0x14164b4d0
namespace f4m_14164b4d0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142dbf330[];
extern const void* const DAT_142dbf350[];

struct FixedString14164b4d0 {
    const char* data;
};

struct FactoryManager14164b4d0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager14164b4d0* FUN_1414ad010();
// Register a creator under a name.
void FUN_1414ae400(void* factories, const FixedString14164b4d0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator14164b4d0 {
    const void* const* vftable;

    AutoRegisterCreator14164b4d0* FUN_14164b4d0(const FixedString14164b4d0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator14164b4d0* AutoRegisterCreator14164b4d0::FUN_14164b4d0(const FixedString14164b4d0& name)
{
    vftable = DAT_142dbf330;
    void* self = this;
    FUN_1414ae400(FUN_1414ad010()->factories, name, self);
    vftable = DAT_142dbf350;
    return this;
}
}   // namespace f4m_14164b4d0

// @f4 0x14164b520
namespace f4m_14164b520 {
class AnimationSpeedInformationDBData;
class BSAnimationDBData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1414ae400(BSFixedString& key, IBSTCreator<BSAnimationDBData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_1414ad010();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationSpeedInformationDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BSAnimationDBData>* creator = this;
    FUN_1414ad010()->creators.FUN_1414ae400(key, creator);
}
}   // namespace f4m_14164b520

// @f4 0x14164b6c0
namespace f4m_14164b6c0 {
struct Member8
{
	char data[0x30];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
	Member38 k38;
};
void FUN_1416ebab0(void* apThis);
extern void* DAT_142dbf2f0[];
void FUN_1414a5bd0(void* apThis);

Object* FUN_14164b6c0(Object* apThis)
{
	FUN_1416ebab0(&apThis->k8);
	apThis->pVtable = DAT_142dbf2f0;
	FUN_1414a5bd0(&apThis->k38);
	return apThis;
}
}   // namespace f4m_14164b6c0

// @f4 0x14164b6f0
namespace f4m_14164b6f0 {
struct SubgraphIdentifier { uint64_t ulIdentifier; };
class AnimationSpeedInformation;

struct BSTObjectArenaHeapAlloc {};
template<class T, class A, unsigned N> class BSTObjectArena : public A {
public:
    struct Page {
        T Items[N]; // element storage for one arena page
        Page* pNext;
    };

    struct Iterator {
        Iterator(char* pos, Page* page) : pPos(pos), pPage(page) {}
        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }
        bool operator!=(const Iterator& other) const { return pPos != other.pPos; }
        Iterator& operator++()
        {
            pPos += sizeof(T);
            if (pPos >= reinterpret_cast<char*>(pPage->Items + N)) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = reinterpret_cast<char*>(pPage->Items);
            }
            return *this;
        }

        char* pPos;
        Page* pPage;
    };

    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Iterator end() const
    {
        char* pos = pCurrAddPos;
        if (pCurr && pos >= reinterpret_cast<char*>(pCurr->Items + N) && pCurr->pNext)
            pos = reinterpret_cast<char*>(pCurr->pNext->Items);
        return Iterator(pos, 0);
    }

    BSTObjectArena() throw() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0),
        pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() throw();
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32> SubgraphArena;
// AnimationSystemUtils::RetrieveSpeedInfoSubgraphsWithFiles (not bound by name in the symbol map)
void FUN_1414aeb60(SubgraphArena&) throw();
namespace BSCRC32 {
    void GenerateCRC(unsigned int&, uint64_t, unsigned int) throw();
}

extern unsigned char DAT_14382bae0;
template<class K, class V> struct BSTScatterTableDefaultKVStorage;
template<class K, class V, template<class, class> class S> struct BSTScatterTableEntry;
template<class K> struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& key) const throw() {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key.ulIdentifier, 0);
        return crc;
    }
};
template<class E> struct BSTScatterTableHeapAllocator {};
template<class K, class V, template<class, class> class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K,V,S> Entry;
    typedef A Allocator;
    typedef H Hash;
};
template<class Traits>
class BSTScatterTableKernel : public Traits, public Traits::Hash {
public:
    struct NoOpPreviousValueFunctor {};
    template<class F> bool SetAt(typename Traits::Entry*, unsigned int,
        const typename Traits::Key&, const typename Traits::Value&, F&) throw();
    BSTScatterTableKernel() throw() : uiSize(0), uiFree(0), uiLastFree(0),
        pTerminator(reinterpret_cast<typename Traits::Entry*>(&DAT_14382bae0)) {}
    unsigned int uiSize, uiFree, uiLastFree;
    typename Traits::Entry* pTerminator;
};
template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator {
public:
    BSTScatterTableBase() throw() : pTable(0) {}
    void SetAtImpl(const typename Traits::Key& key, const typename Traits::Value& value) throw() {
        NoOpPreviousValueFunctor previous;
        const unsigned int hash = this->Hash::operator()(key);
        while (!this->SetAt(pTable, hash, key, value, previous))
            Rehash();
    }
private:
    void Rehash() throw();
    typename Traits::Entry* pTable;
};
template<class K, class V> struct BSTDefaultScatterTable {
    typedef BSTScatterTableEntry<K,V,BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K,V,BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,BSTScatterTableHeapAllocator<Entry>,8> > Table;
};
template<class K,class V, template<class,class> class T> struct BSTHashMapTraits {};
template<class K,class V, template<class,class> class T> class BSTHashMap :
    public BSTHashMapTraits<K,V,T>, public T<K,V>::Table {};

class BSReadWriteLock {
public:
    BSReadWriteLock() throw();
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread; // inferred name
    volatile unsigned int uiLockCount; // inferred name
};
template<class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) throw() { lock.LockForWrite(); }
    static void Unlock(T& lock) throw() { lock.UnlockWrite(); }
};

class AnimationSpeedInformationHelperSingleton;
extern AnimationSpeedInformationHelperSingleton* DAT_145b02ec0;
template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template<class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template<class T, template<class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    BSTSingletonSDM() throw() { DAT_145b02ec0 = static_cast<T*>(this); }
};

class AnimationSpeedInformationHelperSingleton :
    public BSTSingletonSDM<AnimationSpeedInformationHelperSingleton,BSTSingletonSDMOpStaticBuffer> {
public:
    AnimationSpeedInformationHelperSingleton() throw();
private:
    typedef const AnimationSpeedInformation* SpeedInfoPtr;
    BSTHashMap<SubgraphIdentifier,SpeedInfoPtr,BSTDefaultScatterTable> SpeedInfoMap;
    BSReadWriteLock InternalsLock;
};

// src: PC_PDB_2019 0x14164b6f0
AnimationSpeedInformationHelperSingleton::AnimationSpeedInformationHelperSingleton() throw()
{
    SubgraphArena SpeedInfoSubgraphsWithFileA;
    FUN_1414aeb60(SpeedInfoSubgraphsWithFileA);
    BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy> lock(InternalsLock);
    SubgraphArena::Iterator it = SpeedInfoSubgraphsWithFileA.begin();
    SubgraphArena::Iterator end = SpeedInfoSubgraphsWithFileA.end();
    SpeedInfoPtr empty;
    if (it != end) {
        empty = 0;
        do {
            SpeedInfoMap.SetAtImpl(*it, empty);
            ++it;
        } while (it != end);
    }
}
}   // namespace f4m_14164b6f0

// @f4 0x14164b960
namespace f4m_14164b960 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

struct ScatterEntry
{
    uint32_t key;
    void* value;
    ScatterEntry* next;
};

void FUN_14164c4f0(ScatterEntry* entry, void** value);


inline void ReleaseStorage(void* storage)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, storage, false);
}

struct ScatterTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;

    void FUN_14164b960();
};

void ScatterTable::FUN_14164b960()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                FUN_14164c4f0(entry, &entry->value);
                entry->next = 0;
    }
        }
        ReleaseStorage(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeSlotHint = 0;
        return;
    }
    capacity = 0;
    freeCount = 0;
    freeSlotHint = 0;
}
}   // namespace f4m_14164b960

// @f4 0x14164ba80
namespace f4m_14164ba80 {
struct Object2_14164ba80;

extern void* DAT_145b02ec0;
extern void* DAT_142dbf2f0[];
void FUN_14164c7c0(void* registry, void* key);
void FUN_1414a5c20(Object2_14164ba80* self);
void* FUN_1416ebae0(void* member);

struct Object2_14164ba80 {
    void* vtable;
    uint8_t unk08[0x30];
    void* registryKey;
};

void* FUN_14164ba80(Object2_14164ba80* self)
{
    self->vtable = DAT_142dbf2f0;
    if (DAT_145b02ec0 != 0 && self->registryKey != 0)
        FUN_14164c7c0(DAT_145b02ec0, &self->registryKey);
    FUN_1414a5c20(self);
    return FUN_1416ebae0(&self->unk08);
}
}   // namespace f4m_14164ba80

// @f4 0x14164bad0
namespace f4m_14164bad0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned __int64 DAT_145b02ec0;
unsigned __int64 FUN_14164b960(void*);

void FUN_14164bad0(Object* apThis)
{
	unsigned __int64 r0 = FUN_14164b960(&apThis->k10);
	unsigned __int64 v0 = r0;
	DAT_145b02ec0 = 0;
}
}   // namespace f4m_14164bad0

// @f4 0x14164bb00
namespace f4m_14164bb00 {
class BSAnimationDBData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<AnimationSpeedInformationDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* AutoRegisterCreator_AnimationSpeedInformationDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14164bb00

// @f4 0x14164bb50
namespace f4m_14164bb50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class BSAnimationDBData;

// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_14164bb50(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::FUN_14164bb50(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14164bb50

// @f4 0x14164bba0
namespace f4m_14164bba0 {
class BSAnimationDBData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<AnimationSpeedInformationDBData, BSAnimationDBData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* BSTDerivedCreator_AnimationSpeedInformationDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14164bba0

// @f4 0x14164bbf0
namespace f4m_14164bbf0 {
struct MemoryManager;

struct LinkedObject
{
    void* dispatch;
    void* owner;
    void* link;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

LinkedObject* FUN_14164bbf0(LinkedObject* object, uint32_t flags)
{
    object->link = 0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14164bbf0

// @f4 0x14164bc40
namespace f4m_14164bc40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x2f];
    void* m38; // +0x38
};

extern int DAT_1438cce00;
extern unsigned char DAT_142dbf2f0[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b02ec0;
void* FUN_1414a5c20(void*);
void* FUN_14164c7c0(void*, void*);
void* FUN_1416ebae0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14164bc40(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dbf2f0;
    if (DAT_145b02ec0 != 0 && apArg1->m38 != 0)
    {
        FUN_14164c7c0(DAT_145b02ec0, &apArg1->m38);
    }
    FUN_1414a5c20(apArg1);
    FUN_1416ebae0(&apArg1->m8);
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
}   // namespace f4m_14164bc40

// @f4 0x14164bcd0
namespace f4m_14164bcd0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The singleton pointer.
extern void* DAT_145b02ec0;

struct Singleton14164bcd0 {
    void* vftable;       // 00
    char pad08[8];
    char source[0x50];   // 10

    Singleton14164bcd0* FUN_14164bcd0(uint32_t flags);
};
// Destructor of the member at +0x10.
void FUN_14164b960(void* source);

// Scalar deleting destructor of a singleton: destroy the member, clear the singleton pointer, free when asked.
Singleton14164bcd0* Singleton14164bcd0::FUN_14164bcd0(uint32_t flags)
{
    FUN_14164b960(source);
    DAT_145b02ec0 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14164bcd0

// @f4 0x14164bee0
namespace f4m_14164bee0 {
struct MemoryManager;
struct ArrayAllocator
{
    void* FUN_14164bee0(uint32_t count);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void* ArrayAllocator::FUN_14164bee0(uint32_t count)
{
    const size_t elementSize = 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, elementSize * count, 0, false);
}
}   // namespace f4m_14164bee0

// @f4 0x14164bf50
namespace f4m_14164bf50 {
struct Result1;

struct Member8_Result1
{
	char data[0x30];
};

struct Member38_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	Member8_Result1 k8;
	Member38_Result1 k38;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142dbf2f0[];
void FUN_141b0f450(void*, void*);
void FUN_1416ebab0(void*);
void FUN_1414a5bd0(void*);

Result1* FUN_14164bf50()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x40, 0, false));
	if (r1)
	{
	FUN_1416ebab0(&r1->k8);
	r1->pVtable = DAT_142dbf2f0;
	FUN_1414a5bd0(&r1->k38);
	return r1;
	}
	return r1;
}
}   // namespace f4m_14164bf50

// @f4 0x14164bfd0
namespace f4m_14164bfd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14164bfd0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14164bfd0
