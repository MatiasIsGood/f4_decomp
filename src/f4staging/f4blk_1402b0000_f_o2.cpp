// src/f4staging/f4blk_1402b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x1402bf000
namespace f4m_1402bf000 {
uint64_t FUN_1402bee90();

uint64_t FUN_1402bf000(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        FUN_1402bee90();
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        return value2;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    return value1;
}
}   // namespace f4m_1402bf000

// @f4 0x1402bf060
namespace f4m_1402bf060 {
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

    TableEntry* FUN_1402bf060(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1402bf060(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_1402bf060

// @f4 0x1402bf0c0
namespace f4m_1402bf0c0 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_1402bf0c0(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_1402bf0c0

// @f4 0x1402bf190
namespace f4m_1402bf190 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values FinalizeDismembermentData*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* FUN_1402bf190(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryKernel::FUN_1402bf190(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* entry = nullptr;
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
}   // namespace f4m_1402bf190

// @f4 0x1402bf200
namespace f4m_1402bf200 {
struct NiRTTI;
extern const NiRTTI DAT_1458e29d8;

class BSDismembermentExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDismembermentExtraData::GetRTTI() const
{
    return &DAT_1458e29d8;
}
}   // namespace f4m_1402bf200

// @f4 0x1402bf210
namespace f4m_1402bf210 {
struct NiRTTI;
extern const NiRTTI DAT_1458e29f0;

class BSDismembermentLimbExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDismembermentLimbExtraData::GetRTTI() const
{
    return &DAT_1458e29f0;
}
}   // namespace f4m_1402bf210

// @f4 0x1402bf220
namespace f4m_1402bf220 {
class NiRTTI;
extern const NiRTTI DAT_146723128;

class BSShaderMaterialExtraData {
public:
    virtual const NiRTTI* FUN_1402bf220() const;
};

const NiRTTI* BSShaderMaterialExtraData::FUN_1402bf220() const
{
    return &DAT_146723128;
}
}   // namespace f4m_1402bf220

// @f4 0x1402bf230
namespace f4m_1402bf230 {
// Reasoned: three parallel arrays of four; reads all three values at an index.
struct FUN_1402bf230_Table
{
    void FUN_1402bf230(uint32_t index, uint32_t* a, uint32_t* b, uint32_t* c) const;

    uint32_t first[4];  // 0x00
    uint32_t second[4]; // 0x10
    uint32_t third[4];  // 0x20
};

void FUN_1402bf230_Table::FUN_1402bf230(uint32_t index, uint32_t* a, uint32_t* b, uint32_t* c) const
{
    *a = first[index];
    *b = second[index];
    *c = third[index];
}
}   // namespace f4m_1402bf230

// @f4 0x1402bf250
namespace f4m_1402bf250 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

// Copies one column of the matrix into the point.
void FUN_1402bf250(const NiMatrix3* matrix, uint32_t column, NiPoint3* out)
{
    out->x = matrix->entry[0][column];
    out->y = matrix->entry[1][column];
    out->z = matrix->entry[2][column];
}
}   // namespace f4m_1402bf250

// @f4 0x1402bf270
namespace f4m_1402bf270 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bf270 {
    uint8_t unknown0[104];
    int value;
};

// Reads the value through argument 1.
int FUN_1402bf270(Owner_1402bf270* p) { return p->value; }
}   // namespace f4m_1402bf270

// @f4 0x1402bf280
namespace f4m_1402bf280 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bf280 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int FUN_1402bf280(Owner_1402bf280* p) { return p->value; }
}   // namespace f4m_1402bf280

// @f4 0x1402bf290
namespace f4m_1402bf290 {
extern "C" uint64_t FUN_1402bf290(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1402bf290

// @f4 0x1402bf2b0
namespace f4m_1402bf2b0 {
// Forward declarations for types not in shared headers
struct FinalizeDismembermentData; // src: PDB 1.10.155

struct BSUntypedPointerHandle_21_5 // src: PDB 1.10.155
{
    unsigned int iBits;
};

struct BSPointerHandle_TESObjectREFR // src: PDB 1.10.155
    : BSUntypedPointerHandle_21_5
{
};

struct BSTScatterTableDefaultKVStorage_REFR_FinalizeDism // src: PDB 1.10.155
{
    BSPointerHandle_TESObjectREFR Key;
    FinalizeDismembermentData* Value;
};

struct __declspec(align(8)) BSTScatterTableEntry_REFR_FinalizeDism // src: PDB 1.10.155
    : BSTScatterTableDefaultKVStorage_REFR_FinalizeDism
{
    BSTScatterTableEntry_REFR_FinalizeDism* pNext;
};

struct BSTScatterTableKernel_REFR_FinalizeDism // src: PDB 1.10.155
{
    char pad0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry_REFR_FinalizeDism* pTerminator;

    const BSTScatterTableEntry_REFR_FinalizeDism* FUN_1402bf2b0(
        const BSTScatterTableEntry_REFR_FinalizeDism* apTable,
        unsigned int auiHashValue);
};

// HashToEntry: compute the bucket slot for the given hash value // src: PDB 1.10.155
const BSTScatterTableEntry_REFR_FinalizeDism* BSTScatterTableKernel_REFR_FinalizeDism::FUN_1402bf2b0(
    const BSTScatterTableEntry_REFR_FinalizeDism* apTable,
    unsigned int auiHashValue)
{
    return &apTable[auiHashValue & (this->uiSize - 1)];
}
}   // namespace f4m_1402bf2b0

// @f4 0x1402bf2d0
namespace f4m_1402bf2d0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1402bf2d0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1402bf2d0

// @f4 0x1402bf2e0
namespace f4m_1402bf2e0 {
extern const void* const DAT_142c6b140[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedArrayForC0ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c6b140, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0xc0);
}
}   // namespace f4m_1402bf2e0

// @f4 0x1402bf340
namespace f4m_1402bf340 {
uint64_t FUN_140244840();

uint64_t FUN_1402bf340(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_140244840();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return arg2;
    }
    _mm_store_ps(reinterpret_cast<float*>(arg2), _mm_setzero_ps());
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0x10), _mm_setzero_ps());
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0x20), _mm_setzero_ps());
    return arg2;
}
}   // namespace f4m_1402bf340

