// src/f4staging/f4blk_140020000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1400240b0
namespace f4m_1400240b0 {
struct MemoryManager;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, int alignment, int flags);
void FUN_141b0f450(MemoryManager* manager, int* initState);
void* FUN_14001f480(void* memory);
extern void* DAT_1458e1030;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_1400240b0() {
    if (DAT_1458e1030 == 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x138, 0, 0);
        if (memory != 0) {
            DAT_1458e1030 = FUN_14001f480(memory);
        } else {
            DAT_1458e1030 = 0;
        }
    }
}
}   // namespace f4m_1400240b0

// @f4 0x140024120
namespace f4m_140024120 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_145edb528;
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, uint32_t, uint32_t, uint32_t);

class INISettingCollection {
public:
    virtual void anchor() {}
    uint8_t f8;
    char pad9[0x107];
    void* f110;
    void* f118;
    void* f120;
};

void FUN_140024120()
{
    if (DAT_145edb528)
        return;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    INISettingCollection* p = (INISettingCollection*)FUN_141b0efd0(&DAT_1438cc980, 0x128, 0, 0);
    if (p) {
        p->f110 = nullptr;
        p->f8 = 0;
        p->f118 = nullptr;
        p->f120 = nullptr;
        p->INISettingCollection::INISettingCollection();
        DAT_145edb528 = p;
    } else {
        DAT_145edb528 = nullptr;
    }
}
}   // namespace f4m_140024120

// @f4 0x1400241b0
namespace f4m_1400241b0 {
void FUN_141b10d50(void*, void*, uint32_t, uint32_t);

void FUN_1400241b0(void* self, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    FUN_141b10d50((char*)self + 0x10, &functor, count, 0x1c);
}
}   // namespace f4m_1400241b0

// @f4 0x140024230
namespace f4m_140024230 {
struct Arr {
    void* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

bool FUN_141b10e10(void*, void*, void*, uint32_t, uint32_t, uint32_t);
void FUN_1424cac90(void*, void*);

bool FUN_140024230(Arr* self, uint32_t index, void* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    bool ok = FUN_141b10e10(&self->base, &functor, self->data, self->capacity, index, 0x48);
    if (ok) {
        void* p = (char*)self->data + (uint64_t)index * 72;
        if (p)
            FUN_1424cac90(p, value);
    }
    return ok;
}
}   // namespace f4m_140024230

// @f4 0x1400242c0
namespace f4m_1400242c0 {
extern "C" uint8_t FUN_140024230(void* p);
uint32_t FUN_1400242c0(void* self)
{
    return (uint32_t)FUN_140024230((char*)self + 0x90);
}
}   // namespace f4m_1400242c0

// @f4 0x1400242e0
namespace f4m_1400242e0 {
extern "C" uint32_t FUN_141b10e10(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    void* items,
    uint32_t capacity,
    uint32_t index,
    uint32_t itemSize);

// src: BSTArrayHeapAllocator insertion wrapper
uint32_t InsertUninitialized72(BSTArrayHeapAllocator* allocator, uint32_t index)
{
    const uint32_t capacity = allocator->capacity;
    void* const items = allocator->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    return FUN_141b10e10(
        reinterpret_cast<BSTArrayBase*>(allocator + 1),
        functor, items, capacity, index, 0x48);
}
}   // namespace f4m_1400242e0

// @f4 0x140024370
namespace f4m_140024370 {
struct ExtraData;
struct ExtraDataRecords
{
    ExtraData* first;
    ExtraData** tailLink;
    const uint8_t* typeBits;
};

struct ExtraDataReadLock
{
    uint32_t ownerThread;
    uint32_t state;
};

struct ExtraDataList
{
    void* dispatch;
    ExtraDataRecords records;
    ExtraDataReadLock lock;
};

void FUN_141b10930(ExtraDataReadLock* lock);
void FUN_141b10bf0(ExtraDataReadLock* lock);
bool FUN_140080710(const ExtraDataRecords* records, uint8_t type);

struct ExtraDataReadScope
{
    ExtraDataReadLock* lock;

