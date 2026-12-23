// src/f4staging/f4blk_140120000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140129050
namespace f4m_140129050 {
extern int DAT_1438cce04;
uint8_t * FUN_14008acc0(uint8_t *, uint8_t *);

inline uint8_t * acc_0x18_0(uint8_t *r) { return *(uint8_t * *)(r + 0x18); }

uint8_t * FUN_140129050(uint8_t *self, uint8_t *a1, uint8_t *a2)
{
    int v1;
    uint8_t *v2;
    int64_t v3;
    uint64_t home_8;

    v3 = *(int64_t *)(a2 + 8);
    do {
        if (v3 == 0) break;
        v2 = FUN_14008acc0(acc_0x18_0((uint8_t *)(v3)),(uint8_t *)(&home_8));
        v1 = *(int *)v2;
        *(int *)(self + 0xc) = v1;
        v3 = *(int64_t *)(v3 + 0x10);
    } while (v1 == DAT_1438cce04);
    *(uint32_t *)a1 = *(uint32_t *)(self + 0xc);
    return a1;
}
}   // namespace f4m_140129050

// @f4 0x140129120
namespace f4m_140129120 {
extern "C" {
    
    int32_t FUN_141b47b00();
}














void FUN_140129120(int32_t* out_val) {
    int32_t result = FUN_141b47b00();
    
    
    out_val[0] &= 0x80000000;
    
    
    out_val[0] |= result;
}
}   // namespace f4m_140129120

// @f4 0x140129140
namespace f4m_140129140 {
struct Localm18;
struct Arg1;

struct Localm18
{
	unsigned int u0;
	char pad04[0xc];
};

struct Arg1
{
	unsigned __int64 u0;
};

void FUN_141b46f50(void*, unsigned __int64, unsigned int, unsigned int, unsigned char, unsigned __int64, unsigned char);
unsigned int FUN_141b47b00(void*, Arg1*);
void FUN_141b46fa0(void*);

unsigned int FUN_140129140(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Localm18 kLocalm18;
	FUN_141b46f50(&kLocalm18, auiArg0, 0, 0, 0, 0, 0);
	unsigned int v3;
	if (!(kLocalm18.u0 & 0x3fffffff))
	{
	unsigned int r1 = FUN_141b47b00(&kLocalm18, apArg1);
	unsigned int v0 = (unsigned int)r1;
	unsigned int v1 = (kLocalm18.u0 & 0x80000000) | v0;
	kLocalm18.u0 = v1;
	v3 = v0;
	}
	else
	{
	unsigned int v2 = kLocalm18.u0 & 0x3fffffff;
	apArg1->u0 = 0;
	v3 = v2;
	}
	FUN_141b46fa0(&kLocalm18);
	return v3;
}
}   // namespace f4m_140129140

// @f4 0x140129210
namespace f4m_140129210 {
struct NEW_REFR_DATA;
class TESObjectREFR;

// src: RTTI and CommonLibF4, NEW_REFR_DATA::HandlePre3D, slot 0.
extern "C" void FUN_140129210(NEW_REFR_DATA*, TESObjectREFR*)
{
}
}   // namespace f4m_140129210

