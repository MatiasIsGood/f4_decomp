// src/f4staging/f4blk_141d90000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <type_traits>
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141d95010
namespace f4m_141d95010 {
struct ArrayStorage
{
    uint8_t pad0[0x8];
    void* data;
    uint32_t capacity;
    uint8_t pad14[0x4];
    uint8_t elements;
};

struct Functor
{
    void* vtable;
    void* allocator;
};

extern unsigned char DAT_142c49db8[];
bool FUN_141b10e10(void*, void*, void*, uint32_t, uint32_t, uint32_t);

bool FUN_141d95010(void* storage, uint32_t index)
{
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    Functor functor;
    uint32_t capacity = array->capacity;
    void* data = array->data;
    functor.allocator = storage;
    functor.vtable = DAT_142c49db8;
    return FUN_141b10e10(&array->elements, &functor, data, capacity, index, 0x10);
}
}   // namespace f4m_141d95010

// @f4 0x141d95050
namespace f4m_141d95050 {
// Empty stub: returns immediately without touching any state.
void FUN_141d95050() {
}
}   // namespace f4m_141d95050

// @f4 0x141d95060
namespace f4m_141d95060 {
// src: PC_PDB_2019 0x141d95060  
struct FUN_141d95060
{
    FUN_141d95060();
};

FUN_141d95060::FUN_141d95060()
{
}
}   // namespace f4m_141d95060

// @f4 0x141d95070
namespace f4m_141d95070 {
// src: PC_PDB_2019 0x141d95070  `anonymous namespace'::MaterialData const& BSTScatterTableEntry<`anonymous namespace'::MaterialData,unsigned short,BSTScatterTableDefaultKVStorage>::QKey() const
struct FUN_141d95070
{
    FUN_141d95070();
};

FUN_141d95070::FUN_141d95070()
{
}
}   // namespace f4m_141d95070

// @f4 0x141d95080
namespace f4m_141d95080 {
// src: PC_PDB_2019 0x141d95080  
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_141d95080() const;
};

int hkArrayBase::FUN_141d95080() const
{
    return size;
}
}   // namespace f4m_141d95080

// @f4 0x141d95090
namespace f4m_141d95090 {
struct Record_141d95090
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
};
unsigned int FUN_141d95090(const Record_141d95090* record)
{
    return record->unk0c - record->unk10;
}
}   // namespace f4m_141d95090

// @f4 0x141d950a0
namespace f4m_141d950a0 {
// src: PC_PDB_2019 0x141d950a0  
struct FUN_141d950a0
{
    uint8_t pad0[0x38];   // 0x00
    int value;                // 0x38
    int get() const;
};

int FUN_141d950a0::get() const
{
    return value;
}
}   // namespace f4m_141d950a0

// @f4 0x141d950b0
namespace f4m_141d950b0 {
// src: PC_PDB_2019 0x141d950b0  unsigned int BSTScrapSet<unsigned int>::QSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_141d950b0() const;
};

int hkArrayBase::FUN_141d950b0() const
{
    return size;
}
}   // namespace f4m_141d950b0

// @f4 0x141d950c0
namespace f4m_141d950c0 {
// src: PC_PDB_2019 0x141d950c0  unsigned int BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::QSizeImpl() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_141d950c0() const;
};

int hkArrayBase::FUN_141d950c0() const
{
    return size;
}
}   // namespace f4m_141d950c0

// @f4 0x141d950d0
namespace f4m_141d950d0 {
struct Unk1402da8e0 {
    int unk00;
    int unk04;
    int unk08;
};

int FUN_141d950d0(Unk1402da8e0* self) {
    return self->unk04 - self->unk08;
}
}   // namespace f4m_141d950d0

// @f4 0x141d950e0
namespace f4m_141d950e0 {
extern unsigned char DAT_14385327c[];

void* FUN_141d950e0()
{
    return DAT_14385327c;
}
}   // namespace f4m_141d950e0

// @f4 0x141d950f0
namespace f4m_141d950f0 {
namespace {
struct MaterialData {
    uint64_t uiKey;
};
}

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key key;       // 00
    Value value;   // 08
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value> {
    const Value& QValue() const;
    BSTScatterTableEntry* pNext;   // 10
};

// src: PC_PDB_2019 0x141d950f0
template <>
const uint16_t& BSTScatterTableEntry<MaterialData, uint16_t, BSTScatterTableDefaultKVStorage>::QValue() const {
    return value;
}
}   // namespace f4m_141d950f0

