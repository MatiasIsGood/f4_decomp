// src/f4staging/f4blk_142560000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>
#include <intrin.h>
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x1425610b0
namespace f4m_1425610b0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1425610b0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1425610b0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1425610b0

// @f4 0x1425610e0
namespace f4m_1425610e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1425610e0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1425610e0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1425610e0

// @f4 0x142561110
namespace f4m_142561110 {
struct PortalEdgeSwap;  // PortalEdgeSwap
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<PortalEdgeSwap, BSTArrayHeapAllocator>
struct PortalEdgeSwapArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142561110();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void PortalEdgeSwapArray::FUN_142561110()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142561110

// @f4 0x142561190
namespace f4m_142561190 {
extern "C" {
void FUN_1425619c0(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_142561190(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 32)) {
                FUN_1425619c0(entries, entries + 24);
                *reinterpret_cast<void**>(entries + 32) = nullptr;
            }
            entries += 40;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_142561190

// @f4 0x142561290
namespace f4m_142561290 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
    uint8_t pad20[0x18];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    int m48; // +0x48
    uint8_t pad4c[0x4];
    void* m50; // +0x50
    uint8_t pad58[0x8];
    int m60; // +0x60
    uint8_t pad64[0xc];
    unsigned char m70; // +0x70
    uint8_t pad71[0x2f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x2f];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x27];
    void* mf8; // +0xf8
    uint8_t pad100[0x8];
    int m108; // +0x108
    uint8_t pad10c[0x4];
    void* m110; // +0x110
    uint8_t pad118[0x8];
    int m120; // +0x120
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);
void* FUN_1424be460(void*);
void* FUN_142561190(void*);

void* FUN_142561290(Object* apArg1)
{
    if (apArg1->m110 != 0)
    {
        FUN_141b111f0(&apArg1->m110);
        apArg1->m120 = 0;
    }
    FUN_141b10fc0(&apArg1->m120);
    FUN_141b11250(&apArg1->m110);
    if (apArg1->mf8 != 0)
    {
        FUN_141b111f0(&apArg1->mf8);
        apArg1->m108 = 0;
    }
    FUN_141b10fc0(&apArg1->m108);
    FUN_141b11250(&apArg1->mf8);
    FUN_142561190(&apArg1->md0);
    FUN_142561190(&apArg1->ma0);
    FUN_1424be460(&apArg1->m70);
    if (apArg1->m50 != 0)
    {
        FUN_141b111f0(&apArg1->m50);
        apArg1->m60 = 0;
    }
    FUN_141b10fc0(&apArg1->m60);
    FUN_141b11250(&apArg1->m50);
    if (apArg1->m38 != 0)
    {
        FUN_141b111f0(&apArg1->m38);
        apArg1->m48 = 0;
    }
    FUN_141b10fc0(&apArg1->m48);
    FUN_141b11250(&apArg1->m38);
    if (apArg1->m18 != 0)
    {
        Object2* value16 = apArg1->m18;
        long count0 = _InterlockedDecrement((long*)&apArg1->m18->m8);
        if (count0 == 0)
        {
            value16->vf1();
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
    return DAT_142c4cc38;
}
}   // namespace f4m_142561290

// @f4 0x142561490
namespace f4m_142561490 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142561490(void** self, uint32_t flags) {
    self[4] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142561490

// @f4 0x1425614e0
namespace f4m_1425614e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142561290(void*, int);

void* FUN_1425614e0(void* apArg1, int apArg2)
{
    FUN_142561290(apArg1, apArg2);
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
}   // namespace f4m_1425614e0

// @f4 0x142561540
namespace f4m_142561540 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_142561540(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 40;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142561540

// @f4 0x1425615d0
namespace f4m_1425615d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1425615d0(bool enable);
};

void NiCamera::FUN_1425615d0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1425615d0

// @f4 0x142561600
namespace f4m_142561600 {
struct PortalEdgeSwap;  // PortalEdgeSwap

// BSTArray<PortalEdgeSwap, BSTArrayHeapAllocator>
struct PortalEdgeSwapArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PortalEdgeSwapArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142561600

// @f4 0x142561660
namespace f4m_142561660 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142561660(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142561660

// @f4 0x142561700
namespace f4m_142561700 {
class BSNavmeshInfo;

// src: PDB (BSNavmeshTriHandle)
struct BSNavmeshTriHandle
{
    bool operator==(const BSNavmeshTriHandle& other) const { return pNavmesh == other.pNavmesh && iTriangle == other.iTriangle; }

    BSNavmeshInfo* pNavmesh;   // 00
    uint16_t iTriangle;        // 08
};

// src: PDB (BSNavmeshEdgeHandle), 0x18 bytes
struct BSNavmeshEdgeHandle : BSNavmeshTriHandle
{
    bool operator==(const BSNavmeshEdgeHandle& other) const
    {
        return BSNavmeshTriHandle::operator==(other) && iEdgeIndex == other.iEdgeIndex;
    }

    int iEdgeIndex;   // 10
};

// src: modding community (BSTScatterTableEntry)
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;                          // 00
    Value value;                      // 18
    BSTScatterTableEntry* pNext;      // 20
};

// src: PDB (BSTScatterTableKernel)
template <class Key, class Value>
class BSTScatterTableKernel
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const;

    uint32_t unk00;        // 00
    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0C
    Entry* pTerminator;    // 10
};

// src: PC_PDB_2019 0x142561700
template <class Key, class Value>
const BSTScatterTableEntry<Key, Value>* BSTScatterTableKernel<Key, Value>::GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const
{
    const Entry* result = 0;
    if (apTable) {
        const Entry* entry = &apTable[aHashValue & (uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    return result;
}

template class BSTScatterTableKernel<BSNavmeshEdgeHandle, unsigned short>;
}   // namespace f4m_142561700

// @f4 0x142561770
namespace f4m_142561770 {
// Scatter-table free slot search: walks the free offset backwards around the power-of-two table until it finds an
// entry with no chain link, and takes it from the free count.

struct ScatterEntry142561770
{
	uint64_t key;                   // 00
	uint64_t value0;                // 08
	uint64_t value1;                // 10
	uint64_t value2;                // 18
	ScatterEntry142561770* next;    // 20
};

struct ScatterTable142561770
{
	ScatterEntry142561770* FUN_142561770(ScatterEntry142561770* a_entries);

	uint32_t unk00;       // 00
	uint32_t capacity;    // 04
	uint32_t freeCount;   // 08
	uint32_t freeOffset;  // 0C
};

ScatterEntry142561770* ScatterTable142561770::FUN_142561770(ScatterEntry142561770* a_entries)
{
	ScatterEntry142561770* entry = 0;
	if (freeCount) {
		uint32_t mask = capacity - 1;
		do {
			freeOffset = (freeOffset - 1) & mask;
			ScatterEntry142561770* candidate = a_entries + freeOffset;
			if (!candidate->next)
				entry = candidate;
		} while (!entry);
		--freeCount;
	}
	return entry;
}
}   // namespace f4m_142561770

// @f4 0x142561860
namespace f4m_142561860 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_142561860(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_142561860(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_142561860

// @f4 0x1425618c0
namespace f4m_1425618c0 {
class ScrapArray_1425618c0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct Vec3_1425618c0
{
    float x, y, z;
    Vec3_1425618c0() {}
    Vec3_1425618c0(const Vec3_1425618c0& o) : x(o.x), y(o.y), z(o.z) {}
};

struct Elem16_1425618c0
{
    uint32_t id;
    Vec3_1425618c0 pos;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Inserts a copy of the 16-byte element at the index.
bool FUN_1425618c0(ScrapArray_1425618c0* array, uint32_t index, const Elem16_1425618c0* value)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    bool ok = FUN_141b10e10(&array->base, functor, data, capacity, index, 0x10);
    if (ok) {
        Elem16_1425618c0* slot = &((Elem16_1425618c0*)array->data)[index];
        if (slot)
            new (slot) Elem16_1425618c0(*value);
    }
    return ok;
}
}   // namespace f4m_1425618c0

// @f4 0x142561950
namespace f4m_142561950 {
uint32_t FUN_141b10e10(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_142561950(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = FUN_141b10e10((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace f4m_142561950

// @f4 0x1425619c0
namespace f4m_1425619c0 {
// Does nothing (an empty override or callback).
void FUN_1425619c0()
{
}
}   // namespace f4m_1425619c0

// @f4 0x1425619d0
namespace f4m_1425619d0 {
struct BSNavmeshTriHandle {
    uint32_t* pNavmesh;
    uint16_t iTriIndex;
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdgeIndex;
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {};

template <class Traits>
struct BSTScatterTableKernel {
    typedef BSTScatterTableEntry<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage> Entry;

    bool QContainsKey(const Entry* apEntries, unsigned int auiHash, const BSNavmeshEdgeHandle& aKey) const;

    uint8_t pad[0x20];
    const Entry* pEntries;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : BSTScatterTableKernel<BSTScatterTableTraits<
          Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
          8> > {
    bool QContainsKey(const BSNavmeshEdgeHandle& aKey) const {
        unsigned int hash = aKey.pNavmesh
            ? *aKey.pNavmesh
            : static_cast<unsigned int>(aKey.iEdgeIndex + aKey.iTriIndex * 4);
        return BSTScatterTableKernel::QContainsKey(this->pEntries, hash, aKey);
    }
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits {
    uint64_t pad;
};

template <class Traits>
class BSTHashMapBase
    : public Traits,
      public BSTDefaultScatterTable<BSNavmeshEdgeHandle, unsigned short> {
public:
    bool QContainsKey(const BSNavmeshEdgeHandle& aKey) const;
};

// src: PC_PDB_2019 0x1425619d0
template <>
bool BSTHashMapBase<BSTHashMapTraits<BSNavmeshEdgeHandle, unsigned short,
                                     BSTDefaultScatterTable<BSNavmeshEdgeHandle, unsigned short> > >::
    QContainsKey(const BSNavmeshEdgeHandle& aKey) const {
    return BSTDefaultScatterTable<BSNavmeshEdgeHandle, unsigned short>::QContainsKey(aKey);
}
}   // namespace f4m_1425619d0

// @f4 0x142561a00
namespace f4m_142561a00 {
unsigned char FUN_142561a00(__int64 a0, __int64 a1, int a2, __int64 a3)
{
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1001;
    __int64 v1010;
    unsigned int v1011;
    unsigned int v1012;
    __int64 t2;
    __int64 t3;
    v1003 = (unsigned int)((unsigned int)0);
    v1004 = (__int64)((__int64)(a0));
    if ((__int64)(a1) != (__int64)0) {
        v1005 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 4));
        v1006 = (unsigned int)((unsigned int)(a2));
        v1007 = (unsigned int)(v1005 - (unsigned int)1);
        v1008 = (__int64)(v1007 & v1006);
        t2 = (__int64)(v1008 << (int)2);
        v1009 = (__int64)(v1008 + t2);
        t3 = (__int64)(v1009 << (int)3);
        v1001 = (__int64)((__int64)(a1) + t3);
        if (v1001 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1001) + 32) != v1003) {
                v1010 = (__int64)(*(__int64*)((char*)((__int64)(a3))));
                while (true) {
                    if ((__int64)*(__int64*)((char*)(v1001)) == v1010) {
                        v1011 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a3)) + 8));
                        if ((unsigned short)*(unsigned short*)((char*)(v1001) + 8) == (unsigned short)(v1011)) {
                            v1012 = (unsigned int)(*(int*)((char*)((__int64)(a3)) + 16));
                            if ((int)*(int*)((char*)(v1001) + 16) == (int)(v1012)) {
                                v1003 = v1001;
                                break;
                            }
                        }
                    }
                    v1001 = (__int64)(*(__int64*)((char*)(v1001) + 32));
                    if (v1001 == (__int64)0) break;
                    if (v1001 == (__int64)*(__int64*)((char*)(v1004) + 16)) break;
                }
            }
        }
    }
    return (unsigned char)(v1003 != (__int64)0);
}
}   // namespace f4m_142561a00

// @f4 0x142561b40
namespace f4m_142561b40 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

// Private stand-ins (Q5 debt): 40-byte scatter cells. The key lives in the
// referenced entry when there is one, inline otherwise.
struct HashedThing {
    unsigned int hash;
};

struct Cell40 {
    HashedThing* entry;        // 0x00
    unsigned short keyA;       // 0x08
    char pad000A[0x06];
    unsigned int keyB;         // 0x10
    char pad0014[0x0C];
    Cell40* next;              // 0x20
};

struct Map40 {
    char pad0000[4];
    unsigned int bucketCount;  // 0x04
    unsigned int field8;       // 0x08
    unsigned int growAt;       // 0x0C
    char pad0010[0x10];
    Cell40* buckets;           // 0x20
};

void  FUN_141b0f450(void* lock, void* state);
void* FUN_141b0efd0(void* lock, unsigned long long size, void* a3, void* a4);
void  FUN_141b0f2e0(void* lock, void* data, unsigned int flags);
void  FUN_142561d30(Map40* self, Cell40* table, unsigned int hash,
                    Cell40* cell);

// Doubles the bucket table (minimum 8 cells of 40 bytes) from the guarded
// pool, clears the chain links, re-inserts the still-linked cells of the old
// table under the entry's hash (or the inline key sum), then hands the old
// block back to the pool.
void FUN_142561b40(Map40* self)
{
    unsigned int oldCount = self->bucketCount;
    Cell40* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    Cell40* newTable = (Cell40*)FUN_141b0efd0(
        &DAT_1438cc980, static_cast<unsigned long long>(newCount) * 0x28,
        NULL, NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        Cell40* cell = newTable;
        do {
            cell->next = NULL;
            ++cell;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        Cell40* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    unsigned int hash;
                    if (s->entry != NULL) {
                        hash = s->entry->hash;
                    } else {
                        hash = s->keyB + s->keyA * 4;
                    }
                    FUN_142561d30(self, self->buckets, hash, s);
                }
                ++s;
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, oldTable, 0);
    }
}
}   // namespace f4m_142561b40

// @f4 0x142561c60
namespace f4m_142561c60 {
// BSTHashMapBase<BSTHashMapTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable<unsigned short, NiPointer<BSNavmeshObstacleData> > > >::Remove  // src: PDB 1.10.155

void FUN_141b107a0(unsigned int* outCrc, unsigned int key, unsigned int seed);  // BSCRC32::GenerateCRC
__int64 FUN_142560070(void* scatterTable, void* pTable, unsigned int crc, const unsigned short* key, void* functor);  // ConditionalRemoveAt

struct ScatterTable {
    char reserved0[0x20];
    void* pTable;
};

__int64 FUN_142561c60(char* self, const unsigned short* aKey)
{
    ScatterTable* table = (ScatterTable*)(self + 8);
    unsigned int crc;
    FUN_141b107a0(&crc, *aKey, 0);
    char functor;
    return FUN_142560070(table, table->pTable, crc, aKey, &functor);
}
}   // namespace f4m_142561c60

// @f4 0x142561cb0
namespace f4m_142561cb0 {
uintptr_t FUN_142560070(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_142561cb0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_142560070(self, a, b, c, scratch);
}
}   // namespace f4m_142561cb0

// @f4 0x142561cd0
namespace f4m_142561cd0 {
// The scatter table and its entries.  src: reasoned (the table is only used through
// these two calls here, so the shared headers do not define it yet).
struct ScatterTableEntry {
    uint16_t id;
};

struct ScatterTable {
    uint8_t unk_00[0x20];
    void* entries;
};

struct ScatterTableKey {
    unsigned int hash;
};

void FUN_141b107a0(ScatterTableKey* out, uint16_t id, unsigned int flags);
bool FUN_142560070(ScatterTable* table, void* entries, unsigned int hash, ScatterTableEntry* entry, void* removed);

// Removes one entry from a scatter table; the key is built from the entry's id.
bool FUN_142561cd0(ScatterTable* table, ScatterTableEntry* entry)
{
    ScatterTableKey key;
    uint8_t removed;

    FUN_141b107a0(&key, entry->id, 0);
    return FUN_142560070(table, table->entries, key.hash, entry, &removed);
}
}   // namespace f4m_142561cd0

// @f4 0x142561d30
namespace f4m_142561d30 {
struct Item_142561d30 {
    uint32_t* ptr;
    uint16_t w08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t f10;
    uint32_t pad14;
    uint64_t f18;
    uint64_t pad20;
};

struct Entry_142561d30 {
    uint32_t* ptr;
    uint16_t w08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t f10;
    uint32_t pad14;
    uint64_t f18;
    Entry_142561d30* next;
};

extern "C" {
    Entry_142561d30* FUN_142561770(void* table, Entry_142561d30* entries);
}

struct Table_142561d30 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_142561d30* sentinel;

    // src: PC_PDB_2019 0x142561d30
    bool Insert(Entry_142561d30* entries, uint32_t hash, const Item_142561d30& item);
};

bool Table_142561d30::Insert(Entry_142561d30* entries, uint32_t hash, const Item_142561d30& item) {
    bool inserted = false;
    if (entries) {
        Entry_142561d30* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_142561d30), &item, sizeof(Entry_142561d30));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_142561d30* spare = FUN_142561770(this, entries);
            uint32_t homeHash = slot->ptr ? *slot->ptr : (slot->f10 + ((uint32_t)slot->w08 << 2));
            Entry_142561d30* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_142561d30), &item, sizeof(Entry_142561d30));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_142561d30* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_142561d30), slot, sizeof(Entry_142561d30));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_142561d30), &item, sizeof(Entry_142561d30));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_142561d30

