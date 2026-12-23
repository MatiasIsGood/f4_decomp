// src/f4staging/f4blk_140020000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x140026010
namespace f4m_140026010 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_1400235e0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

bool FUN_140026010(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1400235e0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140026010

// @f4 0x140026160
namespace f4m_140026160 {
struct Chunk {
    char pad[0x40];
    Chunk* next;
    char pad2[0x20];
    uint32_t zero;
};
struct S {
    uint32_t a;
    uint32_t count;
    Chunk* cur;
    Chunk* free;
};
extern Chunk* FUN_141b13790(void*, uint32_t);
extern void FUN_14001d750(S*, Chunk**, void*, void*, void*, bool);

void FUN_140026160(S* self, void* a, void* b)
{
    if (self->cur == nullptr) {
        Chunk* chunk;
        if (self->free) {
            chunk = self->free;
            self->free = chunk->next;
        } else {
            chunk = FUN_141b13790(self, 0x80);
            self->count += 4;
        }
        chunk->zero = 0;
        self->cur = chunk;
        chunk->next = nullptr;
    }
    void* tmp;
    FUN_14001d750(self, &self->cur, a, b, &tmp, false);
}
}   // namespace f4m_140026160

// @f4 0x1400261f0
namespace f4m_1400261f0 {
// Inserts a key and its value into a scatter table keyed by 32-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool FUN_14001e370(Entry* table, uint32_t hash, const uint32_t& key, const TableValue& value, bool& flag);
    void FUN_1400251f0();  // grows the table
    void FUN_1400261f0(const uint32_t& key, const TableValue& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::FUN_1400261f0(const uint32_t& key, const TableValue& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!FUN_14001e370(entries, hash, key, value, flag))
        FUN_1400251f0();
}
}   // namespace f4m_1400261f0

// @f4 0x140026280
namespace f4m_140026280 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140026280
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14001e4e0(HashMap_140026280* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140025300(HashMap_140026280* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140026280(HashMap_140026280* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14001e4e0(map, map->entries, hash, key, value, &existed))
    {
        FUN_140025300(map);
    }
}
}   // namespace f4m_140026280

// @f4 0x140026520
namespace f4m_140026520 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSProcedureRangeExecState_WaypointRecordArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140026520

// @f4 0x1400265b0
namespace f4m_1400265b0 {
struct Array_1400265b0 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall FUN_141b10ff0(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall FUN_141b11070(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_1400265b0(uint32_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint32_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_1400265b0::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, a_newSize, sizeof(uint32_t));
        } else {
            ok = FUN_141b11070(this, a_newSize, size, 0, 0, sizeof(uint32_t));
        }
        if (ok) {
            ConstructRange_1400265b0(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_1400265b0(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_1400265b0

// @f4 0x1400266c0
namespace f4m_1400266c0 {
// 0x1400266c0
// bhkPickData::SetStartEnd(NiPoint3 const& arStart, NiPoint3 const& arEnd)
//
// Both points are scaled by the shared BGS->Havok float scale into hkVector4f
// temporaries built lane by lane (W = 0). The cast direction is their difference
// with its W lane taken from the zero vector, its negative zeros cleared, and the
// inverse direction is built with the SET_MAX reciprocal (rcpps plus one Newton
// step, a huge signed value on zero lanes); the integer octant mask for the query
// rides in the W lane of the inverse direction.

extern "C" { extern const float DAT_1458ceab0; }
extern "C" { extern const __declspec(align(16)) hkInt32 DAT_143828480[4]; }

class hknpRayCastQuery
{
public:
    char m_pad0[0x20];
    hkVector4f m_from;            // +0x20
    hkVector4f m_direction;       // +0x30
    hkVector4f m_invDirection;    // +0x40
};

class bhkPickData
{
public:
    void SetStartEnd(const NiPoint3& arStart, const NiPoint3& arEnd);

    hknpRayCastQuery npCastQuery;  // +0x00
};

// src: PC_PDB_2019 0x1400266c0
void bhkPickData::SetStartEnd(const NiPoint3& arStart, const NiPoint3& arEnd)
{
    hkVector4f to;
    to.m_quad.m128_f32[0] = DAT_1458ceab0 * arEnd.x;
    to.m_quad.m128_f32[1] = DAT_1458ceab0 * arEnd.y;
    to.m_quad.m128_f32[2] = DAT_1458ceab0 * arEnd.z;
    to.m_quad.m128_f32[3] = 0.0f;

    hkVector4f from;
    from.m_quad.m128_f32[0] = DAT_1458ceab0 * arStart.x;
    from.m_quad.m128_f32[1] = DAT_1458ceab0 * arStart.y;
    from.m_quad.m128_f32[2] = DAT_1458ceab0 * arStart.z;
    from.m_quad.m128_f32[3] = 0.0f;

    hkVector4f zero;
    zero.setZero();

    hkVector4f dir;
    dir.setSub(to, from);
    dir.m_quad = _mm_shuffle_ps(dir.m_quad, _mm_unpackhi_ps(dir.m_quad, *(const __m128*)DAT_143828480), 0xc4);
    dir.m_quad = _mm_andnot_ps(_mm_cmpeq_ps(zero.m_quad, dir.m_quad), dir.m_quad);

    hkVector4f zeroM;
    zeroM.setZero();

    hkVector4f inv;
    hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>::apply(inv.m_quad, dir);
    inv.setInt24W(zeroM.lessEqual(dir).getMask() & 7);

    npCastQuery.m_from = from;
    npCastQuery.m_direction = dir;
    npCastQuery.m_invDirection = inv;
}
}   // namespace f4m_1400266c0

// @f4 0x140026870
namespace f4m_140026870 {
struct WideSlot {
    uint64_t first;
    uint64_t second;
};

struct SlotTable {
    void FUN_140026870(uint32_t index, uint32_t last);

    WideSlot wide[4];
    uint64_t unk40;
    uint64_t narrow[8];
};

// Removes the entries from index up to last by shifting both arrays down.
void SlotTable::FUN_140026870(uint32_t index, uint32_t last) {
    uint32_t count = last - index;
    if (count) {
        memmove_s(wide + index, count * sizeof(WideSlot), wide + index + 1, count * sizeof(WideSlot));
        memmove_s(narrow + index, count * sizeof(uint64_t), narrow + index + 1, count * sizeof(uint64_t));
    }
}
}   // namespace f4m_140026870

// @f4 0x1400268e0
namespace f4m_1400268e0 {
// src: Fallout 4 executable; shifts two overlapping ranges one element forward.
void ShiftInsertRanges(uint8_t* base, uint32_t index, uint32_t endIndex)
{
    const uint32_t count = endIndex - index;
    if (count != 0) {
        const size_t firstBytes = static_cast<size_t>(count) * 16;
        const size_t start = index;
        uint8_t* const first = base + start * 16;
        memmove_s(first + 16, firstBytes, first, firstBytes);

        const size_t secondBytes = static_cast<size_t>(count) * 8;
        const uint8_t* const second = (base + 0x48) + start * 8;
        memmove_s(base + (start + 10) * 8, secondBytes, second, secondBytes);
    }
}
}   // namespace f4m_1400268e0

// @f4 0x140026a20
namespace f4m_140026a20 {
extern __m128 DAT_142c4a520;

void FUN_140026a20(void* p)
{
    float* pf = (float*)p;
    __m128 v = _mm_load_ps(pf);
    __m128 s = _mm_mul_ps(v, v);
    __m128 t = _mm_shuffle_ps(s, s, 0x99);
    s = _mm_add_ss(s, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    s = _mm_add_ss(s, t);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(s, s, 0));
    __m128 zero = _mm_setzero_ps();
    __m128 cd = _mm_load_ps((float*)&DAT_142c4a520);
    __m128 m1 = _mm_cmpneq_ps(len, zero);
    __m128 m2 = _mm_cmpneq_ps(cd, len);
    __m128 r = _mm_and_ps(_mm_div_ps(v, len), m1);
    r = _mm_and_ps(r, m2);
    _mm_store_ps(pf, r);
}
}   // namespace f4m_140026a20

// @f4 0x140026a70
namespace f4m_140026a70 {
void FUN_140026a70(BSSpinLock* lock)
{
    uint32_t c = lock->lockCount;
    uint32_t next = c - 1;
    if (next == 0) {
        lock->owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)c);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}
}   // namespace f4m_140026a70

// @f4 0x140026a90
namespace f4m_140026a90 {
extern "C" void FUN_141b10bf0(void* self);
// src: PC_PDB_2019 0x140026a90
void FUN_140026a90(void* self) { FUN_141b10bf0(self); }
}   // namespace f4m_140026a90

// @f4 0x140026aa0
namespace f4m_140026aa0 {
void FUN_140026aa0(BSSpinLock* lock)
{
    uint32_t c = lock->lockCount;
    uint32_t next = c - 1;
    if (next == 0) {
        lock->owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)c);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}
}   // namespace f4m_140026aa0

// @f4 0x140026ac0
namespace f4m_140026ac0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140025af0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140026ac0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140026ac0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140025af0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140026ac0

// @f4 0x140026c80
namespace f4m_140026c80 {
bool FUN_14248b260(void*, void*);

bool FUN_140026c80(void* a, void* b)
{
    FUN_14248b260(b, a);
    return true;
}
}   // namespace f4m_140026c80

// @f4 0x140026ca0
namespace f4m_140026ca0 {
struct S {
    char pad[0x10];
    float f10, f14, f18, f1c, f20, f24, f28;
};

class Sink {
public:
    virtual void a() {}
    virtual void set(float v) {}
};

void FUN_140026ca0(S* self, Sink* sink)
{
    sink->set(self->f1c);
    sink->set(self->f20);
    sink->set(self->f24);
    sink->set(self->f10);
    sink->set(self->f14);
    sink->set(self->f18);
    sink->set(self->f28);
}
}   // namespace f4m_140026ca0

// @f4 0x140026d20
namespace f4m_140026d20 {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

bool FUN_140026d20(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140026d20

// @f4 0x140026d30
namespace f4m_140026d30 {
struct Node {
    void* payload;
    Node* next;
};

class Iface {
public:
    virtual void a() {}
    virtual void b() {}
    virtual void c() {}
    virtual bool check(void* p) { return false; }
};

struct S : Iface {
    char pad[0x108];
    uint64_t flag;
    Node first;
};

bool FUN_140026d30(S* self)
{
    bool b = self->flag != 0;
    if (b) {
        Node* n = &self->first;
        while (n) {
            b = (uint8_t)(b & self->check(n->payload));
            n = n->next;
        }
    }
    return b;
}
}   // namespace f4m_140026d30

// @f4 0x140026da0
namespace f4m_140026da0 {
struct CheckContext {
    bool* result;
    void* owner;
};

extern "C" void FUN_14001db40(void* context, CheckContext* check);

bool FUN_140026da0(void* owner)
{
    unsigned char* fields = static_cast<unsigned char*>(owner);
    bool result = *reinterpret_cast<void**>(fields + 0x110) != 0;
    if (result) {
        CheckContext check;
        check.owner = owner;
        void* context = *reinterpret_cast<void**>(fields + 0x128);
        check.result = &result;
        if (context)
            FUN_14001db40(context, &check);
    }
    return result;
}
}   // namespace f4m_140026da0

// @f4 0x140026ed0
namespace f4m_140026ed0 {
class hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
};

// src: PC_PDB_2019 0x140026ed0
void hkBaseObject::__first_virtual_table_function__()
{
}
}   // namespace f4m_140026ed0

// @f4 0x140026ee0
namespace f4m_140026ee0 {
bool FUN_140026ee0(long* target, long* expected, long* desired)
{
    long expectedValue = *expected;
    long desiredValue = *desired;
    return _InterlockedCompareExchange(target, desiredValue, expectedValue) == expectedValue;
}
}   // namespace f4m_140026ee0

// @f4 0x140026f40
namespace f4m_140026f40 {
void FUN_140026f40(__m128* result, const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    *result = _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_140026f40

// @f4 0x140026f60
namespace f4m_140026f60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* FUN_140026f60(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace f4m_140026f60

// @f4 0x140026f80
namespace f4m_140026f80 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* FUN_140026f80(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace f4m_140026f80

// @f4 0x140026fa0
namespace f4m_140026fa0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* FUN_140026fa0(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace f4m_140026fa0

// @f4 0x140026fc0
namespace f4m_140026fc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* FUN_140026fc0(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace f4m_140026fc0

// @f4 0x140026fe0
namespace f4m_140026fe0 {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_140026fe0() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_140026fe0() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_140026fe0