    void Enter(ExtraDataReadLock* target)
    {
        lock = target;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct Actor
{
    std::aligned_storage<0x100, 8>::type referenceState;
    ExtraDataList* extraData;
    std::aligned_storage<0x334, 4>::type actorState;
    uint32_t flags;

    bool SkipExtraDataCheck() const { return (flags >> 1) & 1; }
};

bool FUN_140024370(const Actor* actor)
{
    if (!actor->SkipExtraDataCheck())
    {
        ExtraDataList* extraData = actor->extraData;
        ExtraDataReadScope scope;
        scope.Enter(reinterpret_cast<ExtraDataReadLock*>(
            reinterpret_cast<uintptr_t>(extraData) + offsetof(ExtraDataList, lock)));
        const bool present = FUN_140080710(&extraData->records, 0xa9);
        scope.Leave();
        if (present)
            return true;
    }
    return false;
}
}   // namespace f4m_140024370

// @f4 0x1400243e0
namespace f4m_1400243e0 {
struct ActorState
{
    const void* vtable;
    uint32_t movementFlags;
    uint32_t actionFlags;
};

struct Actor
{
    uint8_t actorHeader[0x128];
    ActorState state;
};

bool FUN_140e23070(const ActorState* state, uint16_t mask);
bool FUN_1409cc980(Actor* actor);
bool FUN_140024370(Actor* actor);

bool FUN_1400243e0(Actor* actor)
{
    if ((actor->state.actionFlags & 0x3800) == 0x800 &&
        (!FUN_140e23070(&actor->state, 0x400) || FUN_1409cc980(actor)) &&
        !FUN_140024370(actor))
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1400243e0

// @f4 0x1400244d0
namespace f4m_1400244d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155
// BSSpinLock::Lock
void FUN_1400244d0(BSSpinLock* lock, const char* formal)
{
    unsigned long currentThreadId;

    currentThreadId = GetCurrentThreadId();
    if (lock->owningThread == currentThreadId) {
        _InterlockedIncrement((long*)&lock->lockCount);
    } else {
        unsigned int spinCount = 0;
        while (_InterlockedCompareExchange((long*)&lock->lockCount, 1, 0) != 0) {
            unsigned long sleepMs;
            if (spinCount < 0x2710) {
                ++spinCount;
                sleepMs = 0;
            } else {
                sleepMs = 1;
            }
            Sleep(sleepMs);
        }
        lock->owningThread = (unsigned int)currentThreadId;
        _mm_mfence();
    }
}
}   // namespace f4m_1400244d0

// @f4 0x140024550
namespace f4m_140024550 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMovementMessageUpdateRequestImmediate*));
}
}   // namespace f4m_140024550

// @f4 0x140024580
namespace f4m_140024580 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleActorBSUntypedPointerHandle215Array::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140024580

// @f4 0x1400246f0
namespace f4m_1400246f0 {
extern "C" __declspec(dllimport) int memcpy_s(void*, size_t, const void*, size_t);

void FUN_1400246f0(void* base, uint32_t dest, void* src, uint32_t srcIdx, uint32_t count)
{
    if (count == 0)
        return;
    uint64_t n1 = (uint64_t)count * 16;
    memcpy_s((char*)base + (uint64_t)dest * 16, n1,
             (char*)src + (uint64_t)srcIdx * 16, n1);
    uint64_t n2 = (uint64_t)count * 8;
    memcpy_s((char*)base + (uint64_t)dest * 8 + 0x48, n2,
             (char*)src + (uint64_t)srcIdx * 8 + 0x48, n2);
}
}   // namespace f4m_1400246f0

// @f4 0x1400247e0
namespace f4m_1400247e0 {
struct PoolEntry
{
    PoolEntry*& NextFree()
    {
        return *reinterpret_cast<PoolEntry**>(reinterpret_cast<uint8_t*>(this) + 0x40);
    }

    uint32_t& UsedCount()
    {
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x68);
    }
};

struct EntryPool
{
    uint32_t allocationFlags;
    uint32_t allocatedUnits;
    void* blocks;
    PoolEntry* freeList;
};

PoolEntry* FUN_141b13790(EntryPool* pool, size_t size);

PoolEntry* FUN_1400247e0(EntryPool* pool)
{
    PoolEntry* entry = pool->freeList;
    if (entry)
    {
        pool->freeList = entry->NextFree();
    }
    else
    {
        entry = FUN_141b13790(pool, 0x80);
        pool->allocatedUnits += 4;
    }

    entry->NextFree() = 0;
    entry->UsedCount() = 0;
    return entry;
}
}   // namespace f4m_1400247e0

