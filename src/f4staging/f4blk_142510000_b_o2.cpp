// src/f4staging/f4blk_142510000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14251b010
namespace f4m_14251b010 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class BSNavmesh;
class ScrapHeap;

// A triangle of a navmesh.  src: PC_PDB_2019 (BSFastNavmeshTriHandle layout)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a navmesh triangle.  src: PC_PDB_2019 (BSFastNavmeshTriLocation layout)
struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle TriHandle;
    NiPoint3 Location;
};

// A node of an A* search; only the fields used here.  src: PC_PDB_2019 (AStarNode layout)
struct Unknown14251b010SearchNode {
    float fCost;
    float fHeuristic;
    BSFastNavmeshTriLocation NodeData;
};

// A key and its search node.  src: PC_PDB_2019 (AStarSearch<...>::MapEntry, a BSTTuple)
struct Unknown14251b010MapEntry {
    uint64_t first;
    Unknown14251b010SearchNode* second;
};

// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (BSScrapArrayAllocator layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

class Unknown14251b010Array;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14251b010Functor {
    const void* const* vtable;
    Unknown14251b010Array* allocator;
};

// A BSTArray<BSFastNavmeshTriHandle, BSScrapArrayAllocator>.
class Unknown14251b010Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const BSFastNavmeshTriHandle& item)
    {
        Unknown14251b010Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(BSFastNavmeshTriHandle));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSFastNavmeshTriHandle*>(pBuffer) + index) BSFastNavmeshTriHandle(item);
        }
    }
};

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
enum Unknown14251b010Result {
    kUnknown14251b010Stop = 0,
    kUnknown14251b010Continue = 1
};

// The lambda visited on every entry: collects the triangle of each search node.
struct Unknown14251b010Lambda {
    Unknown14251b010Result operator()(const Unknown14251b010MapEntry& entry) const
    {
        BSFastNavmeshTriHandle handle = entry.second->NodeData.TriHandle;
        triangles->Add(handle);
        return kUnknown14251b010Continue;
    }

    Unknown14251b010Array* triangles;
};

// A B-tree node of order 2048 bytes: 84 entries, 85 children and the entry count.
// src: PC_PDB_2019 (BSTBTreePolicy<...>::Node)
struct Unknown14251b010Node {
    Unknown14251b010MapEntry entries[84];
    Unknown14251b010Node* children[85];
    uint32_t count;
};

// BSTBTreePolicy<unsigned __int64, AStarNode<...>*, AStarSearch<...>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>.
// src: PC_PDB_2019 0x14251b010
struct Unknown14251b010Policy {
    // Visits the entries of apNode and its children in order; stops when the functor does not continue.
    static Unknown14251b010Result FUN_14251b010(const Unknown14251b010Node* apNode, const Unknown14251b010Lambda& arFunctor);
};

Unknown14251b010Result Unknown14251b010Policy::FUN_14251b010(const Unknown14251b010Node* apNode, const Unknown14251b010Lambda& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0) {
        const Unknown14251b010MapEntry* pEntry = apNode->entries;
        Unknown14251b010Node* const* ppChild = apNode->children;
        do {
            if (*ppChild) {
                Unknown14251b010Result result = FUN_14251b010(*ppChild, arFunctor);
                if (result != kUnknown14251b010Continue) {
                    return result;
                }
            }
            Unknown14251b010Result result = arFunctor(*pEntry);
            if (result != kUnknown14251b010Continue) {
                return result;
            }
            ++pEntry;
            ++ppChild;
        } while (--count);
        Unknown14251b010Result result;
        if (*ppChild) {
            result = FUN_14251b010(*ppChild, arFunctor);
        } else {
            result = kUnknown14251b010Continue;
        }
        return result;
    }
    return kUnknown14251b010Continue;
}
}   // namespace f4m_14251b010

// @f4 0x14251b130
namespace f4m_14251b130 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140783260(void* object);

