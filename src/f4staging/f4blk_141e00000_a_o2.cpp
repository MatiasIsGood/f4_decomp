// src/f4staging/f4blk_141e00000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e0a010
namespace f4m_141e0a010 {
// src: PC_PDB_2019 0x141e0a010
class hknpVehicleRayCastWheelCollide {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleRayCastWheelCollide::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e0a010

// @f4 0x141e0a020
namespace f4m_141e0a020 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141e0a020(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e0a020

// @f4 0x141e0a070
namespace f4m_141e0a070 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f9d2e0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141e0a070(hkObj* self, uint32_t flags) {
    FUN_141f9d2e0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e0a070

// @f4 0x141e0a0e0
namespace f4m_141e0a0e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141dd7e10(void* apThis);

void FUN_141e0a0e0(void* apThis)
{
	if (apThis)
		FUN_141dd7e10(apThis);
}
}   // namespace f4m_141e0a0e0

// @f4 0x141e0a100
namespace f4m_141e0a100 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e0a100(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e0a100

// @f4 0x141e0a110
namespace f4m_141e0a110 {
// src: PC_PDB_2019 0x141e0a110

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
    int m_finishing; // 0x00
};

class hknpWorldSnapshot
{
public:
    hknpWorldSnapshot(hkFinishLoadedObjectFlag flag);

    void* m_unknown00;
    void* m_unknown08;
    void* m_unknown10;
    void* m_unknown18;
    void* m_unknown20;
    void* m_unknown28;
    void* m_unknown30;
    void* m_unknown38;
    void* m_unknown40;
    void* m_unknown48;
    void* m_unknown50;
    void* m_unknown58;
    void* m_unknown60;
    void* m_unknown68;
    void* m_unknown70;
    void* m_unknown78;
    void* m_unknown80;
    void* m_unknown88;
    void* m_unknown90;
    void* m_unknown98;
    void* m_unknowna0;
    void* m_unknowna8;
    void* m_unknownb0;
    void* m_unknownb8;
    void* m_unknownc0;
    void* m_unknownc8;
    void* m_unknownd0;
    void* m_unknownd8;
    void* m_unknowne0;
    void* m_unknowne8;
    void* m_unknownf0;
    void* m_unknownf8;
    void* m_unknown100;
    void* m_unknown108;
    void* m_unknown110;
    void* m_unknown118;
    void* m_unknown120;
    void* m_unknown128;
    void* m_unknown130;
    void* m_unknown138;
    void* m_unknown140;
    void* m_unknown148;
};

void* FUN_141e0a110()
{
    const hkFinishLoadedObjectFlag flag = hkFinishLoadedObjectFlag();
    hknpWorldSnapshot local(flag);
    return local.m_unknown00;
}
}   // namespace f4m_141e0a110

// @f4 0x141e0a150
namespace f4m_141e0a150 {
// Empty stub: returns immediately without touching any state.
void FUN_141e0a150() {
}
}   // namespace f4m_141e0a150

// @f4 0x141e0a160
namespace f4m_141e0a160 {
extern unsigned char DAT_1465763a0[];

void* FUN_141e0a160()
{
    return DAT_1465763a0;
}
}   // namespace f4m_141e0a160

// @f4 0x141e0a170
namespace f4m_141e0a170 {
extern unsigned char DAT_146576300[];

void* FUN_141e0a170()
{
    return DAT_146576300;
}
}   // namespace f4m_141e0a170

// @f4 0x141e0a180
namespace f4m_141e0a180 {
extern unsigned char DAT_146576350[];

void* FUN_141e0a180()
{
    return DAT_146576350;
}
}   // namespace f4m_141e0a180

// @f4 0x141e0a190
namespace f4m_141e0a190 {
// Empty stub: returns immediately without touching any state.
void FUN_141e0a190() {
}
}   // namespace f4m_141e0a190

// @f4 0x141e0a1a0
namespace f4m_141e0a1a0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e0a1a0() {
}
}   // namespace f4m_141e0a1a0

// @f4 0x141e0a1b0
namespace f4m_141e0a1b0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e0a1b0() {
}
}   // namespace f4m_141e0a1b0

// @f4 0x141e0a1c0
namespace f4m_141e0a1c0 {
extern unsigned char DAT_1465763f0[];

void* FUN_141e0a1c0()
{
    return DAT_1465763f0;
}
}   // namespace f4m_141e0a1c0

// @f4 0x141e0a1d0
namespace f4m_141e0a1d0 {
extern unsigned char DAT_146576440[];

void* FUN_141e0a1d0()
{
    return DAT_146576440;
}
}   // namespace f4m_141e0a1d0

// @f4 0x141e0a1e0
namespace f4m_141e0a1e0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e0a1e0() {
}
}   // namespace f4m_141e0a1e0