// @f4 0x140024890
namespace f4m_140024890 {
class Setting;
template <class T> class SettingCollection;

// src: RTTI and CommonLibF4, SettingCollection<Setting>::Open, slot 5.
extern "C" bool FUN_140024890(SettingCollection<Setting>*, bool /* write */)
{
    return false;
}
}   // namespace f4m_140024890

// @f4 0x1400248a0
namespace f4m_1400248a0 {
struct Owner1400248a0 {
    uint8_t unk000[0x100];
    uint8_t unk100[8];

    void* FUN_1400248a0();
};

// Returns the address of the member block at offset 0x100.
void* Owner1400248a0::FUN_1400248a0()
{
    return unk100;
}
}   // namespace f4m_1400248a0

// @f4 0x1400248b0
namespace f4m_1400248b0 {
struct Owner1400248b0 {
    uint8_t unk000[0x100];
    uint8_t unk100[8];

    void* FUN_1400248b0();
};

// Returns the address of the member block at offset 0x100.
void* Owner1400248b0::FUN_1400248b0()
{
    return unk100;
}
}   // namespace f4m_1400248b0

// @f4 0x1400248c0
namespace f4m_1400248c0 {
// A read-only word at offset 8.
struct DwordAt08
{
    void* unk00;      // 00
    uint32_t unk08;   // 08
};

uint32_t FUN_1400248c0(DwordAt08* self)
{
    return self->unk08;
}
}   // namespace f4m_1400248c0

// @f4 0x1400248d0
namespace f4m_1400248d0 {
// A read-only word at offset 8 (distinct from the DwordAt08 type already in this unit).
struct DwordAt08B
{
    void* unk00;      // 00
    uint32_t unk08;   // 08
};

uint32_t FUN_1400248d0(DwordAt08B* self)
{
    return self->unk08;
}
}   // namespace f4m_1400248d0

// @f4 0x1400248e0
namespace f4m_1400248e0 {
struct Obj {
    char m_pad_0x0[0x1d4];
    float m_value;
};

float FUN_1400248e0(Obj* self) { return self->m_value; }
}   // namespace f4m_1400248e0

// @f4 0x1400248f0
namespace f4m_1400248f0 {
// The object this reads from; only the pointer it returns is known.
struct SlotObject
{
    void* unk00;
};

void* FUN_1400248f0(SlotObject* self)
{
    return self->unk00;
}
}   // namespace f4m_1400248f0

// @f4 0x140024900
namespace f4m_140024900 {
extern void* DAT_1458e1030;
void FUN_1400240b0();

void* FUN_140024900()
{
    FUN_1400240b0();
    return DAT_1458e1030;
}
}   // namespace f4m_140024900

// @f4 0x140024920
namespace f4m_140024920 {
extern void* DAT_145edb528;
void FUN_140024120();

void* FUN_140024920()
{
    FUN_140024120();
    return DAT_145edb528;
}
}   // namespace f4m_140024920

// @f4 0x1400249a0
namespace f4m_1400249a0 {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo DAT_1436cc140[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* FUN_1400249a0(const void* object, uint32_t index)
{
    return DAT_1436cc140[index].name;
}
}   // namespace f4m_1400249a0

// @f4 0x1400249c0
namespace f4m_1400249c0 {
extern void* DAT_1436cc148[1];

void* FUN_1400249c0(void* self, uint32_t idx)
{
    return DAT_1436cc148[(uint64_t)idx * 3];
}
}   // namespace f4m_1400249c0

// @f4 0x1400249e0
namespace f4m_1400249e0 {
struct ProcedureParameterType
{
    virtual ~ProcedureParameterType();
    virtual const void* GetTypeInfo() const;
};

struct ProcedureParameterInfo
{
    const ProcedureParameterType* type;
    const char* name;
    const void* defaultValue;
};

extern const ProcedureParameterInfo DAT_1436cc148[];

struct RangeProcedure
{
    const void* FUN_1400249e0(uint32_t parameterIndex) const;
};

const void* RangeProcedure::FUN_1400249e0(uint32_t parameterIndex) const
{
    return DAT_1436cc148[parameterIndex].type->GetTypeInfo();
}
}   // namespace f4m_1400249e0

// @f4 0x140024a00
namespace f4m_140024a00 {
struct Owner140024a00 {
    uint8_t unk000[0x100];
    void* unk100;

