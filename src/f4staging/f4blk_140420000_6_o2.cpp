// src/f4staging/f4blk_140420000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <cstdint>

// @f4 0x140426010
namespace f4m_140426010 {
extern char DAT_142c89378;

struct VtableObject {
    void* vtable;
};

void FUN_140425cd0(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140426010(VtableObject* object)
{
    FUN_140425cd0(object);
    object->vtable = &DAT_142c89378;
    return object;
}
}   // namespace f4m_140426010

// @f4 0x140426050
namespace f4m_140426050 {
uint64_t FUN_140151bd0(uint8_t, uint64_t);

extern unsigned char DAT_142c884e8[];

uint64_t FUN_140426050(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c884e8);
    FUN_140151bd0(0x40, arg1);
    return arg1;
}
}   // namespace f4m_140426050

// @f4 0x140426080
namespace f4m_140426080 {
// The startup initializer computes this translation unit's fBS2HkScaleSC.
extern float DAT_1436ea150;
static const float DAT_1459d6ff8 = 1.0f / DAT_1436ea150;

class CFilter
{
public:
    unsigned int uiFilter;
};

// src: PC_PDB_2019 0x14005b300 and 0x14027bd40 (world base classes)
class hknpWorld : public hkReferencedObject
{
};

class hknpBSWorld : public hknpWorld
{
};
class hknpCollisionQueryCollector;

// src: PC_PDB_2019 0x1415e8300 (ray fields)
struct hkcdRay
{
    void setOriginDirection(const hkVector4f& origin, const hkVector4f& direction, const hkSimdFloat32& fraction);

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// @f4-second-body 0x14042fcf0
inline void hkcdRay::setOriginDirection(const hkVector4f& origin, const hkVector4f& direction,
    const hkSimdFloat32& fraction)
{
    hkVector4f rayDirection;
    rayDirection.setXYZ_W(direction, fraction);
    rayDirection.zeroIfTrue(rayDirection.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(rayDirection);
    invDirection.setInt24W(rayDirection.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    m_direction = rayDirection;
    m_invDirection = invDirection;
    m_origin = origin;
}

// Material handle type and tag are named in the PC PDB.
struct hknpMaterialIdBaseDiscriminant;

struct hknpMaterialId : hkHandle<uint16_t, 0xffff, hknpMaterialIdBaseDiscriminant>
{
    using hkHandle<uint16_t, 0xffff, hknpMaterialIdBaseDiscriminant>::operator=;
};

// src: PC_PDB_2019 0x140828ed0
struct hknpQueryFilterData
{
    hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        uiUnknown00 = 0;
        ucUnknown18 = 0;
    }

    uint64_t uiUnknown00;  // meaning unknown
    hknpQueryFilterData filterData;  // name is a guess, from its type
    uint8_t ucUnknown18;   // meaning unknown
};

struct hkcdRayQueryFlags
{
    enum Enum {};
};

// src: PC_PDB_2019 0x1415227b0
struct hknpRayCastQuery : hknpCollisionQuery
{
    hknpRayCastQuery()
    {
        m_flags.clear();
    }

    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        kUnknown0 = 0  // name is a guess
    };
};

// src: PC_PDB_2019 0x14062f7a0
struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    using hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>::operator=;
};

// src: PC_PDB_2019 0x1402515c0 (result fields)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId uiUnknown00;  // meaning unknown
        hknpMaterialId uiUnknown04;  // meaning unknown
        uint32_t uiUnknown08;  // meaning unknown
        uint32_t uiUnknown0C;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
    };

    hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = hknpCollisionQueryType::kUnknown0;
        m_hitResult = 0;
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.uiUnknown00 = hknpBodyId::invalid();
        m_queryBodyInfo.uiUnknown08 = 0xffffffff;
        m_queryBodyInfo.uiUnknown04 = hknpMaterialId::invalid();
        m_queryBodyInfo.uiUnknown0C = 0;
        m_queryBodyInfo.uiUnknown10 = 0;
        m_hitBodyInfo.uiUnknown00 = hknpBodyId::invalid();
        m_hitBodyInfo.uiUnknown08 = 0xffffffff;
        m_hitBodyInfo.uiUnknown04 = hknpMaterialId::invalid();
        m_hitBodyInfo.uiUnknown0C = 0;
        m_hitBodyInfo.uiUnknown10 = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<uint32_t> m_hitResult;
};

