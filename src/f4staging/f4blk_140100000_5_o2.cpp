// src/f4staging/f4blk_140100000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "hkcdRay.h"

// @f4 0x140105270
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140105270 {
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
ArrayStorage<BSScrapArrayAllocator>* FUN_140105270(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140105270
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401052e0
namespace f4m_1401052e0 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* FUN_141b10d00(uint32_t* size);
bool FUN_141b10d50(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of pointers taken from a scrap heap.
class PointerScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
PointerScrapArray* FUN_1401052e0(PointerScrapArray* array, uint32_t capacity)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    FUN_141b10d00(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    FUN_141b10d50(&array->size, &functor, capacity, 0x8);
    return array;
}
}   // namespace f4m_1401052e0

// @f4 0x140105350
namespace f4m_140105350 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140105350 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140105350* FUN_140105350();
};

extern void FUN_141b10d00(void*);

Cls140105350* Cls140105350::FUN_140105350()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140105350

// @f4 0x140105390
namespace f4m_140105390 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140105390(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140105390

// @f4 0x1401053b0
namespace f4m_1401053b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401053b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401053b0

// @f4 0x1401053d0
namespace f4m_1401053d0 {
class TESObjectREFR;
struct ScrapHeap;
struct AllocatorFunctorVTable;
struct ScrapReferenceArray;

extern const AllocatorFunctorVTable DAT_142c49db8;

struct ScrapReferenceStorage
{
    ScrapHeap* heap;
    TESObjectREFR** entries;
    uint32_t capacity;
};

struct ScrapReferenceArray
{
    ScrapReferenceStorage storage;
    uint32_t size;
};

struct AllocatorFunctor
{
    const AllocatorFunctorVTable* vtable;
    ScrapReferenceArray* array;
};

uint32_t* FUN_141b10d00(uint32_t* size);
bool FUN_141b10d50(uint32_t* size, AllocatorFunctor* allocator,
                   uint32_t capacity, uint32_t elementSize);

ScrapReferenceArray* FUN_1401053d0(ScrapReferenceArray* array, uint32_t capacity)
{
    array->storage.heap = 0;
    array->storage.entries = 0;
    array->storage.capacity = 0;
    FUN_141b10d00(&array->size);

    AllocatorFunctor allocator = { &DAT_142c49db8, array };
    FUN_141b10d50(&array->size, &allocator, capacity, sizeof(TESObjectREFR*));
    return array;
}
}   // namespace f4m_1401053d0

// @f4 0x140105440
namespace f4m_140105440 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140105440(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140105440

// @f4 0x140105460
namespace f4m_140105460 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140105460(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140105460

// @f4 0x140105480
namespace f4m_140105480 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140105480(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140105480

// @f4 0x1401054a0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1401054a0 {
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
ArrayStorage<BSScrapArrayAllocator>* FUN_1401054a0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1401054a0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140105510
namespace f4m_140105510 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140105510 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140105510* FUN_140105510();
};

extern void FUN_141b10d00(void*);

Cls140105510* Cls140105510::FUN_140105510()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140105510

// @f4 0x140105620
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140105620 {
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
EventSourceState* FUN_140105620(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140105620
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140105690
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140105690 {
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
EventSourceState* FUN_140105690(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140105690
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140105ad0
namespace f4m_140105ad0 {
struct Object;
class Type_145b5be58;

struct Object
{
	void** pVtable;
	float f8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

class Type_145b5be58
{

public:
	virtual void V0();
	virtual void V1(Object*);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern Type_145b5be58* DAT_145b5be58;
extern void* DAT_142c556f0[];
void FUN_14010a0a0();

Object* FUN_140105ad0(Object* apThis, unsigned __int64 auiArg1, float afArg2)
{
	apThis->u10 = auiArg1;
	apThis->f8 = afArg2;
	apThis->pVtable = DAT_142c556f0;
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x63;
	FUN_14010a0a0();
	DAT_145b5be58->V1(apThis);
	DAT_146a8c9c0 = v0;
	return apThis;
}
}   // namespace f4m_140105ad0

// @f4 0x140105b50
namespace f4m_140105b50 {
extern "C" {
    extern void* DAT_142c4a930[];
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void __fastcall FUN_140024120();
}

struct _140105b50_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _140105b50_Coll* DAT_145edb528;

struct _140105b50_Setting {
    void* vtbl;
    uint32_t name;
    uint32_t pad0c;
    void* defVal;

    // src: reasoned name
    _140105b50_Setting(void* a2, uint32_t a3);
};

_140105b50_Setting::_140105b50_Setting(void* a2, uint32_t a3)
    : defVal(a2), name(a3), vtbl(DAT_142c4a930)
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(this);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_140105b50

// @f4 0x140105bd0
namespace f4m_140105bd0 {
// SettingT<INISettingCollection>::SettingT<INISettingCollection>  // src: PDB 1.10.155

union SettingTValue {  // src: PDB 1.10.155
    int i;
};

class INISettingCollection;

template <typename TCollection>
class SettingT {  // src: PDB 1.10.155
public:
    SettingT(const char* apID, int aiValue);
    const void** __vftable;
    SettingTValue uValue;
    const char* pKey;
};

class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void Add(SettingT<INISettingCollection>* apSetting);
};

extern const void* DAT_142c4a930[];
extern INISettingCollection* DAT_145edb528;
extern __declspec(thread) int DAT_146a8c9c0;
extern void FUN_140024120();  // SettingT<INISettingCollection>::InitCollection  // src: PDB 1.10.155

template <typename TCollection>
SettingT<TCollection>::SettingT(const char* apID, int aiValue)
{
    pKey = apID;
    uValue.i = aiValue;
    __vftable = DAT_142c4a930;
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_140024120();
    DAT_145edb528->Add(this);
    DAT_146a8c9c0 = previous;
}

template class SettingT<INISettingCollection>;
}   // namespace f4m_140105bd0

// @f4 0x140105c60
namespace f4m_140105c60 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_1401d38a0(unsigned __int64, unsigned int);

Object* FUN_140105c60(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u0 = auiArg1;
	FUN_1401d38a0(auiArg1, 0);
	return apThis;
}
}   // namespace f4m_140105c60

// @f4 0x140105ca0
namespace f4m_140105ca0 {
extern "C" {
    void FUN_141b41ca0(void* param);
}

void* FUN_140105ca0(void* self) {
    ((uint8_t*)self)[0] = 0;
    FUN_141b41ca0((uint8_t*)self + 8);
    return self;
}
}   // namespace f4m_140105ca0

// @f4 0x140105cc0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140105cc0 {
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
EventSourceState* FUN_140105cc0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140105cc0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140105d70
namespace f4m_140105d70 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140105d70(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140105d70

// @f4 0x140105f20
namespace f4m_140105f20 {
// Real name (PC_PDB_2019 0x140105f20):
//   bhkPickData::bhkPickData(CFilter aiFilter, NiPoint3 const& arFrom, NiPoint3 const& arTo)
// Stand-in class/struct layouts from PC_PDB_2019 / Havok 2014.1 (not yet in include/).

class CFilter
{
public:
    unsigned int uiFilter; // 00
};

class hknpBSWorld
{
public:
    void addReference() const;
    void removeReference() const;
};

class hknpCollisionQueryCollector;
class hknpBodyIdBaseDiscriminant;
class hknpMaterialIdBaseDiscriminant;

typedef hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkPadSpu<hknpBSWorld*> hknpCollisionFilter;

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    hknpMaterialId m_materialId;                  // 00
    hkPadSpu<unsigned int> m_collisionFilterInfo; // 04
    hkPadSpu<unsigned __int64> m_userData;        // 08
};

struct hknpCollisionQuery
{
    __forceinline hknpCollisionQuery()
    {
        m_filter = (hknpBSWorld*)0;
        m_levelOfDetail = 0;
    }

    hknpCollisionFilter m_filter;     // 00
    hknpQueryFilterData m_filterData; // 08
    unsigned char m_levelOfDetail;    // 18
};

static __forceinline void SetRayDirection(hkVector4Parameter direction, hkSimdRealParameter fraction, hkcdRay* ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    ray->m_direction = directionV;
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_invDirection = invDirection;
}

static __forceinline void SetRayEndpoints(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32 fraction)
{
    hkVector4f direction;
    direction.setSub(end, start);
    SetRayDirection(direction, fraction, &ray);
    ray.m_origin = start;
}

struct hknpRayCastQuery : public hknpCollisionQuery
{
    __forceinline hknpRayCastQuery()
    {
        m_flags = 0;
    }

    hkcdRay m_ray;                  // 20
    hkPadSpu<unsigned int> m_flags; // 50
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline void reset()
        {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = hknpMaterialId::invalid();
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }

        hknpBodyId m_bodyId;                               // 00
        hknpMaterialId m_shapeMaterialId;                  // 04
        hkPadSpu<unsigned int> m_shapeKey;                 // 08
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo; // 0c
        hkPadSpu<unsigned __int64> m_shapeUserData;        // 10
    };

    __forceinline hknpCollisionResult()
    {
        reset();
    }

    __forceinline void reset()
    {
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }

    hkVector4f m_position;              // 00
    hkVector4f m_normal;                // 10
    hkPadSpu<float> m_fraction;         // 20
    BodyInfo m_queryBodyInfo;           // 28
    BodyInfo m_hitBodyInfo;             // 40
    int m_queryType;                    // 58
    hkPadSpu<unsigned int> m_hitResult; // 5c
};

struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

// Per-TU internal const float fBS2HkScaleSC (dynamically initialized to 1.0f / fHk2BSScale).
extern const float DAT_1436d480c;
static const float DAT_1458d08d0 = 1.0f / DAT_1436d480c;

class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        ALL_HIT = 0,
        CLOSEST_HIT = 1,
        ALL_HIT_TEMP = 2,
        INVALID = 3
    };

    bhkPickData(CFilter aiFilter, const NiPoint3& arFrom, const NiPoint3& arTo);

    hknpRayCastQuery npCastQuery;              // 00
    hknpRayCastQueryResult npResult;           // 60
    hkRefPtr<const hknpBSWorld> spCastWorld;   // c0
    unsigned __int64 CustomCollideLayers;      // c8
    hknpCollisionQueryCollector* pnpCollector; // d0
    COLLECTOR_TYPE eCollectorType;             // d8
    bool IncrementPickTime;                    // dc
    bool AllowFailedPicks;                     // dd
    bool bPickFailed;                          // de
};

// src: PC_PDB_2019 0x140105f20
bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3& arFrom, const NiPoint3& arTo)
    : spCastWorld()
    , CustomCollideLayers(0)
    , pnpCollector(0)
    , eCollectorType(INVALID)
    , IncrementPickTime(true)
    , AllowFailedPicks(true)
    , bPickFailed(false)
{
    npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter;

    hkVector4f start;
    start(0) = arFrom.x * DAT_1458d08d0;
    start(1) = arFrom.y * DAT_1458d08d0;
    start(2) = arFrom.z * DAT_1458d08d0;
    start(3) = 0.0f;

    hkVector4f end;
    end(0) = arTo.x * DAT_1458d08d0;
    end(1) = arTo.y * DAT_1458d08d0;
    end(2) = arTo.z * DAT_1458d08d0;
    end(3) = 0.0f;

    SetRayEndpoints(npCastQuery.m_ray, start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}
}   // namespace f4m_140105f20