// @f4 0x140129220
namespace f4m_140129220 {
struct Obj {
    char m_pad_0x0[0xf8];
    void* m_value;
};

bool FUN_140129220(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140129220

// @f4 0x140129230
namespace f4m_140129230 {
// Hash table header: capacity is a power of two.
struct HashTableHeader {
    uint32_t pad00;
    uint32_t capacity;   // 04
};

struct HashBucket {
    uint8_t data[0x18];
};

// Returns the bucket a hash falls into: buckets[hash & (capacity - 1)].
HashBucket* FUN_140129230(HashTableHeader* table, HashBucket* buckets, uint32_t hash)
{
    return &buckets[hash & (table->capacity - 1)];
}
}   // namespace f4m_140129230

// @f4 0x140129250
namespace f4m_140129250 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_140129250(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_140129250

// @f4 0x140129270
namespace f4m_140129270 {
extern "C" uint64_t FUN_140129270(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_140129270

// @f4 0x140129290
namespace f4m_140129290 {
extern "C" uint64_t FUN_140129290(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_140129290

// @f4 0x1401292b0
namespace f4m_1401292b0 {
// Hash table header: capacity is a power of two.
struct HashTableHeader {
    uint32_t pad00;
    uint32_t capacity;   // 04
};

struct HashBucket {
    uint8_t data[0x18];
};

// Returns the bucket a hash falls into: buckets[hash & (capacity - 1)].
HashBucket* FUN_1401292b0(HashTableHeader* table, HashBucket* buckets, uint32_t hash)
{
    return &buckets[hash & (table->capacity - 1)];
}
}   // namespace f4m_1401292b0

// @f4 0x1401292d0
namespace f4m_1401292d0 {
extern "C" uint64_t FUN_1401292d0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1401292d0

// @f4 0x1401292f0
namespace f4m_1401292f0 {
// Hash table header: capacity is a power of two.
struct HashTableHeader {
    uint32_t pad00;
    uint32_t capacity;   // 04
};

struct HashBucket {
    uint8_t data[0x18];
};

// Returns the bucket a hash falls into: buckets[hash & (capacity - 1)].
HashBucket* FUN_1401292f0(HashTableHeader* table, HashBucket* buckets, uint32_t hash)
{
    return &buckets[hash & (table->capacity - 1)];
}
}   // namespace f4m_1401292f0

// @f4 0x140129310
namespace f4m_140129310 {
extern "C" uint64_t FUN_140129310(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140129310

// @f4 0x140129330
namespace f4m_140129330 {
// Hash table header: capacity is a power of two.
struct HashTableHeader {
    uint32_t pad00;
    uint32_t capacity;   // 04
};

struct HashBucket {
    uint8_t data[0x18];
};

// Returns the bucket a hash falls into: buckets[hash & (capacity - 1)].
HashBucket* FUN_140129330(HashTableHeader* table, HashBucket* buckets, uint32_t hash)
{
    return &buckets[hash & (table->capacity - 1)];
}
}   // namespace f4m_140129330

// @f4 0x140129350
namespace f4m_140129350 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140129350(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140129350

// @f4 0x140129360
namespace f4m_140129360 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140129360(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140129360

// @f4 0x140129370
namespace f4m_140129370 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140129370(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140129370

// @f4 0x140129380
namespace f4m_140129380 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140129380(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140129380

// @f4 0x140129390
namespace f4m_140129390 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140129390(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140129390

// @f4 0x1401293a0
namespace f4m_1401293a0 {
extern "C" long _InterlockedCompareExchange(long* destination, long exchange, long comparand);

struct RefCounted
{
    uint8_t unknown000[0xc];
    long refCount;
};

long FUN_1401293a0(RefCounted* object)
{
    long value = object->refCount;
    long comparand;
    long newRef;
    long result;
    do
    {
        comparand = value;
        newRef = comparand + 0x1000;
        result = _InterlockedCompareExchange(&object->refCount, newRef, comparand);
        value = result;
    } while (result != comparand);
    return newRef & 0xfffff000;
}
}   // namespace f4m_1401293a0

// @f4 0x140129510
namespace f4m_140129510 {
// Does nothing (an empty override or callback).
void FUN_140129510()
{
}
}   // namespace f4m_140129510

// @f4 0x140129520
namespace f4m_140129520 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ac0;
extern SingletonSource DAT_1458d3310;
Singleton* FUN_140d1d780(SingletonSource* source);

// Creates the global object on first use.
void FUN_140129520()
{
    if (!DAT_1458d0ac0)
        DAT_1458d0ac0 = FUN_140d1d780(&DAT_1458d3310);
}
}   // namespace f4m_140129520

// @f4 0x140129550
namespace f4m_140129550 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ac0;
extern SingletonSource DAT_1458d3310;
Singleton* FUN_140d1d780(SingletonSource* source);

// Creates the global object on first use.
void FUN_140129550()
{
    if (!DAT_1458d0ac0)
        DAT_1458d0ac0 = FUN_140d1d780(&DAT_1458d3310);
}
}   // namespace f4m_140129550

// @f4 0x1401295a0
namespace f4m_1401295a0 {
struct DispatchView1401295a0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView1401295a0* view, uint32_t index, uint32_t width);

void FUN_1401295a0(void* self, uint32_t index)
{
    DispatchView1401295a0 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_1401295a0

// @f4 0x1401295e0
namespace f4m_1401295e0 {
struct DispatchView1401295e0 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void FUN_141b10d50(void* storage, const DispatchView1401295e0* view, uint32_t index, uint32_t width);

void FUN_1401295e0(void* self, uint32_t index)
{
    DispatchView1401295e0 view = { DAT_142c4a948, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_1401295e0

// @f4 0x1401296a0
namespace f4m_1401296a0 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_1401296a0(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_1401296a0

// @f4 0x140129710
namespace f4m_140129710 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140129710(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140129710(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140129710

// @f4 0x1401297b0
namespace f4m_1401297b0 {
struct Pair1401297b0 {
    void* first;
    void* second;
};

// True when both pointers are empty.
bool FUN_1401297b0(Pair1401297b0* pair)
{
    return pair->second == nullptr && pair->first == nullptr;
}
}   // namespace f4m_1401297b0

// @f4 0x1401297d0
namespace f4m_1401297d0 {
struct Self1401297d0 {
    int unk00, unk04, unk08, unk0C;
    int value;
};

// src: reasoned — bool test of an int field at offset 0x10
bool FUN_1401297d0(Self1401297d0* self)
{
    return self->value == 0;
}
}   // namespace f4m_1401297d0

// @f4 0x1401297e0
namespace f4m_1401297e0 {
struct Self1401297e0 {
    long long value;
};

// src: reasoned — bool test of a qword field at offset 0
bool FUN_1401297e0(Self1401297e0* self)
{
    return self->value == 0;
}
}   // namespace f4m_1401297e0

// @f4 0x1401297f0
namespace f4m_1401297f0 {
struct Object_1401297f0
{
    bool FUN_1401297f0() const;

    uint8_t unk00[0x8];
    void* value; // 0x08
};

// Compares the field with zero.
bool Object_1401297f0::FUN_1401297f0() const
{
    return value == NULL;
}
}   // namespace f4m_1401297f0

// @f4 0x140129800
namespace f4m_140129800 {
extern "C" {
    int32_t FUN_140150ef0(void* param);
}

struct FUN_140129800_Param {
    uint8_t unk00[8];
    int32_t targetValue;
    uint8_t unk1c[3];
};

bool FUN_140129800(FUN_140129800_Param* param) {
    int32_t target = param->targetValue;
    int32_t result = FUN_140150ef0(param);
    return (result != target);
}
}   // namespace f4m_140129800

// @f4 0x140129820
namespace f4m_140129820 {
extern uint32_t FUN_140150ef0(void *object);

// src: reasoned test for a changed cached identifier on an optional object.
bool HasChangedObjectIdentifier(void *const *capture) {
  void *object = *capture;
  if (object) {
    uint32_t previous = *reinterpret_cast<const uint32_t *>(
        static_cast<const uint8_t *>(object) + 8);
    return FUN_140150ef0(object) != previous;
  }
  return false;
}
}   // namespace f4m_140129820

// @f4 0x140129850
namespace f4m_140129850 {
// src: PC_PDB_2019 0x140129850 (Shared/FileIO/TESDataHandler.cpp)

class TESFile;

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>: the heap block, then the count)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return ((T*)data)[index]; }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == -1; ++i) {
            if ((*this)[i] == item)
                index = i;
        }
        return index;
    }
};

class TESFileCollection
{
public:
    bool IsInCollection(TESFile* apFile) const;

    BSTArray<TESFile*> FileA;        // 00
    BSTArray<TESFile*> SmallFileA;   // 18
};

bool TESFileCollection::IsInCollection(TESFile* apFile) const
{
    return FileA.GetItemIndex(apFile) != 0xFFFFFFFF || SmallFileA.GetItemIndex(apFile) != 0xFFFFFFFF;
}
}   // namespace f4m_140129850

// @f4 0x1401298e0
namespace f4m_1401298e0 {
struct VersionedEntry;
struct VersionedOwner;
extern uint32_t FUN_140150ef0(VersionedEntry* entry);

bool FUN_1401298e0(const VersionedOwner* owner)
{
    VersionedEntry* entry = *reinterpret_cast<VersionedEntry* const*>(reinterpret_cast<const uint8_t*>(owner) + 8);
    if (entry) {
        uint32_t stored = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(entry) + 8);
        return FUN_140150ef0(entry) != stored;
    }
    return false;
}
}   // namespace f4m_1401298e0

// @f4 0x140129950
namespace f4m_140129950 {
extern void* DAT_1458d0788;
void FUN_140d13a60(void*);

void FUN_140129950()
{
    if (DAT_1458d0788 != 0)
    {
        FUN_140d13a60(DAT_1458d0788);
        DAT_1458d0788 = 0;
    }
}
}   // namespace f4m_140129950

// @f4 0x140129980
namespace f4m_140129980 {
// PlayerRegionState: the singleton object (destroyed through its virtual destructor).
class PlayerRegionState {
public:
    virtual ~PlayerRegionState();
};

extern PlayerRegionState* g_1458d3300;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PlayerRegionState,BSTSingletonSDMOpStaticBuffer>
struct PlayerRegionStateSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PlayerRegionStateSingleton::KillSDM()
{
    if (g_1458d3300) {
        g_1458d3300->~PlayerRegionState();
        g_1458d3300 = nullptr;
    }
}
}   // namespace f4m_140129980

// @f4 0x1401299b0
namespace f4m_1401299b0 {
extern void* DAT_1458d0788;
void FUN_140d13a60(void*);

void FUN_1401299b0()
{
    if (DAT_1458d0788 != 0)
    {
        FUN_140d13a60(DAT_1458d0788);
        DAT_1458d0788 = 0;
    }
}
}   // namespace f4m_1401299b0

// @f4 0x1401299e0
namespace f4m_1401299e0 {
// PlayerRegionState: the singleton object (destroyed through its virtual destructor).
class PlayerRegionState {
public:
    virtual ~PlayerRegionState();
};

extern PlayerRegionState* g_1458d3300;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PlayerRegionState,BSTSingletonSDMOpStaticBuffer<PlayerRegionState>>>
struct PlayerRegionStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PlayerRegionStateSDMBase::KillSDM()
{
    if (g_1458d3300) {
        g_1458d3300->~PlayerRegionState();
        g_1458d3300 = nullptr;
    }
}
}   // namespace f4m_1401299e0

// @f4 0x140129a10
namespace f4m_140129a10 {
class BGSStoryManagerTreeForm;

bool FUN_140129a10(const BGSStoryManagerTreeForm*)
{
    return true;
}
}   // namespace f4m_140129a10

// @f4 0x140129ae0
namespace f4m_140129ae0 {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSHotloadCompletedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSHotloadCompletedEvent*));
}
}   // namespace f4m_140129ae0

// @f4 0x140129b10
namespace f4m_140129b10 {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkTESDataHandlerPostBuildFileListEvent*));
}
}   // namespace f4m_140129b10

// @f4 0x140129b40
namespace f4m_140129b40 {
extern "C" {
    void FUN_141b10d10(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void FUN_140129b40(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    FUN_141b10d10(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_140129b40

// @f4 0x140129b70
namespace f4m_140129b70 {
struct TESFile;  // TESFile

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESFilePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESFile*));
}
}   // namespace f4m_140129b70

// @f4 0x140129ba0
namespace f4m_140129ba0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140129ba0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_140129ba0

// @f4 0x140129be0
namespace f4m_140129be0 {
// Does nothing (an empty override or callback).
void FUN_140129be0()
{
}
}   // namespace f4m_140129be0

// @f4 0x140129bf0
namespace f4m_140129bf0 {
// Does nothing (an empty override or callback).
void FUN_140129bf0()
{
}
}   // namespace f4m_140129bf0

// @f4 0x140129c00
namespace f4m_140129c00 {
// Does nothing (an empty override or callback).
void FUN_140129c00()
{
}
}   // namespace f4m_140129c00

// @f4 0x140129c10
namespace f4m_140129c10 {
// Does nothing (an empty override or callback).
void FUN_140129c10()
{
}
}   // namespace f4m_140129c10

// @f4 0x140129c20
namespace f4m_140129c20 {
// Does nothing (an empty override or callback).
void FUN_140129c20()
{
}
}   // namespace f4m_140129c20

// @f4 0x140129c30
namespace f4m_140129c30 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140129c30Functor {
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
        Unknown140129c30Functor functor;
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

class UnknownEvent140129c30;
class Unknown140129c30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140129c30 {
public:
    virtual ~UnknownSink140129c30();
    virtual int ProcessEvent(const UnknownEvent140129c30* event, Unknown140129c30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140129c30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140129c30*> sinks;
    BSTArray<UnknownSink140129c30*> pendingRegisters;
    BSTArray<UnknownSink140129c30*> pendingUnregisters;
    int8_t notifying;

    void FUN_140129c30(const UnknownEvent140129c30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140129c30::FUN_140129c30(const UnknownEvent140129c30* event)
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
}   // namespace f4m_140129c30

// @f4 0x140129f30
namespace f4m_140129f30 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140129f30Functor {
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
        Unknown140129f30Functor functor;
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

class UnknownEvent140129f30;
class Unknown140129f30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140129f30 {
public:
    virtual ~UnknownSink140129f30();
    virtual int ProcessEvent(const UnknownEvent140129f30* event, Unknown140129f30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140129f30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140129f30*> sinks;
    BSTArray<UnknownSink140129f30*> pendingRegisters;
    BSTArray<UnknownSink140129f30*> pendingUnregisters;
    int8_t notifying;

    void FUN_140129f30(const UnknownEvent140129f30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140129f30::FUN_140129f30(const UnknownEvent140129f30* event)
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
}   // namespace f4m_140129f30