// src: RTTI (BSNavmeshSearch, vtable slot 0 is its scalar deleting destructor)
class BSNavmeshSearch
{
public:
	virtual ~BSNavmeshSearch() { FUN_140783260(this); }

	void* FUN_14251b130(unsigned int flags);
};

void* BSNavmeshSearch::FUN_14251b130(unsigned int flags)
{
	this->BSNavmeshSearch::~BSNavmeshSearch();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14251b130

// @f4 0x14251b190
namespace f4m_14251b190 {
class ScrapArray_14251b190 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;
};

uint32_t FUN_14251b190(ScrapArray_14251b190* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, 16);
}
}   // namespace f4m_14251b190

// @f4 0x14251b210
namespace f4m_14251b210 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_14251b210(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14251b210(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_14251b210

// @f4 0x14251b2f0
namespace f4m_14251b2f0 {
extern const unsigned int DAT_1438a6b44;

class BSPathingLocation {
public:
    void* pad[6];
    BSPathingLocation();
};

class BSReadWriteLock {
public:
    unsigned int uiThreadID;
    volatile unsigned int uiLock;
    BSReadWriteLock();
};

struct BSTHashMapStub {
    char pad0[0x0c];
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiFreeOffset;
    const void* pSentinel;
    void* pad1;
    void* pEntries;

    BSTHashMapStub()
        : uiSize(0)
        , uiFreeCount(0)
        , uiFreeOffset(0)
        , pSentinel(&DAT_1438a6b44)
        , pEntries(0)
    {
    }
};

class BSPathingLOSGridMap {
public:
    virtual ~BSPathingLOSGridMap();
    BSTHashMapStub NavMeshToLOSGridMap;
    float fPercentSeen;
    BSPathingLocation Center;
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    unsigned int iRefCount;

    BSPathingLOSGridMap();
};

// src: PC_PDB_2019 0x14251b2f0
BSPathingLOSGridMap::BSPathingLOSGridMap()
    : fPercentSeen(0.0f)
    , fRadius(0.0f)
    , fSightRadius(0.0f)
    , iRefCount(0)
{
}
}   // namespace f4m_14251b2f0

// @f4 0x14251b360
namespace f4m_14251b360 {
struct Object;

struct Member10_Object
{
	char data[0x30];
};

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
	Member40_Object k40;
};

extern void* DAT_1430311c0[];
void FUN_14251b480();
void FUN_1424891c0(void*);
void FUN_14251df10(void*);

void FUN_14251b360(Object* apThis)
{
	apThis->pVtable = DAT_1430311c0;
	FUN_14251b480();
	FUN_1424891c0(&apThis->k40);
	FUN_14251df10(&apThis->k10);
}
}   // namespace f4m_14251b360

// @f4 0x14251b3a0
namespace f4m_14251b3a0 {
extern "C" void FUN_141b109b0(void* self);
extern "C" void FUN_1424891f0(void* self, void* arg);
extern "C" void FUN_141b13830(void* self);
extern "C" void FUN_14251bea0(void* self, void* arg);
extern "C" void FUN_141b10c00(void* self);
extern "C" void FUN_14001fe60(void* self);
extern "C" void* DAT_145a060e0;

struct Cls_14251b3a0 {
    uint8_t unk00[0x40];
    uint8_t unk40[0x30];
    float unk70;
    uint8_t unk74[4];
    uint8_t unk78[8];
};

struct Stack_14251b3a0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
    uint8_t unk20[0x18];
    uint32_t unk38;
};

extern "C" void FUN_14251b3a0(Cls_14251b3a0* self, void* arg, float f)
{
    FUN_141b109b0(&self->unk78);
    FUN_1424891f0(&self->unk40, arg);
    self->unk70 = f;

    Stack_14251b3a0 stk;
    FUN_141b13830(&stk);

    void* table = DAT_145a060e0;
    __m128 zero = _mm_setzero_ps();
    stk.unk08 = nullptr;
    stk.unk10 = &stk.unk08;
    stk.unk18 = nullptr;
    *reinterpret_cast<__m128i*>(reinterpret_cast<uint8_t*>(&stk) + 0x20) = _mm_castps_si128(zero);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(&stk) + 0x30) = nullptr;
    stk.unk38 = 0;

    void** vtbl = *reinterpret_cast<void***>(table);
    reinterpret_cast<void(*)(void*, void*, float, void*)>(vtbl[7])(table, &self->unk40, f, &stk);

    if (stk.unk38 != 0) {
        FUN_14251bea0(self, &stk);
    } else {
        self->unk70 = 0.0f;
    }

    FUN_141b10c00(&self->unk78);
    FUN_14001fe60(&stk);
}
}   // namespace f4m_14251b3a0

