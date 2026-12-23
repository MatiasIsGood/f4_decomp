// src/f4staging/f4blk_140250000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14025c0d0
namespace f4m_14025c0d0 {
struct UnkTable_14025c0d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14025c0d0
{
    uint64_t unk00;
    UnkTable_14025c0d0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1402577d0(UnkTable_14025c0d0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14025c0d0(UnkOwner_14025c0d0* owner, uint64_t* key)
{
    UnkTable_14025c0d0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1402577d0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14025c0d0

// @f4 0x14025c120
namespace f4m_14025c120 {
// Scatter-table header the kernel statics operate on (uiCapacity at +4). This is the
// BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh*,
// BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::ShapeRef>,
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh*,
// BSTScatterTableDefaultKVStorage> >, 8> instantiation. // src: PDB 1.10.155
struct ShapeRefTableKernel;

// Entry of the same table: key (ShapeRef), value (FlexTriangleMesh*), pNext chain link. // src: PDB 1.10.155
struct ShapeRefTableEntry;

namespace NVFlex
{
	namespace CollisionGeometryCache
	{
		// Hash-map key, compared as one qword by the kernel. // src: PDB 1.10.155
		struct ShapeRef;
	}
}

// Match functor of the kernel that accepts every entry; the key comparison in
// ConditionalRemoveAt decides the match on its own. // src: PDB 1.10.155
struct AlwaysMatchFunctor
{
};

// ConditionalRemoveAt<AlwaysMatchFunctor> of the same kernel. // src: PDB 1.10.155
bool FUN_1402577d0(ShapeRefTableKernel* aThis, ShapeRefTableEntry* apTable, unsigned int auiHashValue,
                   const NVFlex::CollisionGeometryCache::ShapeRef& aKey, const AlwaysMatchFunctor& aMatchFunctor);

// Removes the entry matching aKey from the table's bucket chain found with auiHashValue.
// Forwards to ConditionalRemoveAt with the always-match functor. // src: PDB 1.10.155
bool FUN_14025c120(ShapeRefTableKernel* aThis, ShapeRefTableEntry* apTable, unsigned int auiHashValue,
                   const NVFlex::CollisionGeometryCache::ShapeRef& aKey)
{
	AlwaysMatchFunctor matchFunctor;
	return FUN_1402577d0(aThis, apTable, auiHashValue, aKey, matchFunctor);
}
}   // namespace f4m_14025c120

// @f4 0x14025c140
namespace f4m_14025c140 {
extern "C" {
    void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct Entry_14025c140 {
    uint64_t key;
    uint64_t v0;
    uint64_t v1;
    Entry_14025c140* next;
};

struct Iter_14025c140 {
    Entry_14025c140* cur;
    Entry_14025c140* end;
    __forceinline Iter_14025c140(Entry_14025c140* c, Entry_14025c140* e) : cur(c), end(e) {}
};

struct Table_14025c140 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_14025c140* sentinel;
    uint64_t pad18;
    Entry_14025c140* entries;

    // Removes the scatter-table entry at the given iterator and returns the next valid iterator.
    // src: PC_PDB_2019 0x14025c140
    Iter_14025c140 RemoveAtImpl(const Iter_14025c140& it);
};

Iter_14025c140 Table_14025c140::RemoveAtImpl(const Iter_14025c140& it) {
    Entry_14025c140* cur = it.cur;
    if (cur) {
        Entry_14025c140* next = cur->next;
        if (next) {
            Entry_14025c140* toFree;
            if (next == sentinel) {
                uint32_t h;
                FUN_141b10830(&h, cur->key, 0);
                Entry_14025c140* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    while (bucket->next != cur) {
                        bucket = bucket->next;
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->key = next->key;
                cur->v0 = next->v0;
                cur->v1 = next->v1;
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            ++freeCount;
        }
        Entry_14025c140* end = it.end;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    return Iter_14025c140(cur, it.end);
}
}   // namespace f4m_14025c140

// @f4 0x14025c240
namespace f4m_14025c240 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_1402577d0(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_14025c240(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_1402577d0(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_14025c240

// @f4 0x14025c300
namespace f4m_14025c300 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_14025c300(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14025c300

// @f4 0x14025c4a0
namespace f4m_14025c4a0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_14025ba00(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14025c4a0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14025ba00(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14025c4a0

// @f4 0x14025c5f0
namespace f4m_14025c5f0 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_14025c5f0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b107a0(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14025c5f0

// @f4 0x14025c780
namespace f4m_14025c780 {
struct HashMap_14025c780
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140257fb0(HashMap_14025c780* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14025bda0(HashMap_14025c780* map);

void FUN_14025c780(HashMap_14025c780* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140257fb0(map, map->entries, keyHash, key, value, &result))
        FUN_14025bda0(map);
}
}   // namespace f4m_14025c780

// @f4 0x14025c810
namespace f4m_14025c810 {
// The key and value object types are opaque here: only their addresses are used.
struct hknpShape;                            // src: PDB 1.10.155
struct FlexTriangleMesh;                     // src: PDB 1.10.155

// src: PDB 1.10.155 (NVFlex::CollisionGeometryCache::ShapeRef)
struct ShapeRef
{
    const hknpShape* shape;
};

// src: PDB 1.10.155 (BSTScatterTableBase for ShapeRef keys)
struct CollisionShapeScatterTable
{
    char reserved[0x20];
    void* pTable;                            // +0x20
};

struct NoOpPreviousValueFunctor {};          // src: PDB 1.10.155

unsigned int* FUN_141b10830(unsigned int* out, unsigned __int64 data, unsigned int seed);  // src: PDB 1.10.155 (BSCRC32::GenerateCRC)
bool FUN_140258150(CollisionShapeScatterTable* self, void* table, unsigned int crc,
                   const hknpShape** key, FlexTriangleMesh** value,
                   NoOpPreviousValueFunctor* functor);  // src: PDB 1.10.155 (SetAt)
void FUN_14025beb0(CollisionShapeScatterTable* self);   // src: PDB 1.10.155 (Rehash)

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
bool FUN_14025c810(CollisionShapeScatterTable* self, const hknpShape** aKey,
                   FlexTriangleMesh** aValue)
{
    unsigned int aiCRC;
    FUN_141b10830(&aiCRC, (unsigned __int64)*aKey, 0);
    unsigned int v6 = aiCRC;
    NoOpPreviousValueFunctor functor;
    bool result = FUN_140258150(self, self->pTable, v6, aKey, aValue, &functor);
    while ( !result )
    {
        FUN_14025beb0(self);
        result = FUN_140258150(self, self->pTable, v6, aKey, aValue, &functor);
    }
    return result;
}
}   // namespace f4m_14025c810

// @f4 0x14025c8a0
namespace f4m_14025c8a0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14025c8a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1402582c0(HashMap_14025c8a0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14025bfc0(HashMap_14025c8a0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14025c8a0(HashMap_14025c8a0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1402582c0(map, map->entries, hash, key, value, &existed))
    {
        FUN_14025bfc0(map);
    }
}
}   // namespace f4m_14025c8a0

// @f4 0x14025c930
namespace f4m_14025c930 {
struct EntryArray
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;
};

bool FUN_14026ad40(EntryArray* array, uint32_t capacity, uint32_t entrySize);
bool FUN_14026ad90(EntryArray* array, uint32_t capacity, uint32_t oldSize,
                    uint32_t firstEntry, uint32_t flags, uint32_t entrySize);

bool FUN_14025c930(EntryArray* array, uint32_t size)
{
    bool resized = true;
    if (size == 0)
    {
        if (array->entries)
            array->size = 0;
    }
    else if (size == array->size)
    {
        resized = true;
        goto commit;
    }
    else if (size > array->capacity)
    {
        if (array->capacity == 0)
            resized = FUN_14026ad40(array, size, sizeof(*array->entries));
        else
            resized = FUN_14026ad90(array, size, array->size, 0, 0, sizeof(*array->entries));
    }

    if (resized)
    {
    commit:
        array->size = size;
    }

    return resized;
}
}   // namespace f4m_14025c930

// @f4 0x14025c9c0
namespace f4m_14025c9c0 {
struct RecordArrayStorage { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern bool FUN_14026ad40(RecordArrayStorage* array, unsigned int count, unsigned int itemSize);
extern bool FUN_14026ad90(RecordArrayStorage* array, unsigned int count, unsigned int oldCount,
    unsigned int frontCount, unsigned int backCount, unsigned int itemSize);
// src: reasoned name; resizes storage for sixteen-byte records while retaining its allocation.
bool ResizeSixteenByteRecordArray(RecordArrayStorage* array, unsigned int count)
{
    bool success = true;
    if (!count) {
        if (array->allocator.data)
            array->base.size = 0;
    } else {
        if (count == array->base.size) {
            success = true;
        }
        else if (count > array->allocator.capacity) {
        if (!array->allocator.capacity)
            success = FUN_14026ad40(array, count, 16);
        else
            success = FUN_14026ad90(array, count, array->base.size, 0, 0, 16);
    }
    }
    if (success)
        array->base.size = count;
    return success;
}
}   // namespace f4m_14025c9c0

// @f4 0x14025ca50
namespace f4m_14025ca50 {
struct NVFlex_CollisionObjectInfo;  // NVFlex::CollisionObjectInfo
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>
struct NVFlex_CollisionObjectInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NVFlex_CollisionObjectInfoArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 28  /* sizeof(NVFlex::CollisionObjectInfo) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 28  /* sizeof(NVFlex::CollisionObjectInfo) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14025ca50

// @f4 0x14025cae0
namespace f4m_14025cae0 {
// addr: 0x14025cae0
// src: public symbol name, PC_PDB_2019 0x14025cae0

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}

// NVFlex::Quaternion
struct Quaternion_14025cae0
{
    Quaternion_14025cae0() : q0(0), q1(0) {}
    uint64_t q0;
    uint64_t q1;
};

// NVFlex::PinnedArrayAllocator
struct PinnedArrayAllocator_14025cae0
{
    // Allocate
    bool FUN_14026ad40(unsigned int auiCount, unsigned int auiElemSize);
    // Reallocate
    bool FUN_14026ad90(unsigned int auiCount, unsigned int auiOldSize, unsigned int auiStart, unsigned int auiShift, unsigned int auiElemSize);
    void* pData;
    unsigned int uiCapacity;
};

// BSTArray of NVFlex::Quaternion with NVFlex::PinnedArrayAllocator
struct QuatArray_14025cae0 : public PinnedArrayAllocator_14025cae0
{
    unsigned int uiSize;

    // SetSize
    bool FUN_14025cae0(unsigned int aiNewSize);
};

static inline void ConstructItems(Quaternion_14025cae0* apItems, unsigned int auiCount)
{
    if (auiCount)
    {
        size_t uiLeft = auiCount;
        do
        {
            new (apItems) Quaternion_14025cae0;
            ++apItems;
        } while (--uiLeft);
    }
}

bool QuatArray_14025cae0::FUN_14025cae0(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        if (pData)
        {
            uiSize = 0;
        }
    }
    else
    {
        unsigned int uiOldSize = uiSize;
        if (aiNewSize == uiOldSize)
        {
            bResult = true;
        }
        else
        {
            unsigned int uiOldCapacity = uiCapacity;
            if (aiNewSize > uiOldCapacity)
            {
                if (uiOldCapacity == 0)
                {
                    bResult = FUN_14026ad40(aiNewSize, sizeof(Quaternion_14025cae0));
                }
                else
                {
                    bResult = FUN_14026ad90(aiNewSize, uiOldSize, 0, 0, sizeof(Quaternion_14025cae0));
                }
                if (bResult)
                {
                    ConstructItems((Quaternion_14025cae0*)pData + uiSize, aiNewSize - uiSize);
                }
            }
            else if (aiNewSize >= uiOldSize)
            {
                ConstructItems((Quaternion_14025cae0*)pData + uiOldSize, aiNewSize - uiOldSize);
            }
        }
    }
    if (bResult)
    {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace f4m_14025cae0

// @f4 0x14025cbd0
namespace f4m_14025cbd0 {
struct Array_14025cbd0
{
	void* data;			// 0x00
	uint32_t capacity;	// 0x08
	char pad0c[4];
	uint32_t size;		// 0x10
};

bool FUN_14026ad40(Array_14025cbd0* a, uint32_t count, uint32_t itemSize);
bool FUN_14026ad90(Array_14025cbd0* a, uint32_t count, uint32_t oldSize, uint32_t front, uint32_t back, uint32_t itemSize);

bool FUN_14025cbd0(Array_14025cbd0* a, uint32_t n)
{
	bool ok = true;
	if (n == 0) {
		if (a->data)
			a->size = 0;
	}
	else {
		uint32_t size = a->size;
		if (n == size) {
			ok = true;
		}
		else {
			uint32_t capacity = a->capacity;
			if (n > capacity) {
				if (capacity == 0)
					ok = FUN_14026ad40(a, n, 0x10);
				else
					ok = FUN_14026ad90(a, n, size, 0, 0, 0x10);
			}
		}
	}
	if (ok)
		a->size = n;
	return ok;
}
}   // namespace f4m_14025cbd0

// @f4 0x14025cd80
namespace f4m_14025cd80 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(void* cbuffer, unsigned* initFence);                           // src: PDB 1.10.155
void* FUN_141b0efd0(void* cbuffer, size_t size, unsigned int align, bool zeroed);  // src: PDB 1.10.155

// Tree node links: the head sentinel is stored in each of the three link slots.
struct LinkNode
{
    LinkNode* left;   // 0x00
    LinkNode* right;  // 0x08
    LinkNode* parent; // 0x10
};

struct TreeBuy
{
    LinkNode* head; // 0x00 (_Myhead)  // src: PDB 1.10.155
};

// Allocate a node for a std::map<char const*, double> tree and link it to the head.  // src: PDB 1.10.155
LinkNode* FUN_14025cd80(TreeBuy* self)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    LinkNode** node = (LinkNode**)FUN_141b0efd0(DAT_1438cc980, 0x30, 0, false);
    if (node == nullptr)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    *node = self->head;
    LinkNode** right = node + 1;
    if (right != nullptr)
        *right = self->head;
    LinkNode** parent = node + 2;
    if (parent != nullptr)
        *parent = self->head;
    return (LinkNode*)node;
}
}   // namespace f4m_14025cd80

// @f4 0x14025ce00
namespace f4m_14025ce00 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct Entry
{
    void* value;
};

Entry* FUN_14025ce00(const Entry& initialValue)
{
    const size_t capacity = 7;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry* entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    if (!entries)
        std::_Xbad_alloc();

    new (entries) Entry(initialValue);
    new (entries + 1) Entry(initialValue);
    new (entries + 2) Entry(initialValue);
    return entries;
}
}   // namespace f4m_14025ce00

// @f4 0x14025cea0
namespace f4m_14025cea0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025cea0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025cea0

// @f4 0x14025cee0
namespace f4m_14025cee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025cee0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025cee0

// @f4 0x14025cf20
namespace f4m_14025cf20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025cf20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025cf20

// @f4 0x14025cf60
namespace f4m_14025cf60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025cf60(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025cf60

// @f4 0x14025cfa0
namespace f4m_14025cfa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025cfa0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025cfa0