    void* FUN_140024a00();
};

// Returns the pointer stored at offset 0x100.
void* Owner140024a00::FUN_140024a00()
{
    return unk100;
}
}   // namespace f4m_140024a00

// @f4 0x140024a10
namespace f4m_140024a10 {
struct Object_140024a10
{
    uint8_t unk00[0x48];
    uint8_t value; // 0x48
};

// Returns the address of the member at offset 0x48.
uint8_t* FUN_140024a10(Object_140024a10* object)
{
    return &object->value;
}
}   // namespace f4m_140024a10

// @f4 0x140024a20
namespace f4m_140024a20 {
extern void* DAT_1458ceb18;

// Returns the pointer stored in the global DAT_1458ceb18.
void* FUN_140024a20()
{
    return DAT_1458ceb18;
}
}   // namespace f4m_140024a20

// @f4 0x140024a30
namespace f4m_140024a30 {
extern void* DAT_1458ceb20;

// Returns the pointer stored in the global DAT_1458ceb20.
void* FUN_140024a30()
{
    return DAT_1458ceb20;
}
}   // namespace f4m_140024a30

// @f4 0x140024a40
namespace f4m_140024a40 {
extern void* DAT_1458ceb30;

// Returns the pointer stored in the global DAT_1458ceb30.
void* FUN_140024a40()
{
    return DAT_1458ceb30;
}
}   // namespace f4m_140024a40

// @f4 0x140024a50
namespace f4m_140024a50 {
extern void* DAT_1458ceb28;

// Returns the pointer stored in the global DAT_1458ceb28.
void* FUN_140024a50()
{
    return DAT_1458ceb28;
}
}   // namespace f4m_140024a50

// @f4 0x140024a60
namespace f4m_140024a60 {
extern void* DAT_1458ceb20;

// Returns the pointer stored in the global DAT_1458ceb20.
void* FUN_140024a60()
{
    return DAT_1458ceb20;
}
}   // namespace f4m_140024a60

// @f4 0x140024a70
namespace f4m_140024a70 {
extern void* DAT_1458ceb30;

// Returns the pointer stored in the global DAT_1458ceb30.
void* FUN_140024a70()
{
    return DAT_1458ceb30;
}
}   // namespace f4m_140024a70

// @f4 0x140024a80
namespace f4m_140024a80 {
extern void* DAT_1458ceb28;

// Returns the pointer stored in the global DAT_1458ceb28.
void* FUN_140024a80()
{
    return DAT_1458ceb28;
}
}   // namespace f4m_140024a80

// @f4 0x140024a90
namespace f4m_140024a90 {
extern void* DAT_1458ceb20;

// Returns the address of the global slot DAT_1458ceb20.
void** FUN_140024a90()
{
    return &DAT_1458ceb20;
}
}   // namespace f4m_140024a90

// @f4 0x140024aa0
namespace f4m_140024aa0 {
extern void* DAT_1458ceb30;

// Returns the address of the global slot DAT_1458ceb30.
void** FUN_140024aa0()
{
    return &DAT_1458ceb30;
}
}   // namespace f4m_140024aa0

// @f4 0x140024ab0
namespace f4m_140024ab0 {
extern void* DAT_1458ceb28;

// Returns the address of the global slot DAT_1458ceb28.
void** FUN_140024ab0()
{
    return &DAT_1458ceb28;
}
}   // namespace f4m_140024ab0

// @f4 0x140024ac0
namespace f4m_140024ac0 {
class BGSPackageDataInt {};
template <class A, class B>
class BGSPackageDataTypeCheck {
public:
    virtual void anchor() {}
};

extern uint32_t DAT_1458ceb10;
extern void* DAT_1458ceb08;
extern char DAT_142b51d60;
void FUN_142936bcc(void*);

void* FUN_140024ac0()
{
    uint32_t f = DAT_1458ceb10;
    if ((f & 1) == 0) {
        DAT_1458ceb10 = f | 1;
        BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt> tmp;
        DAT_1458ceb08 = *(void**)&tmp;
        FUN_142936bcc(&DAT_142b51d60);
    }
    return &DAT_1458ceb08;
}
}   // namespace f4m_140024ac0

// @f4 0x140024ce0
namespace f4m_140024ce0 {
class BSFixedString;
extern BSFixedString DAT_1458ceae0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureRangeParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes> {
public:
    virtual const BSFixedString& FUN_140024ce0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::FUN_140024ce0() const
{
    return DAT_1458ceae0;
}
}   // namespace f4m_140024ce0

// @f4 0x140024cf0
namespace f4m_140024cf0 {
extern char DAT_1458ceae8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140024cf0() const;
};

const void* BGSProcedureRangeExecState::FUN_140024cf0() const
{
    return &DAT_1458ceae8;
}
}   // namespace f4m_140024cf0

// @f4 0x140024d00
namespace f4m_140024d00 {
extern void* DAT_145a02fc0;

// Returns the address of the global slot DAT_145a02fc0.
void** FUN_140024d00()
{
    return &DAT_145a02fc0;
}
}   // namespace f4m_140024d00

// @f4 0x140024d10
namespace f4m_140024d10 {
extern void* DAT_1458ceae0;

// Returns the address of the global slot DAT_1458ceae0.
void** FUN_140024d10()
{
    return &DAT_1458ceae0;
}
}   // namespace f4m_140024d10

// @f4 0x140024d20
namespace f4m_140024d20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140024d20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140024d20

// @f4 0x140024d30
namespace f4m_140024d30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140024d30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140024d30

// @f4 0x140024d40
namespace f4m_140024d40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140024d40(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140024d40

// @f4 0x140024d50
namespace f4m_140024d50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140024d50(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140024d50

// @f4 0x140024d60
namespace f4m_140024d60 {
struct Object_140024d60
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_140024d60(const Object_140024d60* object)
{
    return object->value;
}
}   // namespace f4m_140024d60

// @f4 0x140024d70
namespace f4m_140024d70 {
// Returns the address of the member that starts 0x1F0 bytes into the object.
void* FUN_140024d70(uint8_t* object)
{
    return object + 0x1F0;
}
}   // namespace f4m_140024d70

// @f4 0x140024d80
namespace f4m_140024d80 {
extern void* DAT_1458ceb18;

// Returns the address of the global slot DAT_1458ceb18.
void** FUN_140024d80()
{
    return &DAT_1458ceb18;
}
}   // namespace f4m_140024d80

// @f4 0x140024d90
namespace f4m_140024d90 {
namespace BSRandom
{
    float FloatTwoPi();
}

// src: PC_PDB_2019 0x140024d90
float RandomFloatTwoPi()
{
    return BSRandom::FloatTwoPi();
}
}   // namespace f4m_140024d90

// @f4 0x140024da0
namespace f4m_140024da0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void FUN_140024da0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_140024da0

// @f4 0x140024db0
namespace f4m_140024db0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};


void FUN_140024db0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s13();
    return;
}
}   // namespace f4m_140024db0