// @f4 0x1402bf370
namespace f4m_1402bf370 {
struct Matrix3
{
    float row[3][4];
};

struct Vector3
{
    float x;
    float y;
    float z;
};

struct __declspec(align(16)) AlignedVector3
{
    float x;
    float y;
    float z;
};

struct Transform
{
    Matrix3 rotation;
    Vector3 translation;
    float scale;
};

void FUN_140244840(const Matrix3* input, Matrix3* inverse);

void FUN_1402bf370(const Transform* input, Transform* inverse)
{
    FUN_140244840(&input->rotation, &inverse->rotation);
    const float inverseScale = 1.0f / input->scale;
    inverse->scale = inverseScale;

    const float x = -input->translation.x;
    const float y = -input->translation.y;
    const float z = -input->translation.z;
    const Matrix3& matrix = inverse->rotation;

    AlignedVector3 rotated;
    rotated.x = y * matrix.row[1][0] + x * matrix.row[0][0] + z * matrix.row[2][0];
    rotated.y = y * matrix.row[1][1] + x * matrix.row[0][1] + z * matrix.row[2][1];
    rotated.z = y * matrix.row[1][2] + x * matrix.row[0][2] + z * matrix.row[2][2];

    // Only the three coordinate lanes are stored. The fourth lane is padding.
    const __m128 translated = _mm_mul_ps(_mm_load_ps(&rotated.x), _mm_load1_ps(&inverseScale));
    inverse->translation.x = translated.m128_f32[0];
    inverse->translation.y = translated.m128_f32[1];
    inverse->translation.z = translated.m128_f32[2];
}
}   // namespace f4m_1402bf370

