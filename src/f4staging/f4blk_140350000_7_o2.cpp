// src/f4staging/f4blk_140350000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1403570a0
namespace f4m_1403570a0 {
void FUN_140356d10(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_1403570a0(void* first, void* second, void* third, void* fourth)
{
    FUN_140356d10(first, second, third, fourth, 1);
}
}   // namespace f4m_1403570a0

// @f4 0x1403570c0
namespace f4m_1403570c0 {
extern "C" {
void FUN_141b107a0(uint32_t* out, uint32_t value, uint32_t seed);
bool FUN_140356f30(void* map, void* table, uint32_t hash, uint32_t* key, uint64_t a3, uint64_t a4);
void FUN_14035aab0(void* map);
}

struct Map {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* table;
};

// FUN_1403570c0: insert with retry after growing.
void FUN_1403570c0(Map* map, uint32_t* key, uint64_t a3, uint64_t a4)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    uint32_t h = hash;
    while (!FUN_140356f30(map, map->table, h, key, a3, a4)) {
        FUN_14035aab0(map);
    }
}
}   // namespace f4m_1403570c0

// @f4 0x140357260
namespace f4m_140357260 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f450(void*, void*) throw();
void* FUN_141b0efd0(void*, int, int, int) throw();

struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct TESObjectWEAP_RangedData {
    void* pad00;
    uint32_t pad08;
    float f0c;
    float f10;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t pad28;
    uint8_t pad2c;
    uint8_t pad2d[3];
};

struct TESObjectWEAP_InstanceData {
    char pad00[0x98];
    TESObjectWEAP_RangedData* pRangedData;
};

struct SetRangedDataLambda {
    uint8_t dummy;
};

void FUN_140357260(SetRangedDataLambda const& arSetValueFunc, TESObjectWEAP_InstanceData& arData, unsigned int aDefaultValue, unsigned int aSetValue)
{
    if (aSetValue != aDefaultValue && arData.pRangedData == 0)
    {
        ScopedMemoryContext context(0x62);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        TESObjectWEAP_RangedData* ranged = (TESObjectWEAP_RangedData*)FUN_141b0efd0(DAT_1438cc980, 0x30, 0, 0);
        if (ranged)
        {
            ranged->pad00 = 0;
            ranged->pad08 = 0;
            ranged->f0c = 0.5f;
            ranged->f10 = 1.0f;
            *(uint64_t*)((uint8_t*)ranged + 0x14) = 0x3ea8f5c3;
            ranged->pad1c = 0;
            *(uint64_t*)((uint8_t*)ranged + 0x20) = 0x3e800000;
            ranged->pad28 = 0;
            ranged->pad2c = 1;
        }
        else
        {
            ranged = 0;
        }
        arData.pRangedData = ranged;
    }
    if (arData.pRangedData)
    {
        *(uint32_t*)((uint8_t*)arData.pRangedData + 0x24) = aSetValue;
    }
}
}   // namespace f4m_140357260