// @f4 0x141d95100
namespace f4m_141d95100 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* FUN_141d95100(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_141d95100

// @f4 0x141d95110
namespace f4m_141d95110 {
// Element of the hashed array (0x18 bytes).
struct Node140043dc0 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140043dc0 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node140043dc0* f20;     // +0x20 data

    void FUN_141d95110();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_141d95290(Cls140043dc0*, Node140043dc0*, int, Node140043dc0*);
extern void FUN_141b14580(void*, void*);

void Cls140043dc0::FUN_141d95110()
{
    uint32_t count = f04;
    Node140043dc0* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node140043dc0* data = (Node140043dc0*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node140043dc0), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node140043dc0* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node140043dc0* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_141d95290(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_141d95110

// @f4 0x141d951f0
namespace f4m_141d951f0 {
class hknpBody;

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int aSize) const;

    void* pHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x141d951f0
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<const hknpBody*, BSTObjectArenaScrapAlloc, 32>;
}   // namespace f4m_141d951f0

// @f4 0x141d95290
namespace f4m_141d95290 {
class BSTScatterTable {
public:
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    bool FUN_141d95290(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
BSTScatterTable::Entry* FUN_141d94da0(BSTScatterTable* table, BSTScatterTable::Entry* entries);
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_141d95290(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_141d94da0(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_141d95290

// @f4 0x141d953e0
namespace f4m_141d953e0 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool FUN_141d91270(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void FUN_141d95110();  // grows the table
    void FUN_141d953e0(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::FUN_141d953e0(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!FUN_141d91270(entries, hash, key, value, flag))
        FUN_141d95110();
}
}   // namespace f4m_141d953e0

// @f4 0x141d954a0
namespace f4m_141d954a0 {
extern unsigned char DAT_142e425a8[];

class hkReferencedObject_d954a0
{
public:
    void* vtable;
    unsigned int m_memSizeAndRefCount;
    uint8_t pad0c[0x4];
};

class hknpBSMaterial : public hkReferencedObject_d954a0
{
public:
    unsigned int m_uiFilterInfo;
    unsigned int m_uiMaterialCRC;
};

class hkMemoryAllocator
{
public:
    void* vtable;
};

template <class T>
class hkArrayBase
{
public:
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern "C" void FUN_1414d7200(hkMemoryAllocator& alloc, void* array, int elemSize);

// src: PC_PDB_2019 0x141d954a0
hknpBSMaterial& hkArrayBase<hknpBSMaterial>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        FUN_1414d7200(alloc, this, sizeof(hknpBSMaterial));
    }
    if (&m_data[m_size] != 0)
    {
        hknpBSMaterial* material = &m_data[m_size];
        material->m_memSizeAndRefCount = 0xffff0001;
        material->vtable = DAT_142e425a8;
        material->m_uiFilterInfo = 0;
        material->m_uiMaterialCRC = 0;
    }
    hknpBSMaterial* added = &m_data[m_size];
    m_size = m_size + 1;
    return *added;
}
}   // namespace f4m_141d954a0

// @f4 0x141d95510
namespace f4m_141d95510 {
struct BigEntryArray_141d95510
{
    void* data;
    int32_t size;
    uint32_t capacityBits;
};

void FUN_1414d7200(void* lock, BigEntryArray_141d95510* array, int itemSize);
void FUN_14165b530(void* dest, const void* src);

void FUN_141d95510(BigEntryArray_141d95510* array, void* lock, const void* src)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x80);

    char* slot = (char*)array->data + ((int64_t)array->size << 7);
    if (slot != 0)
        FUN_14165b530(slot, src);

    array->size++;
}
}   // namespace f4m_141d95510

// @f4 0x141d95570
namespace f4m_141d95570 {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* FUN_141d95570(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141d95570

// @f4 0x141d955c0
namespace f4m_141d955c0 {
// src: PDB 1.10.155
class hknpBSMaterial : public hkReferencedObject
{
public:
	unsigned int m_uiFilterInfo;
	unsigned int m_uiMaterialCRC;

	hknpBSMaterial() : m_uiFilterInfo(0), m_uiMaterialCRC(0) {}
};

class MaterialArray : public hkArrayBase<hknpBSMaterial>
{
public:
	// src: PC_PDB_2019 0x141d955c0
	void FUN_141d955c0(hkMemoryAllocator& alloc, int n);
};

void MaterialArray::FUN_141d955c0(hkMemoryAllocator& alloc, int n)
{
	_reserve(alloc, n);
	hkArrayUtil::destruct(m_data + n, m_size - n, hkTrait::IsPodType<hknpBSMaterial>::type());
	hkArrayUtil::construct(m_data + m_size, n - m_size, hkTrait::IsPodType<hknpBSMaterial>::type());
	m_size = n;
}
}   // namespace f4m_141d955c0

// @f4 0x141d957b0
namespace f4m_141d957b0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141d957b0();
};

int BGSActionData::FUN_141d957b0() {
    return 0;
}
}   // namespace f4m_141d957b0

// @f4 0x141d957c0
namespace f4m_141d957c0 {
// src: PC_PDB_2019 0x141d957c0  int hkArrayBase<hknpBSMaterial>::FUN_141d957c0() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_141d957c0() const;
};

int hkArrayBase::FUN_141d957c0() const
{
    return size;
}
}   // namespace f4m_141d957c0

// @f4 0x141d957d0
namespace f4m_141d957d0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141d957d0();
};

int BGSActionData::FUN_141d957d0() {
    return 0;
}
}   // namespace f4m_141d957d0

// @f4 0x141d957e0
namespace f4m_141d957e0 {
// A one-byte yes/no result returned by value.
struct BoolResult_141d957e0
{
	bool m_value;  // 00
};

// An object holding a 32-bit count at +8.
struct CountedObject_141d957e0
{
	void* unk00;
	unsigned int m_count;  // 08

	BoolResult_141d957e0 FUN_141d957e0() const;
};

// Returns whether the count is zero.
BoolResult_141d957e0 CountedObject_141d957e0::FUN_141d957e0() const
{
	BoolResult_141d957e0 result;
	result.m_value = m_count == 0;
	return result;
}
}   // namespace f4m_141d957e0

// @f4 0x141d957f0
namespace f4m_141d957f0 {
// Stand-in for the object whose first dword is a flags word.
class FlagObject_141d957f0 {
public:
    int flags;
    int FUN_141d957f0();
};

// Returns the flags word masked with bit 2 (value 4).
int FlagObject_141d957f0::FUN_141d957f0()
{
    return flags & 4;
}
}   // namespace f4m_141d957f0

// @f4 0x141d95800
namespace f4m_141d95800 {
struct HavokAllocator;
struct HavokReferencedObject;

struct CollisionEntry
{
    __m128 firstTransformColumn;
    __m128 secondTransformColumn;
    __m128 thirdTransformColumn;
    __m128 translation;
    __m128 bounds;
    HavokReferencedObject* shape;
    std::aligned_storage<0x28, 8>::type shapeState;
};

struct CollisionEntries
{
    CollisionEntry* entries;
    int32_t count;
    uint32_t capacityAndFlags;
};

extern HavokAllocator DAT_14382a4d0;
void FUN_1414d7200(HavokAllocator* allocator, CollisionEntries* array, int32_t entrySize);
void FUN_14165b530(CollisionEntry* destination, const CollisionEntry& source);

void FUN_141d95800(CollisionEntries* array, const CollisionEntry& source)
{
    if (static_cast<uint32_t>(array->count) == (array->capacityAndFlags & 0x3fffffffu))
        FUN_1414d7200(&DAT_14382a4d0, array, sizeof(CollisionEntry));

    CollisionEntry* destination = array->entries + array->count;
    if (destination)
        FUN_14165b530(destination, source);
    ++array->count;
}
}   // namespace f4m_141d95800

// @f4 0x141d959d0
namespace f4m_141d959d0 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e40;
extern __m128 DAT_142db9e50;
extern __m128 DAT_142db9e60;
extern __m128 DAT_142db9e70;
extern __m128i DAT_142db9ec0;
extern __m128 DAT_142db9dd0;
extern __m128 DAT_142db9de0;
extern __m128 DAT_142db9df0;
extern __m128 DAT_142db9eb0;
extern __m128 DAT_142db9e80;
extern __m128 DAT_142db9da0;
extern __m128 DAT_142db9db0;
extern __m128 DAT_142db9dc0;

// Four-lane math routine driven by constant tables.
__m128 FUN_141d959d0(const __m128* input)
{
    __m128 x = _mm_andnot_ps(DAT_142db9e00, *input);
    __m128 signBit = _mm_and_ps(DAT_142db9e00, *input);

    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(y);
    quadrant = _mm_add_epi32(quadrant, one);
    quadrant = _mm_andnot_si128(one, quadrant);
    y = _mm_cvtepi32_ps(quadrant);
    __m128i swap = _mm_and_si128(quadrant, four);
    swap = _mm_slli_epi32(swap, 29);
    signBit = _mm_xor_ps(signBit, _mm_castsi128_ps(swap));

    __m128 reduce1 = DAT_142db9e50;
    __m128 reduce2 = DAT_142db9e60;
    __m128 reduce3 = DAT_142db9e70;
    reduce1 = _mm_mul_ps(y, reduce1);
    reduce2 = _mm_mul_ps(y, reduce2);
    reduce3 = _mm_mul_ps(y, reduce3);
    x = _mm_add_ps(x, reduce1);
    x = _mm_add_ps(x, reduce2);
    x = _mm_add_ps(x, reduce3);

    y = DAT_142db9dd0;
    __m128 z = _mm_mul_ps(x, x);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, DAT_142db9de0);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, DAT_142db9df0);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 half = _mm_mul_ps(z, DAT_142db9eb0);
    y = _mm_sub_ps(y, half);
    y = _mm_add_ps(y, DAT_142db9e80);

    __m128 y2 = DAT_142db9da0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9db0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9dc0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    quadrant = _mm_and_si128(quadrant, two);
    quadrant = _mm_cmpeq_epi32(quadrant, _mm_setzero_si128());
    __m128 polyMask = _mm_castsi128_ps(quadrant);
    y2 = _mm_and_ps(polyMask, y2);
    y = _mm_andnot_ps(polyMask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, DAT_142db9e80);
    y = _mm_xor_ps(y, signBit);
    return y;
}
}   // namespace f4m_141d959d0

