// src/f4staging/f4blk_140270000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <new>

// @f4 0x14027f010
namespace f4m_14027f010 {
extern "C" void FUN_141b10740(void* out, void* a, uint32_t b, uint32_t c);
extern "C" void FUN_14027d5e0(void* self, void* a, uint32_t b, void* c, void* d);

extern "C" void FUN_14027f010(void* self, void* a, void* b)
{
    uint32_t local;
    void* saved = a;
    FUN_141b10740(&local, saved, 0xC, 0);
    FUN_14027d5e0(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), local, saved, b);
}
}   // namespace f4m_14027f010

// @f4 0x14027f080
namespace f4m_14027f080 {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x10];
        Entry* next;
    };

    Entry* FUN_14027f080(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_14027f080(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14027f080

// @f4 0x14027f180
namespace f4m_14027f180 {
void FUN_141b10740(void* buffer, void* context, uint32_t count, uint32_t flags);

uint32_t FUN_14027f180(void* object, void* context)
{
    uint32_t result;
    FUN_141b10740(&result, context, 12, 0);
    return result;
}
}   // namespace f4m_14027f180

// @f4 0x14027f1f0
namespace f4m_14027f1f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_14027f1f0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14027f1f0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 12);
}
}   // namespace f4m_14027f1f0

// @f4 0x14027f230
namespace f4m_14027f230 {
extern const void* const DAT_142c4a948[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveHeapArrayForCByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    entries->size = 0;
    const void* callback[] = {DAT_142c4a948, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0xc) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_14027f230

// @f4 0x14027f3f0
namespace f4m_14027f3f0 {
// Does nothing (an empty override or callback).
void FUN_14027f3f0()
{
}
}   // namespace f4m_14027f3f0

// @f4 0x14027f690
namespace f4m_14027f690 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10740(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_FUN_14027f690
{
    unsigned int key[3];
    unsigned int padkey[1];
    Entry_FUN_14027f690* next;
};

struct Table_FUN_14027f690
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14027f690* entries;
};

void FUN_14027f7d0(Table_FUN_14027f690* table, Entry_FUN_14027f690* entries, unsigned int hash, Entry_FUN_14027f690* source);

void FUN_14027f690(Table_FUN_14027f690* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14027f690* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14027f690* entries = (Entry_FUN_14027f690*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14027f690), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14027f690* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10740(&hash, e->key, sizeof(e->key), 0);
                FUN_14027f7d0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14027f690

// @f4 0x14027f7d0
namespace f4m_14027f7d0 {
struct ScatterEntry_14027f7d0 {
    uint8_t payload[0x10];
    ScatterEntry_14027f7d0* next;
};

struct ScatterTable_14027f7d0;
extern ScatterEntry_14027f7d0* FUN_14027f080(ScatterTable_14027f7d0* table, ScatterEntry_14027f7d0* entries);
extern void FUN_141b10740(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable_14027f7d0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14027f7d0* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_14027f7d0* entries, uint32_t hash, const ScatterEntry_14027f7d0* entry);
};

bool ScatterTable_14027f7d0::InsertEntry(ScatterEntry_14027f7d0* entries, uint32_t hash, const ScatterEntry_14027f7d0* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_14027f7d0* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_14027f7d0), entry, sizeof(ScatterEntry_14027f7d0));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_14027f7d0* freeSlot = FUN_14027f080(this, entries);
            uint32_t existingHash;
            FUN_141b10740(&existingHash, bucket, 0xc, 0);
            ScatterEntry_14027f7d0* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_14027f7d0), entry, sizeof(ScatterEntry_14027f7d0));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_14027f7d0), bucket, sizeof(ScatterEntry_14027f7d0));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_14027f7d0), entry, sizeof(ScatterEntry_14027f7d0));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14027f7d0