// @f4 0x1402bf470
namespace f4m_1402bf470 {
namespace DirectX {
void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern "C" const __m128 DAT_142c5aec0;
extern "C" const __m128 DAT_142c6ae70;

struct XMMATRIX3_ { __m128 r[3]; };
struct XMMATRIX_ { __m128 r[4]; };
extern "C" const __m128 DAT_142c5aee0;

inline XMMATRIX_ XMMatrixRotationY_(float Angle)
{
    float fSinAngle;
    float fCosAngle;
    DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
    XMMATRIX_ M;
    M.r[2] = vSin;
    M.r[1] = DAT_142c5aec0;
    vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
    vSin = _mm_mul_ps(vSin, DAT_142c6ae70);
    M.r[0] = vSin;
    M.r[3] = DAT_142c5aee0;
    return M;
}

class NiPoint4 {
public:
    __m128 m_kVector;
};

class NiMatrix3 {
public:
    void MakeYRotation(float fAngle);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x1402bf470
void NiMatrix3::MakeYRotation(float fAngle)
{
    XMMATRIX_ kRot = XMMatrixRotationY_(-fAngle);
    *(XMMATRIX3_*)this = *(XMMATRIX3_*)&kRot;
}
}   // namespace f4m_1402bf470

// @f4 0x1402bf4e0
namespace f4m_1402bf4e0 {
// FUN_1402bf4e0: copies count items from one block to another, from and to the given indices, in both of the block's
// parallel arrays of seven 8-byte items. The block is a private stand-in; the item type is known only by its width.

struct ItemBlock
{
    uint64_t first[7];
    uint64_t second[7];
};

void FUN_1402bf4e0(ItemBlock* target, uint32_t targetIndex, const ItemBlock* source, uint32_t sourceIndex,
                   uint32_t count)
{
    if (count)
    {
        size_t size = count * sizeof(uint64_t);
        memcpy_s(&target->first[targetIndex], size, &source->first[sourceIndex], size);
        memcpy_s(&target->second[targetIndex], size, &source->second[sourceIndex], size);
    }
}
}   // namespace f4m_1402bf4e0

// @f4 0x1402bf560
namespace f4m_1402bf560 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void FUN_1402bf560(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_1402bf560

// @f4 0x1402bf5e0
namespace f4m_1402bf5e0 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_1402bf5e0(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1402bf5e0

// @f4 0x1402bf630
namespace f4m_1402bf630 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_1402bf630(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1402bf630

// @f4 0x1402bf680
namespace f4m_1402bf680 {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing1402bf680 {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_1402bf680(LockFreePointerRing1402bf680* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_1402bf680

// @f4 0x1402bf730
namespace f4m_1402bf730 {
void FUN_1402bf730()
{
}
}   // namespace f4m_1402bf730

// @f4 0x1402bf740
namespace f4m_1402bf740 {
void* FUN_1402bf740(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1402bf740

// @f4 0x1402bf750
namespace f4m_1402bf750 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402bf750(Obj* self) { return (Obj*)((char*)self + 0x380); }
}   // namespace f4m_1402bf750

// @f4 0x1402bf760
namespace f4m_1402bf760 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402bf760(Obj* self) { return (Obj*)((char*)self + 0x700); }
}   // namespace f4m_1402bf760

// @f4 0x1402bf770
namespace f4m_1402bf770 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402bf770(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_1402bf770

// @f4 0x1402bf780
namespace f4m_1402bf780 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402bf780(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_1402bf780

// @f4 0x1402bf790
namespace f4m_1402bf790 {
void* FUN_1402bf790(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1402bf790

// @f4 0x1402bf7a0
namespace f4m_1402bf7a0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402bf7a0(Obj* self) { return (Obj*)((char*)self + 0x380); }
}   // namespace f4m_1402bf7a0

// @f4 0x1402bf7b0
namespace f4m_1402bf7b0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402bf7b0(Obj* self) { return (Obj*)((char*)self + 0x700); }
}   // namespace f4m_1402bf7b0

// @f4 0x1402bf7c0
namespace f4m_1402bf7c0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402bf7c0(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_1402bf7c0

// @f4 0x1402bf7d0
namespace f4m_1402bf7d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bf7d0 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_1402bf7d0(Owner_1402bf7d0* p) { return p->value; }
}   // namespace f4m_1402bf7d0

// @f4 0x1402bf7e0
namespace f4m_1402bf7e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1402bf7e0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1402bf7e0

// @f4 0x1402bf7f0
namespace f4m_1402bf7f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bf7f0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402bf7f0(Owner_1402bf7f0* p) { return p->value; }
}   // namespace f4m_1402bf7f0

// @f4 0x1402bf800
namespace f4m_1402bf800 {
struct Obj {
    char m_pad_0x0[0x8240];
    void* m_value;
};

void* FUN_1402bf800(Obj* self) { return self->m_value; }
}   // namespace f4m_1402bf800

// @f4 0x1402bf810
namespace f4m_1402bf810 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1402bf8c0(void*);

void FUN_1402bf810(Object* apArg1)
{
    FUN_1402bf8c0(&apArg1->m8);
}
}   // namespace f4m_1402bf810

// @f4 0x1402bf820
namespace f4m_1402bf820 {
class BSFixedString {
public:
    const char* QString() const;
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const void* entry;
};
struct BSTObjectArenaScrapAlloc;

namespace BSDismember {
struct BoneMapEntry;
}

template <class Object, class Allocator, unsigned int BlockSize>
class BSTObjectArena {
    struct Block;
    Block* blocks;
    Object* freeList;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, unsigned int Flags>
class BSTBTreePolicy {
public:
    bool QContainsKeyImpl(const Key& key) const {
        if (root) {
            NoOpFunctor visit;
            return Search(root, key, visit);
        }
        return false;
    }

private:
    struct Node {
        Key keys[6];
        Node* children[7];
        unsigned int size;
    };

    struct NoOpFunctor {
        void operator()(const Node&, unsigned int) const {}
    };

    template <class Visitor>
    static bool Search(const Node* node, const Key& key, Visitor& visit) {
        do {
            const unsigned int size = node->size;
            unsigned int first = 0;
            unsigned int last = size;
            if (size) {
                do {
                    const unsigned int middle = (first + last) / 2;
                    if (key.QString() <= node->keys[middle].QString()) {
                        last = middle;
                    } else {
                        first = middle + 1;
                    }
                } while (first < last);
                if (last < size && node->keys[last] == key) {
                    visit(*node, last);
                    return true;
                }
            }
            node = node->children[last];
        } while (node);
        return false;
    }

    BSTObjectArena<Node, Allocator, BlockSize> arena;
    Node* root;
};

template <class Key, class Value, class Policy>
struct BSTHashMapTraits {
    typedef Key KeyType;
    typedef Policy PolicyType;
};

template <class Traits>
class BSTHashMapBase : public Traits::PolicyType {
public:
    bool QContainsKey(const typename Traits::KeyType& key) const;
};

typedef BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry,
                       BSTObjectArenaScrapAlloc, 128, 0> BoneMapPolicy;
typedef BSTHashMapTraits<BSFixedString, unsigned int, BoneMapPolicy> BoneMapTraits;

// src: PC_PDB_2019 0x1402bf820
template <>
bool BSTHashMapBase<BoneMapTraits>::QContainsKey(const BSFixedString& key) const {
    return QContainsKeyImpl(key);
}
}   // namespace f4m_1402bf820

// @f4 0x1402bf840
namespace f4m_1402bf840 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_1402bf840(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1402bf840

// @f4 0x1402bf8c0
namespace f4m_1402bf8c0 {
struct HashEntry_1402bf8c0
{
    uint32_t key;                     // 0x00
    char pad04[0xc];
    HashEntry_1402bf8c0* next;        // 0x10: null when the slot is empty
};

struct HashTable_1402bf8c0
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry_1402bf8c0* sentinel;    // 0x10: end of a chain
    char pad18[0x8];
    HashEntry_1402bf8c0* entries;     // 0x20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_1402bf8c0* Find_1402bf8c0(HashTable_1402bf8c0* table, HashEntry_1402bf8c0* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_1402bf8c0* result = 0;
    if (entries)
    {
        HashEntry_1402bf8c0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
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

// True when the table holds an entry for the key.
bool FUN_1402bf8c0(HashTable_1402bf8c0* table, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry_1402bf8c0* entry = Find_1402bf8c0(table, table->entries, hash, key);
    return entry ? true : false;
}
}   // namespace f4m_1402bf8c0

// @f4 0x1402bfb90
namespace f4m_1402bfb90 {
struct Object {
    uint8_t unknown000[8];
    void* target;
};

void FUN_141b115a0(void* object, uint8_t flag, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth);

void FUN_1402bfb90(Object* object, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth)
{
    FUN_141b115a0(object->target, 0x10, first, second, third, fourth, fifth);
}
}   // namespace f4m_1402bfb90

// @f4 0x1402bfbc0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402bfbc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_1402c0270(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_1402bfbc0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_1402c0270(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402bfbc0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402bfcd0
namespace f4m_1402bfcd0 {
// Drops a reference to a counted object (count at +0): when only it and its own self-reference (+0x98 == this)
// remain, the self-reference is broken first (FUN_140fbfd40 on +0x20); the last release destroys it
// (FUN_140fdfa90) and frees it to the MemoryManager. Real names unknown.

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void FUN_141b0f450(MemoryManager* singleton, int* state);

struct SelfLink1402bfcd0
{
    void FUN_140fbfd40() throw();
};

struct Counted1402bfcd0
{
    ~Counted1402bfcd0() { FUN_140fdfa90(); }
    void FUN_140fdfa90() throw();

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, false);
    }

    long refCount;                 // 00
    char unk04[0x20 - 0x04];
    SelfLink1402bfcd0 selfLink;    // 20
    char unk21[0x98 - 0x21];
    Counted1402bfcd0* self;        // 98
};

void Release1402bfcd0(Counted1402bfcd0* object)
{
    if (object) {
        if (object->refCount == 2 && object->self == object)
            object->selfLink.FUN_140fbfd40();
        if (_InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
}
}   // namespace f4m_1402bfcd0

// @f4 0x1402bfd60
namespace f4m_1402bfd60 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern "C" void FUN_1402b80d0(void* table, void* buckets, uint32_t hash, const uint32_t* key, uint64_t& value);

// The counted table sits at 0x08 of the owner; its bucket block is at table+0x20.  src: reasoned name
struct InnerTable {
    char pad00[0x20];
    void* buckets;  // 0x20
};

// The owner of the counted table.  src: reasoned name
struct TableOwner {
    char pad00[8];
    InnerTable table;  // 0x08
};

// Inserts the value under the key's hash.  src: reasoned name
void TableOwner_Insert(TableOwner* self, const uint32_t* key, uint64_t value)
{
    InnerTable* table = &self->table;

    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    uint64_t entry = value;
    FUN_1402b80d0(table, table->buckets, hash, key, entry);
}
}   // namespace f4m_1402bfd60

// @f4 0x1402bfdc0
namespace f4m_1402bfdc0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_1402b80d0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_1402bfdc0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_1402b80d0(a, b, c, d, &value);
}
}   // namespace f4m_1402bfdc0

// @f4 0x1402bfdf0
namespace f4m_1402bfdf0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern bool FUN_1402b80d0(void* table, void* entries, uint32_t hash, const uint32_t* key, void** value);

bool FUN_1402bfdf0(void* table, const uint32_t* key, void* value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    void* entries = *reinterpret_cast<void**>(static_cast<uint8_t*>(table) + 0x20);
    void* tmp = value;
    return FUN_1402b80d0(table, entries, hash, key, &tmp);
}
}   // namespace f4m_1402bfdf0

// @f4 0x1402bfe50
namespace f4m_1402bfe50 {
extern "C" void FUN_141b137e0(void* q, void* blk);
struct Block {
    char data[0x100];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void FUN_1402bfe50(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        FUN_141b137e0(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_1402bfe50

// @f4 0x1402bfed0
namespace f4m_1402bfed0 {
// Intrusive singly-linked list bookkeeping: takes the head node of the live
// list (link at node+0x380), optionally releases it through the shared heap
// object, otherwise moves it onto the spare list kept in the same header.

struct Node {
    unsigned __int64 unk000;  // +0x000
    unsigned __int64 unk008;  // +0x008
    unsigned __int64 unk010;  // +0x010
    unsigned __int64 unk018;  // +0x018
    unsigned __int64 unk020;  // +0x020
    unsigned __int64 unk028;  // +0x028
    unsigned __int64 unk030;  // +0x030
    unsigned __int64 unk038;  // +0x038
    unsigned __int64 unk040;  // +0x040
    unsigned __int64 unk048;  // +0x048
    unsigned __int64 unk050;  // +0x050
    unsigned __int64 unk058;  // +0x058
    unsigned __int64 unk060;  // +0x060
    unsigned __int64 unk068;  // +0x068
    unsigned __int64 unk070;  // +0x070
    unsigned __int64 unk078;  // +0x078
    unsigned __int64 unk080;  // +0x080
    unsigned __int64 unk088;  // +0x088
    unsigned __int64 unk090;  // +0x090
    unsigned __int64 unk098;  // +0x098
    unsigned __int64 unk0A0;  // +0x0A0
    unsigned __int64 unk0A8;  // +0x0A8
    unsigned __int64 unk0B0;  // +0x0B0
    unsigned __int64 unk0B8;  // +0x0B8
    unsigned __int64 unk0C0;  // +0x0C0
    unsigned __int64 unk0C8;  // +0x0C8
    unsigned __int64 unk0D0;  // +0x0D0
    unsigned __int64 unk0D8;  // +0x0D8
    unsigned __int64 unk0E0;  // +0x0E0
    unsigned __int64 unk0E8;  // +0x0E8
    unsigned __int64 unk0F0;  // +0x0F0
    unsigned __int64 unk0F8;  // +0x0F8
    unsigned __int64 unk100;  // +0x100
    unsigned __int64 unk108;  // +0x108
    unsigned __int64 unk110;  // +0x110
    unsigned __int64 unk118;  // +0x118
    unsigned __int64 unk120;  // +0x120
    unsigned __int64 unk128;  // +0x128
    unsigned __int64 unk130;  // +0x130
    unsigned __int64 unk138;  // +0x138
    unsigned __int64 unk140;  // +0x140
    unsigned __int64 unk148;  // +0x148
    unsigned __int64 unk150;  // +0x150
    unsigned __int64 unk158;  // +0x158
    unsigned __int64 unk160;  // +0x160
    unsigned __int64 unk168;  // +0x168
    unsigned __int64 unk170;  // +0x170
    unsigned __int64 unk178;  // +0x178
    unsigned __int64 unk180;  // +0x180
    unsigned __int64 unk188;  // +0x188
    unsigned __int64 unk190;  // +0x190
    unsigned __int64 unk198;  // +0x198
    unsigned __int64 unk1A0;  // +0x1A0
    unsigned __int64 unk1A8;  // +0x1A8
    unsigned __int64 unk1B0;  // +0x1B0
    unsigned __int64 unk1B8;  // +0x1B8
    unsigned __int64 unk1C0;  // +0x1C0
    unsigned __int64 unk1C8;  // +0x1C8
    unsigned __int64 unk1D0;  // +0x1D0
    unsigned __int64 unk1D8;  // +0x1D8
    unsigned __int64 unk1E0;  // +0x1E0
    unsigned __int64 unk1E8;  // +0x1E8
    unsigned __int64 unk1F0;  // +0x1F0
    unsigned __int64 unk1F8;  // +0x1F8
    unsigned __int64 unk200;  // +0x200
    unsigned __int64 unk208;  // +0x208
    unsigned __int64 unk210;  // +0x210
    unsigned __int64 unk218;  // +0x218
    unsigned __int64 unk220;  // +0x220
    unsigned __int64 unk228;  // +0x228
    unsigned __int64 unk230;  // +0x230
    unsigned __int64 unk238;  // +0x238
    unsigned __int64 unk240;  // +0x240
    unsigned __int64 unk248;  // +0x248
    unsigned __int64 unk250;  // +0x250
    unsigned __int64 unk258;  // +0x258
    unsigned __int64 unk260;  // +0x260
    unsigned __int64 unk268;  // +0x268
    unsigned __int64 unk270;  // +0x270
    unsigned __int64 unk278;  // +0x278
    unsigned __int64 unk280;  // +0x280
    unsigned __int64 unk288;  // +0x288
    unsigned __int64 unk290;  // +0x290
    unsigned __int64 unk298;  // +0x298
    unsigned __int64 unk2A0;  // +0x2A0
    unsigned __int64 unk2A8;  // +0x2A8
    unsigned __int64 unk2B0;  // +0x2B0
    unsigned __int64 unk2B8;  // +0x2B8
    unsigned __int64 unk2C0;  // +0x2C0
    unsigned __int64 unk2C8;  // +0x2C8
    unsigned __int64 unk2D0;  // +0x2D0
    unsigned __int64 unk2D8;  // +0x2D8
    unsigned __int64 unk2E0;  // +0x2E0
    unsigned __int64 unk2E8;  // +0x2E8
    unsigned __int64 unk2F0;  // +0x2F0
    unsigned __int64 unk2F8;  // +0x2F8
    unsigned __int64 unk300;  // +0x300
    unsigned __int64 unk308;  // +0x308
    unsigned __int64 unk310;  // +0x310
    unsigned __int64 unk318;  // +0x318
    unsigned __int64 unk320;  // +0x320
    unsigned __int64 unk328;  // +0x328
    unsigned __int64 unk330;  // +0x330
    unsigned __int64 unk338;  // +0x338
    unsigned __int64 unk340;  // +0x340
    unsigned __int64 unk348;  // +0x348
    unsigned __int64 unk350;  // +0x350
    unsigned __int64 unk358;  // +0x358
    unsigned __int64 unk360;  // +0x360
    unsigned __int64 unk368;  // +0x368
    unsigned __int64 unk370;  // +0x370
    unsigned __int64 unk378;  // +0x378
    Node* next;                // +0x380
};

struct List {
    Node* head;                // +0x00
    List* self;                // +0x08
    Node* end;                 // +0x10
    Node* spare;               // +0x18
    Node* unk20;               // +0x20
    Node* unk28;               // +0x28
};

void FUN_141b137e0(List* list, Node* node);

void FUN_1402bfed0(List* list, bool release)
{
    Node* node = list->head;
    Node* next = node->next;
    if (node == list->end) {
        list->self = list;
        list->unk20 = 0;
        list->unk28 = 0;
        list->end = 0;
    } else {
        list->unk28 = next;
    }
    if (release) {
        FUN_141b137e0(list, node);
        list->head = next;
        return;
    }
    node->next = list->spare;
    Node* old = list->head;
    list->head = next;
    list->spare = old;
}
}   // namespace f4m_1402bfed0

// @f4 0x1402bff50
namespace f4m_1402bff50 {
extern "C" void FUN_141b137e0(void* q, void* blk);
struct Block {
    char data[0x80];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void FUN_1402bff50(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        FUN_141b137e0(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_1402bff50

// @f4 0x1402bffd0
namespace f4m_1402bffd0 {
extern "C" uint8_t* FUN_141b13790(void* alloc, uint32_t sz);

void* FUN_1402bffd0(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 0x100) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 0x100);
        } else {
            blk = FUN_141b13790(pool, 0x108);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 0x100) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 0x100;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 0x10;
    return res;
}
}   // namespace f4m_1402bffd0