// @f4 0x14251b480
namespace f4m_14251b480 {
class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    unsigned int lockState[2];
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    struct iterator {
        Entry* current;
        Entry* limit;

        iterator(Entry* entries, unsigned int capacity)
            : current(0), limit(0) {
            if (entries) {
                limit = entries + capacity;
                current = entries;
                bool done;
                do {
                    done = current >= limit || current->next;
                    if (!done)
                        ++current;
                } while (!done);
            }
        }

        explicit iterator(Entry* last) : current(last), limit(last) {}

        Value operator*() const { return current ? current->value : 0; }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }

        iterator& operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
    };

    iterator begin() {
        return iterator(entries, capacity);
    }

    iterator end() {
        Entry* last = entries ? entries + capacity : 0;
        return iterator(last);
    }

    static void NoOpFunctor(const Key&, const Value&);

    void clear() {
        Entry* entry = entries;
        if (entry) {
            unsigned int remaining = capacity;
            while (remaining) {
                --remaining;
                if (entry->next) {
                    NoOpFunctor(entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeIndex = capacity;
    }

private:
    unsigned char tableState[0xC];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned char allocatorState[0x10];
    Entry* entries;
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableKernel<BSTScatterTableTraits<
    Key, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<
        Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

class BSPathingLOSGridMap {
public:
    virtual ~BSPathingLOSGridMap();
    void Clear();

private:
    BSTHashMap<unsigned int, BSPathingLOSGrid*> NavMeshToLOSGridMap;
    float fPercentSeen;
    uint64_t Center[6];
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    unsigned int iRefCount;
};

// src: PC_PDB_2019 0x14251b480
void BSPathingLOSGridMap::Clear() {
    Lock.LockForWrite();
    for (auto it = NavMeshToLOSGridMap.begin(); it != NavMeshToLOSGridMap.end(); ++it)
        delete *it;
    NavMeshToLOSGridMap.clear();
    Lock.UnlockWrite();
}
}   // namespace f4m_14251b480

// @f4 0x14251b590
namespace f4m_14251b590 {
void FUN_14251b480(void* object);
void FUN_14251b3a0(void* object, void* member, float value);

// Resets the 32-bit value at +0x38, runs FUN_14251b480, then FUN_14251b3a0 with the member at +0x40 and the float at +0x70.
void FUN_14251b590(char* object)
{
    *reinterpret_cast<uint32_t*>(object + 0x38) = 0;
    FUN_14251b480(object);
    FUN_14251b3a0(object, object + 0x40, *reinterpret_cast<float*>(object + 0x70));
}
}   // namespace f4m_14251b590

// @f4 0x14251b5d0
namespace f4m_14251b5d0 {
struct Entry
{
	uint32_t key;
	uint32_t unk04;
	void* value;
	void* next;
};

struct Block40
{
	uint32_t unk00;
	uint32_t unk04;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
};

struct Source;

struct SourceRef
{
	Source* target;
};

struct Source
{
	void* unk00;
	void* unk08;
	uint32_t unk10;
	uint32_t count;
	void* unk18;
	void* unk20;
	void* unk28;
	Entry* entries;
	uint32_t unk38;
	uint32_t unk3C;
	Block40 block;
	uint32_t unk70;
	uint32_t unk74;
	BSSpinLock lock;

	void FUN_14251b5d0(Source* dst);
};

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
int FUN_14251d1a0(SourceRef* ref, uint32_t key, void* value);
void FUN_1424891f0(Block40* dst, Block40* src);

struct LockGuard_FUN_14251b5d0
{
	explicit LockGuard_FUN_14251b5d0(BSSpinLock* l) : lock(l) { FUN_141b10930(lock); }
	void Release() { if (lock) FUN_141b10bf0(lock); }
	BSSpinLock* lock;
};

struct EntryRange
{
	EntryRange(Entry* data, uint32_t count) : cur(0), end(0)
	{
		if (data) {
			cur = data;
			end = data + count;
		}
	}
	Entry* cur;
	Entry* end;
};

static bool IsEmpty(const Entry* cur, const Entry* end)
{
	return cur < end && cur->next == 0;
}

void Source::FUN_14251b5d0(Source* dst)
{
	LockGuard_FUN_14251b5d0 guard(&lock);
	Entry* data = entries;
	SourceRef ref;
	ref.target = dst;
	Entry* last = 0;
	EntryRange range(data, count);
	if (data) {
		while (IsEmpty(range.cur, range.end))
			++range.cur;
	}
	if (entries)
		last = entries + count;
	int result = 1;
	while (range.cur != last && result == 1) {
		result = FUN_14251d1a0(&ref, range.cur->key, range.cur->value);
		++range.cur;
		while (IsEmpty(range.cur, range.end))
			++range.cur;
	}
	dst->unk38 = unk38;
	FUN_1424891f0(&dst->block, &block);
	dst->unk70 = unk70;
	dst->unk74 = unk74;
	guard.Release();
}
}   // namespace f4m_14251b5d0

// @f4 0x14251bc20
namespace f4m_14251bc20 {
struct Request_14251bc20
{
    char pad00[0x10];
    uint32_t* key;                      // 0x10
    char pad18[0x10];
    uint16_t slot;                      // 0x28: 0xffff when unassigned
};

struct Handler_14251bc20;

struct HashEntry_14251bc20
{
    uint32_t key;                       // 0x00
    Handler_14251bc20* value;           // 0x08
    HashEntry_14251bc20* next;          // 0x10: null when the slot is empty
};

struct HashTable_14251bc20
{
    uint32_t pad00;
    uint32_t capacity;                  // 0x04: power of two
    uint32_t free;                      // 0x08
    uint32_t pad0c;
    HashEntry_14251bc20* sentinel;      // 0x10: end of a chain
    uint64_t pad18;
    HashEntry_14251bc20* entries;       // 0x20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14251c6e0(Handler_14251bc20* handler, Request_14251bc20* request);

inline HashEntry_14251bc20* Find_14251bc20(HashTable_14251bc20* table, HashEntry_14251bc20* entries, uint32_t hash, uint32_t key)
{
    HashEntry_14251bc20* result = 0;
    if (entries)
    {
        HashEntry_14251bc20* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct Owner_14251bc20
{
    char pad00[0x10];
    HashTable_14251bc20 table;          // 0x10

    bool FUN_14251bc20(Request_14251bc20* request);
};

bool Owner_14251bc20::FUN_14251bc20(Request_14251bc20* request)
{
    if (!request->key || request->slot == 0xffff)
        return false;
    uint32_t key = *request->key;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    HashEntry_14251bc20* found = Find_14251bc20(&table, table.entries, hash, key);
    bool ok = found != 0;
    Handler_14251bc20* handler = 0;
    if (ok)
        handler = found->value;
    if (!ok)
        return false;
    return FUN_14251c6e0(handler, request);
}
}   // namespace f4m_14251bc20

// @f4 0x14251bcf0
namespace f4m_14251bcf0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

class BSPathingLocation;

class BSPathingLOSGrid
{
public:
    bool SetLocationSeen(const BSPathingLocation& arLocation, bool abSeen);
};

struct BSPathingCellKey
{
    unsigned int uiCellID;
};

class BSPathingLocation
{
public:
    unsigned char pad00[0x10];
    BSPathingCellKey* pCell;
    unsigned char pad18[0x10];
    unsigned short usTriangle;
};

struct GridMapEntry
{
    unsigned int uiKey;
    BSPathingLOSGrid* pValue;
    GridMapEntry* pNext;
};

struct GridMap
{
    bool GetAt(unsigned int auiKey, BSPathingLOSGrid*& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        GridMapEntry* pFound = 0;
        if (pEntries) {
            GridMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->uiKey == auiKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->pValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    GridMapEntry* pSentinel;
    void* pAllocatorPad;
    GridMapEntry* pEntries;
};

class BSPathingLOSGridMap
{
public:
    bool SetLocationSeen(const BSPathingLocation& arLocation, bool abSeen);

    unsigned char pad00[0x10];
    GridMap kGrids;
};

// src: PC_PDB_2019 0x14251bcf0
bool BSPathingLOSGridMap::SetLocationSeen(const BSPathingLocation& arLocation, bool abSeen)
{
    if (arLocation.pCell && arLocation.usTriangle != 0xffff) {
        BSPathingLOSGrid* pGrid;
        if (kGrids.GetAt(arLocation.pCell->uiCellID, pGrid))
            return pGrid->SetLocationSeen(arLocation, abSeen);
    }
    return false;
}
}   // namespace f4m_14251bcf0

// @f4 0x14251bdd0
namespace f4m_14251bdd0 {
extern "C" void FUN_14251ee20(void* self, void* ptr);
extern "C" void FUN_14248b130(void* self, void* ptr);

struct Cls_14251bdd0 {
    uint8_t unk00[0x38];
    uint8_t unk38[0x38];
    uint8_t unk70[4];
    uint8_t unk74[4];
};

extern "C" void FUN_14251bdd0(Cls_14251bdd0* self, void* obj)
{
    FUN_14251ee20(obj, self->unk00 + 8);
    void** vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vt[1])(obj, self->unk38);
    FUN_14248b130(self->unk70 - 0x30, obj);
    vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vt[1])(obj, self->unk70);
    vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vt[1])(obj, self->unk74);
}
}   // namespace f4m_14251bdd0

// @f4 0x14251be30
namespace f4m_14251be30 {
extern "C" void FUN_14251f5e0(void* self, void* ptr);
extern "C" void FUN_14248b260(void* self, void* ptr);

struct Cls_14251be30 {
    uint8_t unk00[0x38];
    float f38;
    uint8_t unk3c[0x4];
    uint8_t unk40[0x30];
    float f70;
    float f74;
};

struct Vtbl_14251be30 {
    uint8_t unk00[0x8];
    void (*fn08)(void* self, float value);
};

extern "C" void FUN_14251be30(Cls_14251be30* self, void* obj)
{
    FUN_14251f5e0(obj, reinterpret_cast<uint8_t*>(self) + 8);
    Vtbl_14251be30* vtbl = *reinterpret_cast<Vtbl_14251be30**>(obj);
    vtbl->fn08(obj, self->f38);
    FUN_14248b260(reinterpret_cast<uint8_t*>(self) + 0x40, obj);
    vtbl = *reinterpret_cast<Vtbl_14251be30**>(obj);
    vtbl->fn08(obj, self->f70);
    vtbl = *reinterpret_cast<Vtbl_14251be30**>(obj);
    vtbl->fn08(obj, self->f74);
}
}   // namespace f4m_14251be30