struct hknpRayCastQueryResult : hknpCollisionResult
{
};

class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        kUnknown3 = 3  // name is a guess
    };

    bhkPickData(CFilter aiFilter, const NiPoint3& arStart, const NiPoint3& arDir, float afLen);

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

// src: PC_PDB_2019 0x140426080
bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3& arStart, const NiPoint3& arDir, float afLen)
    : CustomCollideLayers(0), pnpCollector(0), eCollectorType(kUnknown3),
      IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false)
{
    hkVector4f start;
    start(0) = arStart.x * DAT_1459d6ff8;
    start(1) = arStart.y * DAT_1459d6ff8;
    start(2) = arStart.z * DAT_1459d6ff8;
    start(3) = 0.0f;

    hkVector4f dir;
    dir(0) = arDir.x;
    dir(1) = arDir.y;
    dir(2) = arDir.z;
    dir(3) = 0.0f;

    npCastQuery.m_ray.setOriginDirection(start, dir, hkSimdFloat32(afLen * DAT_1459d6ff8));
    npCastQuery.filterData.m_collisionFilterInfo = aiFilter.uiFilter;
}
}   // namespace f4m_140426080

// @f4 0x140426240
namespace f4m_140426240 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Shared heap block whose first field is its reference count.
struct SharedBlock
{
    long refCount;
};

// Holder of a reference to a shared block.
struct SharedBlockHolder
{
    uint64_t header;
    SharedBlock* block;  // 0x08

    void FUN_140426240();
};