// @f4 0x140024dc0
namespace f4m_140024dc0 {
void FUN_14248b130(void*, void*);

bool FUN_140024dc0(void* a, void* b)
{
    FUN_14248b130(b, a);
    return true;
}
}   // namespace f4m_140024dc0

// @f4 0x140024ee0
namespace f4m_140024ee0 {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

bool FUN_140024ee0(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140024ee0

// @f4 0x140024fa0
namespace f4m_140024fa0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140024fa0
{
    explicit ScopedMemoryContext_140024fa0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140024fa0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class Collection_140024fa0;

struct Closure_140024fa0
{
    bool* result;
    Collection_140024fa0* owner;
};

struct Node_140024fa0;
void FUN_14001da90(Node_140024fa0* node, Closure_140024fa0* closure) throw();

class Collection_140024fa0
{
public:
    bool FUN_140024fa0();

    char pad00[0x110];
    void* items;                // 0x110
    char pad118[0x128 - 0x118];
    Node_140024fa0* root;       // 0x128
};

bool Collection_140024fa0::FUN_140024fa0()
{
    ScopedMemoryContext_140024fa0 scope(0x63);
    bool result = items != 0;
    if (result)
    {
        Closure_140024fa0 closure = { &result, this };
        if (root)
            FUN_14001da90(root, &closure);
    }
    return result;
}
}   // namespace f4m_140024fa0