// @f4 0x141d95b20
namespace f4m_141d95b20 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e40;
extern __m128 DAT_142db9e50;
extern __m128 DAT_142db9e60;
extern __m128 DAT_142db9e70;
extern __m128i DAT_142db9ec0;
extern __declspec(align(16)) float DAT_142db9dd0[4];
extern __m128 DAT_142db9de0;
extern __m128 DAT_142db9df0;
extern __declspec(align(16)) float DAT_142db9eb0[4];
extern __m128 DAT_142db9e80;
extern __declspec(align(16)) float DAT_142db9da0[4];
extern __m128 DAT_142db9db0;
extern __m128 DAT_142db9dc0;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 FUN_141d95b20(__m128 value)
{
    __m128 magnitude = _mm_andnot_ps(DAT_142db9e00, value);
    __m128i two = _mm_add_epi32(DAT_142db9ec0, DAT_142db9ec0);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(DAT_142db9e40, magnitude));
    count = _mm_add_epi32(count, DAT_142db9ec0);
    count = _mm_andnot_si128(DAT_142db9ec0, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(DAT_142db9e60, countF);
    __m128 stepC = _mm_mul_ps(DAT_142db9e70, countF);
    __m128 stepA = _mm_mul_ps(DAT_142db9e50, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(DAT_142db9eb0), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(DAT_142db9dd0), square);
    evenPart = _mm_add_ps(evenPart, DAT_142db9de0);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, DAT_142db9df0);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, DAT_142db9e80);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(DAT_142db9da0), square);
    oddPart = _mm_add_ps(oddPart, DAT_142db9db0);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, DAT_142db9dc0);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, DAT_142db9e80);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_141d95b20