// @f4 0x14027f930
namespace f4m_14027f930 {
// Object layout as used here: a pointer at +0x20 is passed on to the helper.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void FUN_141b10740(uint32_t* result, void* key, uint32_t size, void* extra);
extern void FUN_14027f690(Owner* owner);
extern bool FUN_14027d810(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// Retries the keyed lookup until it succeeds, resetting the owner between attempts.
bool FUN_14027f930(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    FUN_141b10740(&checksum, key, 12, 0);
    uint32_t value = checksum;
    uint8_t result;
    bool done = FUN_14027d810(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        FUN_14027f690(owner);
        done = FUN_14027d810(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace f4m_14027f930

// @f4 0x14027f9c0
namespace f4m_14027f9c0 {
struct NVFlex_Triangle;  // NVFlex::Triangle
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_14027ee70(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool NVFlex_TriangleArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 12  /* sizeof(NVFlex::Triangle) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 12  /* sizeof(NVFlex::Triangle) */);
        }
        if (result) {
            FUN_14027ee70(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_14027ee70(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14027f9c0

// @f4 0x14027fad0
namespace f4m_14027fad0 {
struct TripleWordEntry {
  uint32_t first;
  uint32_t second;
  uint32_t third;
};
extern void FUN_141b11260(void *first, void *second, void *temporary,
                         uint32_t itemSize);
// src: reasoned swapping of two twelve-byte entries through scratch storage.
void SwapTripleWordEntries(TripleWordEntry *const *owner, uint32_t first,
                           uint32_t second) {
  TripleWordEntry temporary;
  FUN_141b11260(*owner + first, *owner + second, &temporary,
                sizeof(TripleWordEntry));
}
}   // namespace f4m_14027fad0

// @f4 0x14027fb10
namespace f4m_14027fb10 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void FUN_141b11260(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void FUN_14027fb10(Arg* a, Arg* b)
{
    Scratch scratch;
    FUN_141b11260(a, b, &scratch, 12);
}
}   // namespace f4m_14027fb10

// @f4 0x14027fb30
namespace f4m_14027fb30 {
extern "C"
{
    extern const __m128 DAT_142c4a520;
    extern const __m128 DAT_142c5af20;
}

namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
};

extern "C" void FUN_14027fba0(XMMATRIX* result, __m128 const& Normal, float Angle);

// src: PC_PDB_2019 0x14027fb30
XMMATRIX XMMatrixRotationAxis(__m128 const& Axis, float Angle)
{
    XMMATRIX result;
    __m128 axis = Axis;
    __m128 mask = DAT_142c4a520;
    __m128 sq = _mm_mul_ps(axis, axis);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    sq = _mm_shuffle_ps(sq, sq, 0);
    __m128 len = _mm_sqrt_ps(sq);
    mask = _mm_cmpneq_ps(mask, sq);
    __m128 Normal = _mm_div_ps(axis, len);
    __m128 zero = _mm_setzero_ps();
    __m128 nonzero = _mm_cmpneq_ps(len, zero);
    Normal = _mm_and_ps(Normal, nonzero);
    Normal = _mm_and_ps(Normal, mask);
    mask = _mm_andnot_ps(mask, DAT_142c5af20);
    Normal = _mm_or_ps(Normal, mask);
    FUN_14027fba0(&result, Normal, Angle);
    return result;
}
}
}   // namespace f4m_14027fb30

// @f4 0x14027fba0
namespace f4m_14027fba0 {
namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
};

void XMScalarSinCos(float* pSin, float* pCos, float Value);

extern const float DAT_142c48d60;
extern const __m128 DAT_142c49380;
extern const __m128 DAT_142c48f50;

// src: PC_PDB_2019 0x14027fba0
XMMATRIX XMMatrixRotationNormal(const __m128& NormalAxis, float Angle)
{
    float fSinAngle;
    float fCosAngle;
    XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 C2 = _mm_set_ps1(DAT_142c48d60 - fCosAngle);
    __m128 C1 = _mm_set_ps1(fCosAngle);
    __m128 C0 = _mm_set_ps1(fSinAngle);

    __m128 N0 = _mm_shuffle_ps(NormalAxis, NormalAxis, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 N1 = _mm_shuffle_ps(NormalAxis, NormalAxis, _MM_SHUFFLE(3, 1, 0, 2));

    __m128 V0 = _mm_mul_ps(C2, N0);
    V0 = _mm_mul_ps(V0, N1);

    __m128 R0 = _mm_mul_ps(C2, NormalAxis);
    R0 = _mm_mul_ps(R0, NormalAxis);
    R0 = _mm_add_ps(R0, C1);

    __m128 R1 = _mm_mul_ps(C0, NormalAxis);
    R1 = _mm_add_ps(R1, V0);
    __m128 R2 = _mm_mul_ps(C0, NormalAxis);
    R2 = _mm_sub_ps(V0, R2);

    V0 = _mm_and_ps(R0, DAT_142c49380);

    __m128 V1 = _mm_shuffle_ps(R1, R2, 0x98);
    V1 = _mm_shuffle_ps(V1, V1, 0x39);
    __m128 V2 = _mm_shuffle_ps(R1, R2, 0x05);
    V2 = _mm_shuffle_ps(V2, V2, 0x88);

    XMMATRIX M;
    M.r[0] = _mm_shuffle_ps(V0, V1, 0x4c);
    M.r[0] = _mm_shuffle_ps(M.r[0], M.r[0], 0x78);
    M.r[1] = _mm_shuffle_ps(V0, V1, 0xed);
    M.r[1] = _mm_shuffle_ps(M.r[1], M.r[1], 0x72);
    M.r[2] = _mm_shuffle_ps(V2, V0, 0xe4);
    M.r[3] = DAT_142c48f50;
    return M;
}
}
}   // namespace f4m_14027fba0

// @f4 0x14027fc90
namespace f4m_14027fc90 {
struct BufferAllocator
{
    virtual void* Allocate(int32_t bytes) = 0;
    virtual void* AllocateBuffer(int32_t& bytes) = 0;
    virtual void Free(void* buffer, int32_t bytes) = 0;
    virtual void* ResizeBuffer(void* buffer, int32_t oldBytes, int32_t& newBytes) = 0;
    virtual void FreeBuffer(void* buffer, int32_t bytes) = 0;
};

struct BufferArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;

    void FUN_14027fc90(BufferAllocator* allocator);
};

void BufferArray::FUN_14027fc90(BufferAllocator* allocator)
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
        allocator->FreeBuffer(data, capacity & 0x3fffffff);
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14027fc90

// @f4 0x14027fcf0
namespace f4m_14027fcf0 {
struct BufferAllocator
{
    virtual void* Allocate(int32_t bytes) = 0;
    virtual void* AllocateBuffer(int32_t& bytes) = 0;
    virtual void Free(void* buffer, int32_t bytes) = 0;
    virtual void* ResizeBuffer(void* buffer, int32_t oldBytes, int32_t& newBytes) = 0;
    virtual void FreeBuffer(void* buffer, int32_t bytes) = 0;
};

struct IndexArray
{
    uint32_t* data;
    int32_t size;
    int32_t capacityAndFlags;

    void FUN_14027fcf0(BufferAllocator* allocator);
};

void IndexArray::FUN_14027fcf0(BufferAllocator* allocator)
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        const uint32_t bytes = (capacity & 0x3fffffffu) * sizeof(*data);
        allocator->FreeBuffer(data, static_cast<int32_t>(bytes));
    }
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14027fcf0

// @f4 0x14027fd50
namespace f4m_14027fd50 {
// Empties an hkArray of 16-byte elements and gives its buffer back to the given allocator, unless the array does
// not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

struct Element16
{
    uint64_t first;
    uint64_t second;
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void FUN_14027fd50(hkMemoryAllocator& allocator);

    Element16* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::FUN_14027fd50(hkMemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element16));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_14027fd50

// @f4 0x14027fdb0
namespace f4m_14027fdb0 {
// Empties a Havok array of 16-byte elements and gives its buffer back to the allocator (unless the buffer is not
// owned), leaving it with no storage.

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* a_data, int32_t a_numBytes);
};

struct hkVector4
{
	float x, y, z, w;
};

struct hkVector4Array
{
	void FUN_14027fdb0(hkMemoryAllocator* a_allocator);

	hkVector4* data;            // 00
	int32_t size;               // 08
	int32_t capacityAndFlags;   // 0C
};

void hkVector4Array::FUN_14027fdb0(hkMemoryAllocator* a_allocator)
{
	size = 0;
	if (capacityAndFlags >= 0)
		a_allocator->bufFree(data, (int32_t)((capacityAndFlags & 0x3FFFFFFF) * sizeof(hkVector4)));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14027fdb0

// @f4 0x14027fe10
namespace f4m_14027fe10 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef unsigned int Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_14027fe10(Allocator& allocator, const Element& value);
};
void Array::FUN_14027fe10(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_14027fe10