// @f4 0x140357580
namespace f4m_140357580 {
struct MemoryManager;
class BGSProjectile;

extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct RangedData
{
    RangedData()
        : pOverrideProjectile(0), fOverrideRange(0.0f), fZoomFOVMult(0.5f), fRangeMult(1.0f),
          fMinConeDegrees(0.33f), uiNumProjectiles(0), uiAmmoUsed(0), fSightedTransition(0.25f),
          fRecoilHipMult(0.0f), uiFlags(0), cNumProjectiles(1)
    {
    }

    BGSProjectile* pOverrideProjectile; // 0x00
    float fOverrideRange;               // 0x08
    float fZoomFOVMult;                 // 0x0c
    float fRangeMult;                   // 0x10
    float fMinConeDegrees;              // 0x14
    uint32_t uiNumProjectiles;          // 0x18
    uint32_t uiAmmoUsed;                // 0x1c
    float fSightedTransition;           // 0x20
    float fRecoilHipMult;               // 0x24
    uint32_t uiFlags;                   // 0x28
    uint8_t cNumProjectiles;            // 0x2c
};

inline void* AllocateRangedData(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct WeaponInstanceData
{
    char header[0x98];
    RangedData* pRangedData; // 0x98
};

// Stores the projectile count into the ranged data.
struct SetProjectileCount
{
    void operator()(RangedData& arData, uint8_t aValue) const { arData.cNumProjectiles = aValue; }
};

// Creates the weapon's ranged data when a non-default value is set, then applies the value through the setter.
void FUN_140357580(const SetProjectileCount& arSetValueFunc, WeaponInstanceData& arData, uint8_t aDefaultValue, uint8_t aSetValue)
{
    if (aSetValue != aDefaultValue && !arData.pRangedData)
    {
        AllocationContextScope scope;
        scope.Enter(0x62);
        void* memory = AllocateRangedData(sizeof(RangedData));
        arData.pRangedData = memory ? new (memory) RangedData : 0;
        scope.Leave();
    }
    if (arData.pRangedData)
    {
        arSetValueFunc(*arData.pRangedData, aSetValue);
    }
}
}   // namespace f4m_140357580

// @f4 0x140357790
namespace f4m_140357790 {
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_141b0f450(char* buffer, uint32_t* initFence);
void* FUN_141b0efd0(char* buffer, size_t size, uint32_t alignment, bool aligned);

struct MemoryContextGuard {
    int32_t previous;

    void Enter(int32_t context) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() {
        DAT_146a8c9c0 = previous;
    }
};

inline void* AllocateGameMemory(size_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

class BGSProjectile;

struct RangedData {
    BGSProjectile* pOverrideProjectile;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    uint8_t cNumProjectiles;
    uint8_t pad2D;
    uint16_t pad2E;

    void Init() {
        pOverrideProjectile = 0;
        unk08 = 0.0f;
        unk0C = 0.5f;
        unk10 = 1.0f;
        unk14 = 0.33f;
        unk18 = 0.0f;
        unk1C = 0.0f;
        unk20 = 0.25f;
        unk24 = 0.0f;
        unk28 = 0.0f;
        cNumProjectiles = 1;
    }
};

struct WeaponInstanceData {
    uint64_t unk00[19];
    RangedData* pRangedData;
};

struct SetProjectileFunctor {
    void operator()(RangedData& data, BGSProjectile* value) const {
        data.pOverrideProjectile = value;
    }
};

// src: PC_PDB_2019 0x140357790
void FUN_140357790(const SetProjectileFunctor& arSetValueFunc, WeaponInstanceData& arData, BGSProjectile* aDefaultValue, BGSProjectile* aSetValue) {
    if (aSetValue != aDefaultValue && !arData.pRangedData) {
        MemoryContextGuard guard;
        guard.Enter(0x62);
        RangedData* mem = static_cast<RangedData*>(AllocateGameMemory(sizeof(RangedData)));
        if (mem) {
            mem->Init();
        } else {
            mem = 0;
        }
        arData.pRangedData = mem;
        guard.Leave();
    }
    if (arData.pRangedData) {
        arSetValueFunc(*arData.pRangedData, aSetValue);
    }
}
}   // namespace f4m_140357790

// @f4 0x140357890
namespace f4m_140357890 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

class BGSProjectile;

// src: modding community (TESObjectWEAP::RangedData), defaults from its constructor
class TESObjectWEAP
{
public:
    struct RangedData
    {
        RangedData()
            : pOverrideProjectile(0),
              fFireSeconds(0.0f),
              fRumbleLeftMotorStrength(0.5f),
              fRumbleRightMotorStrength(1.0f),
              fRumbleDuration(0.33f),
              fReloadSeconds(0.0f),
              fBoltChargeSeconds(0.0f),
              fSightedTransitionSeconds(0.25f),
              uiRumblePeriod(0),
              uiRumblePattern(0),
              ucNumProjectiles(1)
        {
        }