// @f4 0x141d95c50
namespace f4m_141d95c50 {
extern "C" const __m128 DAT_142db9da0;
extern "C" const __m128 DAT_142db9db0;
extern "C" const __m128 DAT_142db9dc0;
extern "C" const __m128 DAT_142db9dd0;
extern "C" const __m128 DAT_142db9de0;
extern "C" const __m128 DAT_142db9df0;
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e40;
extern "C" const __m128 DAT_142db9e50;
extern "C" const __m128 DAT_142db9e60;
extern "C" const __m128 DAT_142db9e70;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128i DAT_142db9ec0;

namespace hkMath {

__forceinline __m128 quadSinInl_141d95c50(const __m128& inX) {
    __m128 sign_bit = _mm_and_ps(DAT_142db9e00, inX);
    __m128 x = _mm_andnot_ps(DAT_142db9e00, inX);
    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    sign_bit = _mm_xor_ps(swap_sign_bit, sign_bit);

    __m128 xmm1 = _mm_mul_ps(y, DAT_142db9e50);
    __m128 xmm2 = _mm_mul_ps(y, DAT_142db9e60);
    __m128 xmm3 = _mm_mul_ps(y, DAT_142db9e70);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = DAT_142db9dd0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9de0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9df0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, DAT_142db9eb0);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, DAT_142db9e80);