// @f4 0x142561ea0
namespace f4m_142561ea0 {
struct Key_142561ea0 {
    uint32_t* data;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Table_142561ea0 {
    uint8_t unk00[0x20];
    void* allocator;
};

int FUN_1425608e0(Table_142561ea0* table, void* allocator, uint32_t hash, Key_142561ea0* key, void* value, void** out);
void FUN_142561b40(Table_142561ea0* table);

bool FUN_142561ea0(Table_142561ea0* table, Key_142561ea0* key, void* value)
{
    uint32_t hash;
    if (key->data != 0)
        hash = *key->data;
    else
        hash = key->unk10 + key->unk08 * 4;

    void* out;
    int result = FUN_1425608e0(table, table->allocator, hash, key, value, &out);
    while (result == 0)
    {
        FUN_142561b40(table);
        result = FUN_1425608e0(table, table->allocator, hash, key, value, &out);
    }

    return result == 1;
}
}   // namespace f4m_142561ea0

// @f4 0x142561f50
namespace f4m_142561f50 {
// Forward declarations of types used by this function // src: PDB 1.10.155

struct BSNavmeshInfo {
    unsigned int NavMeshID;
};

struct BSNavmeshTriHandle {
    BSNavmeshInfo* pNavMeshInfo;
    unsigned short usTriangle;
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdgeIndex;
};

// The scatter table base for this specialization // src: PDB 1.10.155
struct BSTScatterTableBase_142561f50 {
    uint8_t gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    uint8_t gap18;
    void* pTable;
};

// BSTScatterTableKernel<...>::NoOpPreviousValueFunctor  // src: PDB 1.10.155
struct NoOpPreviousValueFunctor
{
};

// Callees // src: PDB 1.10.155
extern "C" {
    bool __fastcall FUN_142560720(
        BSTScatterTableBase_142561f50* thisPtr,
        void* pTable,
        int NavMeshID,
        const BSNavmeshEdgeHandle* aKey,
        unsigned short* aValue,
        NoOpPreviousValueFunctor& previousValue);

    void __fastcall FUN_142561b40(BSTScatterTableBase_142561f50* thisPtr);
}

// BSTScatterTableBase::SetAtImpl // src: PDB 1.10.155
bool __fastcall FUN_142561f50(
    BSTScatterTableBase_142561f50* thisPtr,
    const BSNavmeshEdgeHandle* aKey,
    unsigned short* aValue)
{
    int NavMeshID;
    if (aKey->pNavMeshInfo != nullptr) {
        NavMeshID = aKey->pNavMeshInfo->NavMeshID;
    } else {
        NavMeshID = aKey->iEdgeIndex + 4 * aKey->usTriangle;
    }
    NoOpPreviousValueFunctor previousValue;
    bool result = FUN_142560720(thisPtr, thisPtr->pTable, NavMeshID, aKey, aValue, previousValue);
    while (!result)
    {
        FUN_142561b40(thisPtr);
        result = FUN_142560720(thisPtr, thisPtr->pTable, NavMeshID, aKey, aValue, previousValue);
    }
    return result;
}
}   // namespace f4m_142561f50