// @f4 0x141e0a1f0
namespace f4m_141e0a1f0 {
// src: PC_PDB_2019 0x141e0a1f0

// Memory allocator interface: the game's global allocator at DAT_14382a4d0 is one of these.
class hkMemoryAllocator
{
public:
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void blockFree(void* p, int numBytes);
};

// The allocator object itself, declared as raw storage and viewed as an allocator interface.
extern uint8_t DAT_14382a4d0[];

// An hkArray of 4-byte elements: data pointer, size, capacity with flags.
struct MinMaxLevelArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void cleanupLoadedObjecthknpMinMaxQuadTreeMinMaxLevel(MinMaxLevelArray* p)
{
    p->m_size = 0;
    if (p->m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = *(hkMemoryAllocator*)DAT_14382a4d0;
        allocator.blockFree(p->m_data, (p->m_capacityAndFlags & 0x3fffffff) * 4);
    }
    p->m_data = 0;
    p->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141e0a1f0

// @f4 0x141e0a260
namespace f4m_141e0a260 {
// Empty stub: returns immediately without touching any state.
void FUN_141e0a260() {
}
}   // namespace f4m_141e0a260

// @f4 0x141e0a270
namespace f4m_141e0a270 {
extern "C" void FUN_14005e9e0(void* self);
// src: PC_PDB_2019 0x141e0a270
void FUN_141e0a270(void* self) { FUN_14005e9e0(self); }
}   // namespace f4m_141e0a270

// @f4 0x141e0a280
namespace f4m_141e0a280 {
struct Obj_141e0a280
{
    void* FUN_141e0a280();
};

void* Obj_141e0a280::FUN_141e0a280()
{
    return this;
}
}   // namespace f4m_141e0a280

// @f4 0x141e0a290
namespace f4m_141e0a290 {
// src: PC_PDB_2019 0x141e0a290
namespace hknpMinMaxQuadTree {
class MinMaxLevel {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hknpMinMaxQuadTree::MinMaxLevel::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e0a290

// @f4 0x141e0a2a0
namespace f4m_141e0a2a0 {
// src: PC_PDB_2019 0x141e0a2a0
class hknpMinMaxQuadTree {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpMinMaxQuadTree::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e0a2a0

// @f4 0x141e0a2b0
namespace f4m_141e0a2b0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141e0a2b0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  }
  return;
}
}   // namespace f4m_141e0a2b0

// @f4 0x141e0a2f0
namespace f4m_141e0a2f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14005e9e0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141e0a2f0(void* self, uint32_t flags) {
    FUN_14005e9e0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_141e0a2f0

// @f4 0x141e0a350
namespace f4m_141e0a350 {
// Empty stub: returns immediately without touching any state.
void FUN_141e0a350() {
}
}   // namespace f4m_141e0a350

// @f4 0x141e0a360
namespace f4m_141e0a360 {
extern unsigned char DAT_146576530[];

void* FUN_141e0a360()
{
    return DAT_146576530;
}
}   // namespace f4m_141e0a360

// @f4 0x141e0a370
namespace f4m_141e0a370 {
extern unsigned char DAT_1465764e0[];

void* FUN_141e0a370()
{
    return DAT_1465764e0;
}
}   // namespace f4m_141e0a370

// @f4 0x141e0a380
namespace f4m_141e0a380 {
// Empty stub: returns immediately without touching any state.
void FUN_141e0a380() {
}
}   // namespace f4m_141e0a380

// @f4 0x141e0a390
namespace f4m_141e0a390 {
void FUN_141db2150();

void FUN_141e0a390(void)
{
    FUN_141db2150();
    return;
}
}   // namespace f4m_141e0a390

// @f4 0x141e0a3a0
namespace f4m_141e0a3a0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e0a3a0() {
}
}   // namespace f4m_141e0a3a0

// @f4 0x141e0a3b0
namespace f4m_141e0a3b0 {
void FUN_141db22b0();

void FUN_141e0a3b0(void)
{
    FUN_141db22b0();
    return;
}
}   // namespace f4m_141e0a3b0

// @f4 0x141e0a3c0
namespace f4m_141e0a3c0 {
struct Obj_141e0a3c0
{
    void* FUN_141e0a3c0();
};

void* Obj_141e0a3c0::FUN_141e0a3c0()
{
    return this;
}
}   // namespace f4m_141e0a3c0

// @f4 0x141e0a3d0
namespace f4m_141e0a3d0 {
// src: PC_PDB_2019 0x141e0a3d0
namespace hclTransformSetUsage {
class TransformTracker {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hclTransformSetUsage::TransformTracker::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e0a3d0

// @f4 0x141e0a3e0
namespace f4m_141e0a3e0 {
// src: PC_PDB_2019 0x141e0a3e0
class hclTransformSetUsage {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclTransformSetUsage::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e0a3e0

// @f4 0x141e0a3f0
namespace f4m_141e0a3f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141e0a3f0(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141e0a3f0

// @f4 0x141e0a430
namespace f4m_141e0a430 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141db22b0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141e0a430(void* self, uint32_t flags) {
    FUN_141db22b0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141e0a430

// @f4 0x141e0a490
namespace f4m_141e0a490 {
void FUN_1416a3fb0(void* object);

void FUN_141e0a490(void* object)
{
    if (object != 0)
        FUN_1416a3fb0(object);
}
}   // namespace f4m_141e0a490

// @f4 0x141e0a4b0
namespace f4m_141e0a4b0 {
void FUN_1416a3fc0();

void FUN_141e0a4b0(void)
{
    FUN_1416a3fc0();
    return;
}
}   // namespace f4m_141e0a4b0

// @f4 0x141e0a4c0
namespace f4m_141e0a4c0 {
extern uint32_t DAT_145b02960;
extern void* DAT_142c175d0;

struct TaskContext_141e0a4c0
{
    uint8_t unk00[0x58];
    void* dispatcher;              
};

struct TaskDispatcher_141e0a4c0
{
    virtual void unk00();
    virtual void unk08();
    virtual void submit(void* task, uint32_t flags) = 0;
};

void FUN_141e0a4c0(void* task)
{
    if (task == 0)
        return;

    void* tls = ((void* (*)(uint32_t))DAT_142c175d0)(DAT_145b02960);
    TaskContext_141e0a4c0* context = (TaskContext_141e0a4c0*)tls;
    TaskDispatcher_141e0a4c0* dispatcher = (TaskDispatcher_141e0a4c0*)context->dispatcher;
    dispatcher->submit(task, 0x100);
}
}   // namespace f4m_141e0a4c0

// @f4 0x141e0a500
namespace f4m_141e0a500 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1416a3fc0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141e0a500(void* self, uint32_t flags) {
    FUN_1416a3fc0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x100);
    }
    return self;
}
}   // namespace f4m_141e0a500

// @f4 0x141e0a600
namespace f4m_141e0a600 {
extern "C" uint32_t DAT_145b02960;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 DAT_142db9ea0;
extern "C" const __m128 DAT_142db9eb0;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_141e0a600 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x141e0a600
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f q0; q0.setSubMul(d0, e0, t.getComponent<0>());
            hkVector4f q1; q1.setSubMul(d1, e1, t.getComponent<1>());
            hkVector4f q2; q2.setSubMul(d2, e2, t.getComponent<2>());

            hkSimdFloat32 l1 = q1.dot<3>(q1);
            hkSimdFloat32 l0 = q0.dot<3>(q0);
            hkVector4f q01; q01.setSelect(l0.less(l1), q0, q1);
            hkSimdFloat32 lb = q01.dot<3>(q01);
            hkSimdFloat32 l2 = q2.dot<3>(q2);
            q01.setSelect(lb.less(l2), q01, q2);
            closest.m_quad = _mm_sub_ps((&p.m_quad)[0], q01.m_quad);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(DAT_142db9eb0, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(DAT_142db9ea0, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_141e0a600
}   // namespace f4m_141e0a600