    __m128 y2 = DAT_142db9da0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9db0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9dc0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, DAT_142db9e80);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

// src: PC_PDB_2019 0x141d95c50
float sin_141d95c50(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadSinInl_141d95c50(rr));
}

}  // namespace hkMath
}   // namespace f4m_141d95c50

// @f4 0x141d95da0
namespace f4m_141d95da0 {
// hkMath::cos  // src: PDB 1.10.155 (bhkCharacterController.obj)
// Scalar cosine from the Havok SSE math library: reduce the angle to a
// quarter-wave, evaluate the sine and cosine polynomials, pick one and
// clamp the result to 1.0.
extern "C"
{
extern const __m128 DAT_142db9da0;   // -1.9515295891e-4
extern const __m128 DAT_142db9db0;   //  8.3321608736e-3
extern const __m128 DAT_142db9dc0;   // -1.6666654611e-1
extern const __m128 DAT_142db9dd0;   //  2.443315711809948e-5
extern const __m128 DAT_142db9de0;   // -1.388731625493765e-3
extern const __m128 DAT_142db9df0;   //  4.166664568298827e-2
extern const __m128 DAT_142db9e00;   // sign mask
extern const __m128 DAT_142db9e40;   // 4 / pi
extern const __m128 DAT_142db9e50;   // DP1
extern const __m128 DAT_142db9e60;   // DP2
extern const __m128 DAT_142db9e70;   // DP3
extern const __m128 DAT_142db9e80;   // 1.0
extern const __m128 DAT_142db9eb0;   // 0.5
extern const __m128i DAT_142db9ec0;  // integer one
}

float FUN_141d95da0(const float r)
{
    __m128 x = _mm_load_ss(&r);

    // absolute value; the cosine is even
    __m128 v1 = _mm_andnot_ps(DAT_142db9e00, x);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);

    // scale by 4/pi and keep the nearest even integer quadrant
    __m128i v3 = _mm_add_epi32(_mm_cvttps_epi32(_mm_mul_ps(DAT_142db9e40, v1)), one);
    v3 = _mm_andnot_si128(one, v3);

    __m128 v4 = _mm_cvtepi32_ps(v3);
    __m128i v5 = _mm_sub_epi32(v3, two);

    // extended precision reduction: x -= y * (DP1 + DP2 + DP3)
    __m128 v6 = _mm_add_ps(_mm_mul_ps(DAT_142db9e50, v4), v1);
    v6 = _mm_add_ps(v6, _mm_mul_ps(DAT_142db9e60, v4));
    v6 = _mm_add_ps(v6, _mm_mul_ps(DAT_142db9e70, v4));

    // sign toggles for every other quadrant
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(v5, _mm_add_epi32(two, two)), 29);

    // polynomial selection mask
    __m128 polyMask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(v5, two), _mm_setzero_si128()));

    __m128 v8 = _mm_mul_ps(v6, v6);

    // cosine polynomial, 0 <= |x| <= pi/4
    __m128 cosPart = _mm_mul_ps(v8, DAT_142db9dd0);
    cosPart = _mm_add_ps(cosPart, DAT_142db9de0);
    cosPart = _mm_mul_ps(cosPart, v8);
    cosPart = _mm_add_ps(cosPart, DAT_142db9df0);
    cosPart = _mm_mul_ps(cosPart, v8);
    cosPart = _mm_mul_ps(cosPart, v8);
    cosPart = _mm_sub_ps(cosPart, _mm_mul_ps(v8, DAT_142db9eb0));
    cosPart = _mm_add_ps(cosPart, DAT_142db9e80);

    // sine polynomial, pi/4 <= |x| <= pi/2
    __m128 sinPart = _mm_mul_ps(v8, DAT_142db9da0);
    sinPart = _mm_add_ps(sinPart, DAT_142db9db0);
    sinPart = _mm_mul_ps(sinPart, v8);
    sinPart = _mm_add_ps(sinPart, DAT_142db9dc0);
    sinPart = _mm_mul_ps(sinPart, v8);
    sinPart = _mm_add_ps(_mm_mul_ps(sinPart, v6), v6);

    __m128 result = _mm_or_ps(_mm_and_ps(polyMask, sinPart), _mm_andnot_ps(polyMask, cosPart));
    result = _mm_min_ps(result, DAT_142db9e80);
    result = _mm_xor_ps(result, _mm_castsi128_ps(sign));
    return _mm_cvtss_f32(result);
}
}   // namespace f4m_141d95da0