// Drops the reference; the last one returns the block to the game heap.
void SharedBlockHolder::FUN_140426240()
{
    SharedBlock* shared = block;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_140426240

// @f4 0x140426290
namespace f4m_140426290 {
struct BSTEventSourceBSAnimationGraphEvent;  // BSTEventSource<BSAnimationGraphEvent>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTEventSource<BSAnimationGraphEvent>*, BSScrapArrayAllocator>
struct BSTEventSourceBSAnimationGraphEventPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140426290();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTEventSourceBSAnimationGraphEventPtrArrayScrap::FUN_140426290()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140426290

// @f4 0x1404262c0
namespace f4m_1404262c0 {
struct NiAVObject;  // NiAVObject
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<NiAVObject*, BSScrapArrayAllocator>
struct NiAVObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1404262c0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiAVObjectPtrArrayScrap::FUN_1404262c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1404262c0

// @f4 0x1404262f0
namespace f4m_1404262f0 {
struct TESBoundObject;  // TESBoundObject
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<TESBoundObject*, BSScrapArrayAllocator>
struct TESBoundObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1404262f0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESBoundObjectPtrArrayScrap::FUN_1404262f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1404262f0

// @f4 0x140426320
namespace f4m_140426320 {
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObject;  // BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140426320();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap::FUN_140426320()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140426320

// @f4 0x140426350
namespace f4m_140426350 {
struct Anonymous_namespace_ColObjSaveLoad;  // `anonymous_namespace'::ColObjSaveLoad
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::ColObjSaveLoad, BSScrapArrayAllocator>
struct Anonymous_namespace_ColObjSaveLoadArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140426350();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_ColObjSaveLoadArrayScrap::FUN_140426350()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140426350

// @f4 0x140426380
namespace f4m_140426380 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140426380();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap::FUN_140426380()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140426380

// @f4 0x1404263b0
namespace f4m_1404263b0 {
void FUN_14042a310(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_1404263b0(void* apArg1)
{
    FUN_14042a310(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_1404263b0

// @f4 0x140426410
namespace f4m_140426410 {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140426410();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::FUN_140426410()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140426410

// @f4 0x140426450
namespace f4m_140426450 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140426450();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActivation_EventPtrArray::FUN_140426450()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140426450

// @f4 0x140426490
namespace f4m_140426490 {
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

    void FUN_140426490();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140426490()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140426490

// @f4 0x1404264c0
namespace f4m_1404264c0 {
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

    void FUN_1404264c0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1404264c0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1404264c0

// @f4 0x1404264f0
namespace f4m_1404264f0 {
// FUN_1404264f0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1404264f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1404264f0 {
    void FUN_1404264f0();

    SmallArrayAllocator_1404264f0 allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray_1404264f0::FUN_1404264f0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1404264f0

// @f4 0x140426530
namespace f4m_140426530 {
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

    void FUN_140426530();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140426530()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140426530

// @f4 0x140426560
namespace f4m_140426560 {
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondData;  // BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140426560();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray::FUN_140426560()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140426560

// @f4 0x1404265a0
namespace f4m_1404265a0 {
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

    void FUN_1404265a0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1404265a0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1404265a0

// @f4 0x1404265d0
namespace f4m_1404265d0 {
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

    void FUN_1404265d0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1404265d0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1404265d0

// @f4 0x140426600
namespace f4m_140426600 {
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

    void FUN_140426600();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140426600()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140426600

// @f4 0x140426630
namespace f4m_140426630 {
void FUN_14042a310(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_140426630(void* apArg1)
{
    FUN_14042a310(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_140426630

// @f4 0x140426830
namespace f4m_140426830 {
struct ActorValueEvents_ActorValueChangedEventSink;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct ActorValueEvents_ActorValueChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
struct ActorValueEvents_ActorValueChangedEventSource {
    BSSpinLock lock;
    ActorValueEvents_ActorValueChangedEventSinkPtrArray sinks;
    ActorValueEvents_ActorValueChangedEventSinkPtrArray pendingRegisters;
    ActorValueEvents_ActorValueChangedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_140426830();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void ActorValueEvents_ActorValueChangedEventSource::FUN_140426830()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140426830

// @f4 0x1404268d0
namespace f4m_1404268d0 {
struct Activation_EventSink;  // BSTEventSink<Activation::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct Activation_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Activation::Event>
struct Activation_EventSource {
    BSSpinLock lock;
    Activation_EventSinkPtrArray sinks;
    Activation_EventSinkPtrArray pendingRegisters;
    Activation_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_1404268d0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Activation_EventSource::FUN_1404268d0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1404268d0

// @f4 0x1404269d0
namespace f4m_1404269d0 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_1404269d0 {
    uint8_t data[56];
};

struct Page_1404269d0 {
    Item_1404269d0 items[32];
    Page_1404269d0* next;
};

struct ChunkQueue_1404269d0 {
    uint64_t unk00;
    Page_1404269d0* head;
    Page_1404269d0** tailNext;
    Page_1404269d0* tail;
    Page_1404269d0* freeList;
    Item_1404269d0* headPtr;
    Item_1404269d0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1404269d0* cur, Page_1404269d0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_1404269d0();
};

// Drains remaining 56-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_1404269d0::~ChunkQueue_1404269d0() {
    while (count != 0) {
        Page_1404269d0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1404269d0* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1404269d0

// @f4 0x140426b10
namespace f4m_140426b10 {
extern "C" {
void FUN_14042bf90(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_140426b10(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 8)) {
                FUN_14042bf90(entries, entries + 2);
                *reinterpret_cast<void**>(entries + 8) = nullptr;
            }
            entries += 16;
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
}   // namespace f4m_140426b10

// @f4 0x140426bf0
namespace f4m_140426bf0 {
extern "C" int32_t DAT_1438cce00;
extern "C" int32_t DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

struct FUN_140426bf0_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void FUN_140426bf0(FUN_140426bf0_Struct* self)
{
    long* refCount = self->refCount;
    if (refCount != nullptr)
    {
        if (_InterlockedDecrement(refCount) == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, refCount, false);
        }
    }
}
}   // namespace f4m_140426bf0

// @f4 0x140426c50
namespace f4m_140426c50 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void FUN_140426c50(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
    }
}
}   // namespace f4m_140426c50

// @f4 0x140426ce0
namespace f4m_140426ce0 {
// Does nothing (an empty override or callback).
void FUN_140426ce0()
{
}
}   // namespace f4m_140426ce0

// @f4 0x140426cf0
namespace f4m_140426cf0 {
// FUN_140426cf0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140426cf0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140426cf0 {
    void FUN_140426cf0();

    SmallArrayAllocator_140426cf0 allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray_140426cf0::FUN_140426cf0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140426cf0

// @f4 0x140426d30
namespace f4m_140426d30 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_140080790(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_140426d30(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_140080790(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140426d30

// @f4 0x140426d90
namespace f4m_140426d90 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void FUN_141b0f450(void* buffer, unsigned* fence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void FUN_141b0f2e0(void* buffer, void* object, bool release); // MemoryManager::Deallocate  // src: PDB 1.10.155

// BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer  // src: PDB 1.10.155
void FUN_140426d90(long** smartPtr)
{
    long* pPtr = *smartPtr;                 // intrusive ref count lives at the start of the pointed-to object
    if (pPtr != nullptr && _InterlockedDecrement(pPtr) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, pPtr, false);
    }
}
}   // namespace f4m_140426d90

// @f4 0x140426e30
namespace f4m_140426e30 {
// NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_140426e30 {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142c89338[];
extern const void* const DAT_142c892f8[];
// RemoveAll of this map type
void FUN_14042def0(NiTMap_140426e30* map);
// NiFree
void FUN_141b3d920(void* memory);

// src: RTTI: destructor of NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> (NiTMapBase destructor inlined)
void DestroyNiTMap_140426e30(NiTMap_140426e30* map)
{
    map->vtable = DAT_142c89338;
    FUN_14042def0(map);
    map->vtable = DAT_142c892f8;
    FUN_14042def0(map);
    FUN_141b3d920(map->m_ppkHashTable);
}
}   // namespace f4m_140426e30

// @f4 0x140426e70
namespace f4m_140426e70 {
uint64_t FUN_14042def0();
uint64_t FUN_141b3d920(uint64_t);

extern unsigned char DAT_142c892f8[];

uint64_t FUN_140426e70(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c892f8);
    FUN_14042def0();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return FUN_141b3d920(value3);
}
}   // namespace f4m_140426e70

// @f4 0x140426ed0
namespace f4m_140426ed0 {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};

void FUN_141b41e60(RefSlot* slot);

// Releases both held references, the second one in tail position.
void FUN_140426ed0(RefSlotHolder* self)
{
    FUN_141b41e60(&self->second);
    return FUN_141b41e60(&self->first);
}
}   // namespace f4m_140426ed0

// @f4 0x140426f10
namespace f4m_140426f10 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x18];
	NiRefObject* p18;
};
void FUN_141b96670(Object* apThis);

void FUN_140426f10(Object* apThis)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	FUN_141b96670(apThis);
}
}   // namespace f4m_140426f10

// @f4 0x140426f80
namespace f4m_140426f80 {
extern "C" void FUN_141b114b0(void* self);
extern "C" void FUN_141b10fc0(void* self);

struct FUN_140426f80_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    void* unk20;
};

extern "C" void FUN_140426f80(FUN_140426f80_Struct* self)
{
    void* ref = self->unk20;
    if (ref != nullptr) {
        long* counter = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8);
        if (_InterlockedDecrement(counter) == 0) {
            void** vtable = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(void*)>(vtable[1])(ref);
        }
    }
    if (self->unk08 != 0) {
        FUN_141b114b0(self);
        self->unk18 = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x18);
}
}   // namespace f4m_140426f80