        static void* operator new(size_t size)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
        }
        static void operator delete(void* block);

        BGSProjectile* pOverrideProjectile;   // +0x00
        float fFireSeconds;                   // +0x08
        float fRumbleLeftMotorStrength;       // +0x0c
        float fRumbleRightMotorStrength;      // +0x10
        float fRumbleDuration;                // +0x14
        float fReloadSeconds;                 // +0x18
        float fBoltChargeSeconds;             // +0x1c
        float fSightedTransitionSeconds;      // +0x20
        uint32_t uiRumblePeriod;              // +0x24
        uint32_t uiRumblePattern;             // +0x28
        uint8_t ucNumProjectiles;             // +0x2c
    };

};

enum WEAPON_RUMBLE_PATTERN
{
    WEAPON_RUMBLE_PATTERN_CONSTANT = 0
};

// src: PC_PDB_2019 (TESObjectWEAP::InstanceData, only the field used here)
struct WeaponInstanceData
{
    char m_unk00[0x98];
    TESObjectWEAP::RangedData* pRangedData;   // +0x98
};

// stands in for the lambda of the caller: stores the rumble pattern
struct SetRumblePatternFunc
{
    void operator()(TESObjectWEAP::RangedData& arRangedData, WEAPON_RUMBLE_PATTERN aValue) const { arRangedData.uiRumblePattern = aValue; }
};

// src: PC_PDB_2019 0x140357890 (`anonymous namespace'::SetRangedData<lambda, WEAPON_RUMBLE_PATTERN>)
void FUN_140357890(const SetRumblePatternFunc& arSetValueFunc, WeaponInstanceData& arData, WEAPON_RUMBLE_PATTERN aDefaultValue, WEAPON_RUMBLE_PATTERN aSetValue)
{
    if (aSetValue != aDefaultValue && !arData.pRangedData)
    {
        MemoryContextScope scope(0x62);
        arData.pRangedData = new TESObjectWEAP::RangedData;
    }
    if (arData.pRangedData)
        arSetValueFunc(*arData.pRangedData, aSetValue);
}
}   // namespace f4m_140357890

// @f4 0x140357bb0
namespace f4m_140357bb0 {
// FUN_140357bb0: walks a scene graph depth first. Each node is handed to FUN_140353490 with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t FUN_140353490(Visitor* visitor, NiNode* node);

uint32_t FUN_140357bb0(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_140353490(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_140357bb0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140357bb0

// @f4 0x140357c70
namespace f4m_140357c70 {
// FUN_140357c70: walks a scene graph depth first. Each node is handed to FUN_1403538e0 with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t FUN_1403538e0(Visitor* visitor, NiNode* node);

uint32_t FUN_140357c70(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_1403538e0(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_140357c70(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140357c70

// @f4 0x140357d50
namespace f4m_140357d50 {
extern "C" {
    void FUN_140359c50(void* param1, void* param2);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* FUN_140357d50(TargetObject* self, void* unk_arg1) {
    self->unk_field_0 = nullptr;
    FUN_140359c50(unk_arg1, self);
    return self;
}
}   // namespace f4m_140357d50

// @f4 0x140357d80
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140357d80 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140357d80(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140357d80
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140357df0
namespace f4m_140357df0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140357df0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140357df0* FUN_140357df0();
};

extern void FUN_141b10d00(void*);

Cls140357df0* Cls140357df0::FUN_140357df0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140357df0

// @f4 0x140357e20
namespace f4m_140357e20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140357e20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140357e20

// @f4 0x140357e40
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140357e40 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140357e40(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140357e40
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140357eb0
namespace f4m_140357eb0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140357eb0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140357eb0* FUN_140357eb0();
};

extern void FUN_141b10d00(void*);

Cls140357eb0* Cls140357eb0::FUN_140357eb0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140357eb0

// @f4 0x140357f20
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140357f20 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* FUN_140357f20(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140357f20
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")