// @f4 0x141d95f00
namespace f4m_141d95f00 {
class bhkCharacterState;

// src: RTTI (slot 5 of bhkCharacterState's vtable, shared with 7 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141d95f00(bhkCharacterState* object)
{
}
}   // namespace f4m_141d95f00

// @f4 0x141d95f10
namespace f4m_141d95f10 {
class bhkCharacterState;

// src: RTTI (slot 6 of bhkCharacterState's vtable, shared with 7 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141d95f10(bhkCharacterState* object)
{
}
}   // namespace f4m_141d95f10

// @f4 0x141d95f20
namespace f4m_141d95f20 {
struct Object;

struct Object
{
	float f0;
	float f4;
	float f8;
	char pad0c[0x4];
	float f10;
	float f14;
	float f18;
	char pad1c[0x4];
	float f20;
	float f24;
	float f28;
	char pad2c[0x4];
	unsigned __int64 u30;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

Object* FUN_141d95f20(Object* apThis)
{
	apThis->f0 = DAT_145c08da0;
	apThis->f4 = DAT_145c08da4;
	apThis->f8 = DAT_145c08da8;
	apThis->f10 = DAT_145c08da0;
	apThis->f14 = DAT_145c08da4;
	apThis->f18 = DAT_145c08da8;
	apThis->f20 = DAT_145c08da0;
	apThis->f24 = DAT_145c08da4;
	float v0 = DAT_145c08da8;
	apThis->u30 = 0;
	apThis->f28 = v0;
	return apThis;
}
}   // namespace f4m_141d95f20

// @f4 0x141d95fb0
namespace f4m_141d95fb0 {
class bhkNPCollisionObject
{
public:
    void* vftable;
    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& arOther) : ptr(arOther.ptr)
    {
        T* obj = arOther.ptr;
        if (obj)
            _InterlockedIncrement(&obj->refCount);
        ptr = obj;
    }

    T* ptr;
};

struct __declspec(align(16)) NiPoint3A
{
    NiPoint3A(const NiPoint3A& arOther)
    {
        _mm_store_ps(f, _mm_load_ps(arOther.f));
    }
    union
    {
        __m128 value;
        float f[4];
    };
};

struct __declspec(align(16)) DamageImpactData
{
    NiPoint3A kLocation;
    NiPoint3A kNormal;
    NiPoint3A kVelocity;
    NiPointer<bhkNPCollisionObject> spColObj;

    DamageImpactData(const DamageImpactData& arSource);
};

// src: PC_PDB_2019 0x141d95fb0
DamageImpactData::DamageImpactData(const DamageImpactData& arSource)
    : kLocation(arSource.kLocation)
    , kNormal(arSource.kNormal)
    , kVelocity(arSource.kVelocity)
    , spColObj(arSource.spColObj)
{
}
}   // namespace f4m_141d95fb0

// @f4 0x141d95ff0
namespace f4m_141d95ff0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141d95ff0_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141d95ff0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == arg2)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
        if (!(value211 == value251)) {
            if (!(value251 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value251)->value);
            }
            *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value251;
            if (!(value211 == 0)) {
                const uint32_t atomicValue521 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value211)->value));
                if (!(atomicValue521 != 0)) {
                    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value211);
                    reinterpret_cast<DispatchInterface141d95ff0_3d*>(value211)->Invoke();
                }
            }
        }
        const __m128 value641 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
        _mm_store_ps(reinterpret_cast<float*>(arg1), value641);
        const __m128 value701 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x10));
        _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value701);
        const __m128 value781 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x20));
        _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value781);
    }
    return arg1;
}
}   // namespace f4m_141d95ff0
