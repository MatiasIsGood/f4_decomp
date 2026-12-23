// src/f4staging/f4blk_1427b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x1427b5070
namespace f4m_1427b5070 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1427b5070(bool enable);
};

void NiCamera::FUN_1427b5070(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1427b5070

// @f4 0x1427b50a0
namespace f4m_1427b50a0 {
// FUN_1427b50a0: empties a heap array: when it has a buffer, destroys its elements (FUN_1427b5400 over the whole
// range), gives the buffer back when asked, and sets the size to 0. The array uses include/ BSTArray.h; the owning
// struct is a private stand-in in own words.

struct ElementArray
{
    void FUN_1427b50a0(bool release);
    void FUN_1427b5400(uint32_t first, uint32_t count);   // destroys a range of elements

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ElementArray::FUN_1427b50a0(bool release)
{
    if (allocator.data)
    {
        FUN_1427b5400(0, base.size);
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1427b50a0

// @f4 0x1427b50e0
namespace f4m_1427b50e0 {
struct RefBase_1427b50e0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1427b50e0 {
    RefBase_1427b50e0* obj;
};
struct Elem16_1427b50e0 {
    RefBase_1427b50e0* obj;
    uint64_t unk08;
};

struct ScrapArr_1427b50e0 {
    Elem16_1427b50e0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1427b50e0(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1427b50e0::FUN_1427b50e0(bool freeMem) {
    Elem16_1427b50e0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1427b50e0

// @f4 0x1427b5160
namespace f4m_1427b5160 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1427b5160(bool enable);
};

void NiCamera::FUN_1427b5160(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1427b5160

// @f4 0x1427b51e0
namespace f4m_1427b51e0 {
class Bits_1427b51e0
{
public:
    void FUN_1427b51e0(const Bits_1427b51e0* other);

    char pad00[0x19200];
    uint32_t* words;            // 0x19200
    void* tree;                 // 0x19208
    uint32_t count;             // 0x19210
    uint32_t pad19214;
    int numBits;                // 0x19218
};

void FUN_1428abff0(void* dst, void* src) throw();

void Bits_1427b51e0::FUN_1427b51e0(const Bits_1427b51e0* other)
{
    FUN_1428abff0(tree, other->tree);
    uint32_t* dst = words;
    const uint32_t* src = other->words;
    for (int i = 0; i < (numBits + 31) / 32; ++i)
        dst[i] |= src[i];
    if (other->count)
        count = other->count;
}
}   // namespace f4m_1427b51e0

// @f4 0x1427b52d0
namespace f4m_1427b52d0 {
struct MatrixRow
{
    float x;
    float y;
    float z;
    float w;
};

struct SourceTransform
{
    MatrixRow rows[3];
    NiPoint3 position;
};

struct TargetTransform
{
    MatrixRow rows[3];
    MatrixRow position;
};

// Copies a transform into a 4x4 form with rows 0 and 2 exchanged; rows get w = 0, the position w = 1.
void FUN_1427b52d0(const SourceTransform* source, TargetTransform* target)
{
    float x0 = source->rows[0].x;
    float y0 = source->rows[0].y;
    float z0 = source->rows[0].z;
    float x1 = source->rows[1].x;
    float y1 = source->rows[1].y;
    float z1 = source->rows[1].z;
    float x2 = source->rows[2].x;
    float y2 = source->rows[2].y;
    float z2 = source->rows[2].z;
    target->rows[0].w = 0.0f;
    target->rows[1].w = 0.0f;
    target->rows[2].w = 0.0f;
    target->rows[0].x = x2;
    target->rows[0].y = y2;
    target->rows[0].z = z2;
    target->rows[1].x = x1;
    target->rows[1].y = y1;
    target->rows[1].z = z1;
    target->rows[2].x = x0;
    target->rows[2].y = y0;
    target->rows[2].z = z0;
    target->position.x = source->position.x;
    target->position.y = source->position.y;
    target->position.z = source->position.z;
    target->position.w = 1.0f;

}
}   // namespace f4m_1427b52d0

// @f4 0x1427b5390
namespace f4m_1427b5390 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1427b5390(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1427b5390

// @f4 0x1427b5400
namespace f4m_1427b5400 {
class MemoryManager {
public:
    void Deallocate(void*, bool);
    static MemoryManager& GetSingleton();
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence);

inline MemoryManager& MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace Umbra { class Tome; }
namespace BSPrecomputedVisibility {
class CellVisibilityData {
public:
    long refCount;
    Umbra::Tome* tome;
    ~CellVisibilityData() {
        if (tome) {
            MemoryManager::GetSingleton().Deallocate(tome, true);
            tome = 0;
        }
    }
    static void operator delete(void* p) {
        MemoryManager::GetSingleton().Deallocate(p, false);
    }
};
struct CellVisibilityDataRecord {
    CellVisibilityData* visibilityData;
    unsigned cellID;
    ~CellVisibilityDataRecord() {
        CellVisibilityData* old = visibilityData;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1427b5400
void BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef BSPrecomputedVisibility::CellVisibilityDataRecord Record;
    Record* next = static_cast<Record*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~Record();
}
}   // namespace f4m_1427b5400

// @f4 0x1427b54d0
namespace f4m_1427b54d0 {
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,
// BSTArrayHeapAllocator>::DestructItems  // src: PDB 1.10.155
// Releases the intrusive reference held by each pending dynamic-object update.

// Object referenced by a pending update: vtable, intrusive reference count, then payload.  // src: PDB 1.10.155
struct PendingObject  // src: PDB 1.10.155
{
    virtual void firstVirtual();
    virtual void ReleaseRef();
    volatile long m_uiRefCount;  // src: PDB 1.10.155
};

void FUN_1427b54d0(BSTArrayHeapAllocator* pArray, unsigned int aiStartIndex, unsigned int aiCount)
{
    // One pending update is 16 bytes: an intrusive object pointer and a removal flag.  // src: PDB 1.10.155
    PendingObject** pUpdate = reinterpret_cast<PendingObject**>((char*)pArray->data + (size_t)aiStartIndex * 16);
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            PendingObject* pObject = *pUpdate;
            if (pObject != nullptr && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
                pObject->ReleaseRef();
            pUpdate += 2;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1427b54d0

// @f4 0x1427b55c0
namespace f4m_1427b55c0 {
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _1427b55c0_Entry {
    uint64_t val;
    _1427b55c0_Entry* next;
};

struct _1427b55c0_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _1427b55c0_Entry* sentinel;
    uint64_t f18;
    _1427b55c0_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_1427b55c0(const uint64_t* key, uint64_t* out);
};

bool _1427b55c0_Table::Find_1427b55c0(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    FUN_141b10830(&h, *key, 0);
    _1427b55c0_Entry* found = 0;
    if (entries) {
        _1427b55c0_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_1427b55c0

// @f4 0x1427b5650
namespace f4m_1427b5650 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_1427b5650 { uint64_t key; ScatterEntry_1427b5650* next; };

struct ScatterTable_1427b5650 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1427b5650* sentinel;
    uint8_t pad18[8];
    ScatterEntry_1427b5650* entries;

    __forceinline ScatterEntry_1427b5650* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_1427b5650* result = 0;
        if (entries) {
            ScatterEntry_1427b5650* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1427b5650 {
    uint8_t pad0[0x8];
    ScatterTable_1427b5650 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_1427b5650(Owner_1427b5650* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_1427b5650

// @f4 0x1427b56f0
namespace f4m_1427b56f0 {
struct HashEntry_1427b56f0
{
    uint64_t value;     // 00
    HashEntry_1427b56f0* next;    // 08
};

struct HashTable_1427b56f0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1427b56f0* FUN_1427b56f0(HashTable_1427b56f0* table, HashEntry_1427b56f0* entries)
{
    HashEntry_1427b56f0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1427b56f0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1427b56f0

// @f4 0x1427b5740
namespace f4m_1427b5740 {
// Keeps the low 24 bits and sets the top seven.
uint32_t FUN_1427b5740(uint32_t value)
{
    return (value & 0xFFFFFF) | 0xFE000000;
}
}   // namespace f4m_1427b5740

// @f4 0x1427b5750
namespace f4m_1427b5750 {
// FUN_1427b5750: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1427b5750 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1427b5750(const Entry_1427b5750* a_it, const Entry_1427b5750* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1427b5750* FUN_1427b5750(Entry_1427b5750* a_begin, Entry_1427b5750* a_end)
{
    while (IsEmpty_1427b5750(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1427b5750

// @f4 0x1427b5770
namespace f4m_1427b5770 {
// Answers the block's secondary link.
void* FUN_1427b5770(void** block)
{
    return block[1];
}
}   // namespace f4m_1427b5770

// @f4 0x1427b5780
namespace f4m_1427b5780 {
extern "C" uint64_t FUN_1427b5780(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1427b5780

// @f4 0x1427b57a0
namespace f4m_1427b57a0 {
extern "C" uint64_t FUN_1427b57a0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1427b57a0

// @f4 0x1427b57c0
namespace f4m_1427b57c0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1427b57c0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1427b57c0

// @f4 0x1427b57d0
namespace f4m_1427b57d0 {
extern unsigned char DAT_14671ec50[];
extern void* DAT_1458d0aa8;
void* FUN_1427ad730(void*);

void FUN_1427b57d0()
{
    if (DAT_1458d0aa8 == 0)
    {
        DAT_1458d0aa8 = FUN_1427ad730(DAT_14671ec50);
    }
}
}   // namespace f4m_1427b57d0

// @f4 0x1427b5800
namespace f4m_1427b5800 {
extern unsigned char DAT_14671ec50[];
extern void* DAT_1458d0aa8;
void* FUN_1427ad730(void*);

void FUN_1427b5800()
{
    if (DAT_1458d0aa8 == 0)
    {
        DAT_1458d0aa8 = FUN_1427ad730(DAT_14671ec50);
    }
}
}   // namespace f4m_1427b5800

// @f4 0x1427b5830
namespace f4m_1427b5830 {
// FUN_1427b5830: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 12-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1427b5830 {
    void FUN_1427b5830(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1427b5830::FUN_1427b5830(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 12);
}
}   // namespace f4m_1427b5830

// @f4 0x1427b5890
namespace f4m_1427b5890 {
extern void* DAT_1458d0aa8;
void FUN_1427adbf0(void*);

void FUN_1427b5890()
{
    if (DAT_1458d0aa8 != 0)
    {
        FUN_1427adbf0(DAT_1458d0aa8);
        DAT_1458d0aa8 = 0;
    }
}
}   // namespace f4m_1427b5890

// @f4 0x1427b58c0
namespace f4m_1427b58c0 {
extern void* DAT_1458d0aa8;
void FUN_1427adbf0(void*);

void FUN_1427b58c0()
{
    if (DAT_1458d0aa8 != 0)
    {
        FUN_1427adbf0(DAT_1458d0aa8);
        DAT_1458d0aa8 = 0;
    }
}
}   // namespace f4m_1427b58c0

// @f4 0x1427b58f0
namespace f4m_1427b58f0 {
struct BSPrecomputedVisibility_CellVisibilityDataRecord;  // BSPrecomputedVisibility::CellVisibilityDataRecord

// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>
struct BSPrecomputedVisibility_CellVisibilityDataRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPrecomputedVisibility_CellVisibilityDataRecordArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord) */);
}
}   // namespace f4m_1427b58f0

// @f4 0x1427b5920
namespace f4m_1427b5920 {
// Does nothing (an empty override or callback).
void FUN_1427b5920()
{
}
}   // namespace f4m_1427b5920

// @f4 0x1427b5930
namespace f4m_1427b5930 {
struct Obj { char m_pad[1]; };
Obj* FUN_1427b5930(Obj* self) { return (Obj*)((char*)self + 0x2000); }
}   // namespace f4m_1427b5930

// @f4 0x1427b5940
namespace f4m_1427b5940 {
extern "C" int FUN_1428aed00(void* self);
extern "C" void FUN_1428b88b0(void* self, int count);
extern "C" void* FUN_1428aeb10(void* self);

struct Cls_1427b5940 {
    uint8_t unk00[0x19200];
    uint32_t* unk_19200;
    uint8_t unk_19208[0x10];
    int unk_19218;
};

extern "C" void FUN_1427b5940(Cls_1427b5940* self, void* other)
{
    uint32_t* bits = self->unk_19200;
    int i = 0;
    if (self->unk_19218 > 0) {
        do {
            int64_t word = (int64_t)i >> 5;
            uint32_t mask = 1U << (i & 0x1f);
            if (bits[word] & mask) {
                int n = FUN_1428aed00(other);
                FUN_1428b88b0(other, n + 1);
                int m = FUN_1428aed00(other);
                int64_t off = (int64_t)m * 4 - 4;
                uint8_t* arr = static_cast<uint8_t*>(FUN_1428aeb10(other));
                *reinterpret_cast<int*>(arr + off) = i;
            }
            ++i;
        } while (i < self->unk_19218);
    }
}
}   // namespace f4m_1427b5940

// @f4 0x1427b5a90
namespace f4m_1427b5a90 {
extern void* DAT_14671ec40;
extern uint8_t DAT_14671ec30;
extern uint8_t DAT_14671ec31;
extern float DAT_14671ec34;
extern float DAT_1438c41b8;
extern float DAT_1438c4178;

void FUN_1428b85f0(void* self, void* arg);
void FUN_1428a8930(void* state);
void FUN_1428b86e0(void* state, void* value);
void FUN_1428b8760(void* state, void* value);
int FUN_1428b5430(void* self, int mode, void* state, void* block, float a, float b, void* c, uint32_t d, int e, int f);

int FUN_1427b5a90(uint8_t* self)
{
    uint8_t state[0x80];
    if (DAT_14671ec40) {
        FUN_1428b85f0(self, DAT_14671ec40);
    }
    FUN_1428a8930(state);
    FUN_1428b86e0(state, *(void**)(self + 0x19208));
    FUN_1428b8760(state, *(void**)(self + 0x19200));
    int mode = DAT_14671ec30 ? 2 : 0;
    float a = DAT_14671ec31 ? DAT_1438c41b8 : DAT_14671ec34;
    int result = FUN_1428b5430(self, mode, state, self + 0x19000, a, DAT_1438c4178, 0, *(uint32_t*)(self + 0x19214), 4, 0);
    *(int*)(self + 0x19210) = result;
    return result;
}
}   // namespace f4m_1427b5a90

// @f4 0x1427b5b60
namespace f4m_1427b5b60 {
extern "C" void FUN_1428b5920(void* self, void* a2, void* a3, uint32_t a4, uint32_t a5, uint32_t a6, uint64_t a7);

extern "C" void FUN_1427b5b60(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 0x19034);
    void* q = *reinterpret_cast<void**>(p + 0x19000);
    FUN_1428b5920(self, q, p + 0x19008, 0, v, 5, 0);
}
}   // namespace f4m_1427b5b60

// @f4 0x1427b5ba0
namespace f4m_1427b5ba0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_1427b5ba0
{
    unsigned __int64 key;
    Entry_FUN_1427b5ba0* next;
};

struct Table_FUN_1427b5ba0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1427b5ba0* entries;
};

void FUN_1427b5f40(Table_FUN_1427b5ba0* table, Entry_FUN_1427b5ba0* entries, unsigned int hash, Entry_FUN_1427b5ba0* source);

void FUN_1427b5ba0(Table_FUN_1427b5ba0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1427b5ba0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1427b5ba0* entries = (Entry_FUN_1427b5ba0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1427b5ba0), 0, false);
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
        Entry_FUN_1427b5ba0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_1427b5f40(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1427b5ba0

// @f4 0x1427b5cb0
namespace f4m_1427b5cb0 {
class MemoryManager;

struct ReferencedResourceStorag1427b5cb0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1427ad340(ReferencedResourceStorag1427b5cb0* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1427b5cb0(ReferencedResourceStorag1427b5cb0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_1427ad340(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1427b5cb0

// @f4 0x1427b5d20
namespace f4m_1427b5d20 {
struct FUN_1427b5d20_Array {
    void* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

void FUN_1427b5400(FUN_1427b5d20_Array* array, uint32_t index, uint32_t count);

// Destroys and removes a range of 16-byte elements, shifting the tail down.
void FUN_1427b5d20(FUN_1427b5d20_Array* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        if (array->data) {
            FUN_1427b5400(array, 0, array->base.size);
            array->base.size = 0;
        }
    } else {
        FUN_1427b5400(array, index, count);
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 0x10);
        array->base.size -= count;
    }
}
}   // namespace f4m_1427b5d20

// @f4 0x1427b5db0
namespace f4m_1427b5db0 {
uintptr_t FUN_1427b1200(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1427b5db0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1427b1200(self, a, b, c, scratch);
}
}   // namespace f4m_1427b5db0

// @f4 0x1427b5dd0
namespace f4m_1427b5dd0 {
struct UnkTable_1427b5dd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1427b5dd0
{
    uint64_t unk00;
    UnkTable_1427b5dd0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1427b1200(UnkTable_1427b5dd0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1427b5dd0(UnkOwner_1427b5dd0* owner, uint64_t* key)
{
    UnkTable_1427b5dd0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1427b1200(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1427b5dd0

// @f4 0x1427b5e20
namespace f4m_1427b5e20 {
// The owning hash table; its entry block hangs off the object.  src: reasoned name
struct HashTableOwner {
    uint8_t unknown00[0x20];
    void* entries;   // 0x20
};

// The tag the removal helper takes but does not use.  src: reasoned name
struct RemoveTag {
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_1427b1200(HashTableOwner* owner, void* entries, uint32_t hash, const uint64_t* key, const RemoveTag& tag);

// Hashes the key and erases its entry.  src: reasoned name
void eraseEntry(HashTableOwner* owner, const uint64_t* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    RemoveTag tag;
    FUN_1427b1200(owner, owner->entries, hash, key, tag);
}
}   // namespace f4m_1427b5e20

// @f4 0x1427b5e70
namespace f4m_1427b5e70 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x2000];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_1427b5e70(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x2000) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x2008);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace f4m_1427b5e70

// @f4 0x1427b5f00
namespace f4m_1427b5f00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1427b5f00(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1427b5f00(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1427b5f00

// @f4 0x1427b5f40
namespace f4m_1427b5f40 {
struct SetEntry
{
    uint64_t key;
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
bool FUN_1427b5f40(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_1427b5f40
