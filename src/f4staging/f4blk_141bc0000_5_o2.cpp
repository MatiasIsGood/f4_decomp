// src/f4staging/f4blk_141bc0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141bc5080
namespace f4m_141bc5080 {
struct Arg1;

struct Member150_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x150];
	Member150_Arg1 k150;
};

void FUN_141bc9d70();
void FUN_141b9bcb0(void*, void*, unsigned __int64);

void FUN_141bc5080(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	FUN_141bc9d70();
	FUN_141b9bcb0(&apArg1->k150, &apArg1->k150, auiArg2);
}
}   // namespace f4m_141bc5080

// @f4 0x141bc50c0
namespace f4m_141bc50c0 {
extern "C" void FUN_141bc9d80(void* self);

struct VTable_141bc50c0 {
    uint64_t unk_field_1[27];
    void* slot_d8;
};

struct Object_141bc50c0 {
    uint64_t unk_field_2[42];
    VTable_141bc50c0* vtable;
};

extern "C" void FUN_141bc50c0(Object_141bc50c0* self, void* arg)
{
    FUN_141bc9d80(self);
    VTable_141bc50c0* vt = self->vtable;
    void* fn = vt->slot_d8;
    reinterpret_cast<void (*)(void*, void*)>(fn)(reinterpret_cast<uint8_t*>(self) + 0x150, arg);
}
}   // namespace f4m_141bc50c0

// @f4 0x141bc5100
namespace f4m_141bc5100 {
void FUN_141bc9d90();

void FUN_141bc5100(void)
{
    FUN_141bc9d90();
    return;
}
}   // namespace f4m_141bc5100

// @f4 0x141bc5110
namespace f4m_141bc5110 {
void FUN_141bc9da0();

void FUN_141bc5110(void)
{
    FUN_141bc9da0();
    return;
}
}   // namespace f4m_141bc5110

// @f4 0x141bc5120
namespace f4m_141bc5120 {
extern "C" void FUN_141bc9db0(void* self);

struct Cls_141bc5120 {
    uint8_t unk00[0x150];
    void* vtable;
};

extern "C" void FUN_141bc5120(Cls_141bc5120* self, void* arg)
{
    FUN_141bc9db0(self);
    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x150);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(vtbl[0x1e]);
    fn(reinterpret_cast<uint8_t*>(self) + 0x150, arg);
}
}   // namespace f4m_141bc5120

// @f4 0x141bc5160
namespace f4m_141bc5160 {
void FUN_141bc9dc0();

void FUN_141bc5160(void)
{
    FUN_141bc9dc0();
    return;
}
}   // namespace f4m_141bc5160

// @f4 0x141bc5170
namespace f4m_141bc5170 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141bc5170
{
    explicit ScopedMemoryContext_141bc5170(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141bc5170() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// base class: ctor at 0x141bca4a0
class BSTriShape_FUN_141bca4a0
{
public:
    BSTriShape_FUN_141bca4a0() throw();
    virtual ~BSTriShape_FUN_141bca4a0() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0x10, true);
    }

    char data08[0x150 - 0x8];
};

// segment data member: ctor at 0x141b9c4b0
struct Segments_FUN_141b9c4b0
{
    Segments_FUN_141b9c4b0() throw();

    char data[0x40];
};

// src: RTTI
class BSSegmentedTriShape : public BSTriShape_FUN_141bca4a0
{
public:
    virtual ~BSSegmentedTriShape() throw();

    Segments_FUN_141b9c4b0 segments;    // 0x150
};

BSSegmentedTriShape* FUN_141bc5170()
{
    ScopedMemoryContext_141bc5170 context(0x3b);
    return new BSSegmentedTriShape;
}
}   // namespace f4m_141bc5170

// @f4 0x141bc52e0
namespace f4m_141bc52e0 {
struct Member150
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x148];
	Member150 k150;
};
extern void* DAT_142e18098[];
void FUN_141b9c620(void* apThis);
void FUN_141bca470(Object* apThis);

void FUN_141bc52e0(Object* apThis)
{
	apThis->pVtable = DAT_142e18098;
	FUN_141b9c620(&apThis->k150);
	FUN_141bca470(apThis);
}
}   // namespace f4m_141bc52e0

// @f4 0x141bc5390
namespace f4m_141bc5390 {
struct Member150
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x148];
	Member150 k150;
};
void FUN_141bca4a0(Object* apThis);
extern void* DAT_142e18098[];
void FUN_141b9c4b0(void* apThis);

Object* FUN_141bc5390(Object* apThis)
{
	FUN_141bca4a0(apThis);
	apThis->pVtable = DAT_142e18098;
	FUN_141b9c4b0(&apThis->k150);
	return apThis;
}
}   // namespace f4m_141bc5390

// @f4 0x141bc5400
namespace f4m_141bc5400 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x148];
    unsigned char m150; // +0x150
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e18098[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141b9c620(void*, int);
void* FUN_141bca470(void*);

void* FUN_141bc5400(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e18098;
    FUN_141b9c620(&apArg1->m150, apArg2);
    FUN_141bca470(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bc5400

// @f4 0x141bc5480
namespace f4m_141bc5480 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x120.  src: reasoned name
struct Holder {
    char unknown000[0x120];
    RefObject* object;

    void FUN_141bc5480(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_141bc5480(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141bc5480

// @f4 0x141bc54c0
namespace f4m_141bc54c0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a2e0;

class BSSegmentedTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSegmentedTriShape::GetRTTI() const
{
    return &DAT_145c0a2e0;
}
}   // namespace f4m_141bc54c0

// @f4 0x141bc54d0
namespace f4m_141bc54d0 {
struct Obj { char m_pad[1]; };
Obj* FUN_141bc54d0(Obj* self) { return (Obj*)((char*)self + 0x150); }
}   // namespace f4m_141bc54d0

// @f4 0x141bc54e0
namespace f4m_141bc54e0 {
class BSSegmentedTriShape;

int FUN_141bc54e0(const BSSegmentedTriShape*)
{
    return 0;
}
}   // namespace f4m_141bc54e0

// @f4 0x141bc54f0
namespace f4m_141bc54f0 {
class BSSegmentedTriShape;

BSSegmentedTriShape* FUN_141bc54f0(BSSegmentedTriShape* self)
{
    return self;
}
}   // namespace f4m_141bc54f0

// @f4 0x141bc5500
namespace f4m_141bc5500 {
class BSSegmentedTriShape;

BSSegmentedTriShape* FUN_141bc5500(BSSegmentedTriShape* self)
{
    return self;
}
}   // namespace f4m_141bc5500

// @f4 0x141bc5510
namespace f4m_141bc5510 {
class BSSegmentedTriShape;

BSSegmentedTriShape* FUN_141bc5510(BSSegmentedTriShape* self)
{
    return self;
}
}   // namespace f4m_141bc5510

// @f4 0x141bc5520
namespace f4m_141bc5520 {
class BSSegmentedTriShape;

BSSegmentedTriShape* FUN_141bc5520(BSSegmentedTriShape* self)
{
    return self;
}
}   // namespace f4m_141bc5520

// @f4 0x141bc5530
namespace f4m_141bc5530 {
extern void* DAT_145c0a2f0;
void* FUN_141b8fa80();

void FUN_141bc5530()
{
    DAT_145c0a2f0 = FUN_141b8fa80();
}
}   // namespace f4m_141bc5530

// @f4 0x141bc5550
namespace f4m_141bc5550 {
extern void* DAT_145c0a2f0;
void FUN_141b3d920(void*);

void FUN_141bc5550()
{
    FUN_141b3d920(DAT_145c0a2f0);
    DAT_145c0a2f0 = 0;
}
}   // namespace f4m_141bc5550

// @f4 0x141bc5580
namespace f4m_141bc5580 {
extern const unsigned* DAT_145c0a2f0;

struct MeshNormal
{
    float x, y, z;

    float InverseLength() const
    {
        union FloatBits { float value; unsigned bits; } length;
        length.value = x * x + y * y + z * z;
        if (length.bits == 0)
            return 0.0f;

        short exponent = static_cast<short>((length.bits >> 23) - 127);
        unsigned mantissa = length.bits & 0x7fffff;
        if (exponent & 1)
            mantissa |= 0x800000;
        unsigned index = mantissa >> 16;
        int half = exponent >> 1;
        unsigned rootExponent = static_cast<unsigned>((half + 127) << 23);
        length.bits = DAT_145c0a2f0[index] | rootExponent;
        return 1.0f / length.value;
    }

    void Normalize()
    {
        float scale = InverseLength();
        x *= scale;
        y *= scale;
        z *= scale;
    }
};

// src: triangle geometry callers and the shared square-root table
void NormalizeMeshNormals(MeshNormal* normals, unsigned count, unsigned stride)
{
    for (unsigned i = 0; i < count; ++i) {
        normals->Normalize();
        normals = reinterpret_cast<MeshNormal*>(reinterpret_cast<char*>(normals) + stride);
    }
}
}   // namespace f4m_141bc5580

// @f4 0x141bc5950
namespace f4m_141bc5950 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3 operator*(float scale) const
    {
        return NiPoint3(x * scale, y * scale, z * scale);
    }

    static void PointsEqualFloatTimesPoints(NiPoint3* __restrict result, float scale,
                                            const NiPoint3* __restrict points, unsigned int count);
};

inline NiPoint3 operator*(float scale, const NiPoint3& point)
{
    return point * scale;
}

// src: reasoned name (scales each point in the input array)
void NiPoint3::PointsEqualFloatTimesPoints(NiPoint3* __restrict result, float scale,
                                           const NiPoint3* __restrict points, unsigned int count)
{
    for (unsigned int i = 0; i < count; ++i) {
        result[i] = scale * points[i];
    }
}
}   // namespace f4m_141bc5950

// @f4 0x141bc5ab0
namespace f4m_141bc5ab0 {
class NiPoint3
{
public:
    float x;  // +0x0
    float y;  // +0x4
    float z;  // +0x8

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    static void PointsPlusEqualFloatTimesPoints(NiPoint3* pkDst, float f, const NiPoint3* pkSrc, unsigned int uiVerts);
};

inline NiPoint3 operator*(float fScalar, const NiPoint3& pt)
{
    return NiPoint3(fScalar * pt.x, fScalar * pt.y, fScalar * pt.z);
}

// src: PC_PDB_2019 0x141bc5ab0
void NiPoint3::PointsPlusEqualFloatTimesPoints(NiPoint3* pkDst, float f, const NiPoint3* pkSrc, unsigned int uiVerts)
{
    for (unsigned int i = 0; i < uiVerts; i++)
    {
        pkDst[i] += f * pkSrc[i];
    }
}
}   // namespace f4m_141bc5ab0

// @f4 0x141bc5c60
namespace f4m_141bc5c60 {
struct BlendPoint {
    float x, y, z;

    BlendPoint(float a, float b, float c) : x(a), y(b), z(c) {}

    BlendPoint& operator=(const BlendPoint& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    BlendPoint operator*(float scale) const
    {
        return BlendPoint(x * scale, y * scale, z * scale);
    }

    BlendPoint operator+(const BlendPoint& rhs) const
    {
        return BlendPoint(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

void FUN_141bc5c60(BlendPoint* points, float weight, const BlendPoint* target, unsigned count)
{
    const float other = 1.0f - weight;
    for (unsigned i = 0; i < count; ++i) {
        points[i] = target[i] * other + points[i] * weight;
    }
}
}   // namespace f4m_141bc5c60

// @f4 0x141bc5ea0
namespace f4m_141bc5ea0 {
extern uint32_t DAT_145c0a36c;

void ShutdownSceneObjectTypes();
void FUN_141bc5ee0();
void FUN_141b3fbd0(void (*initializer)(), void (*shutdown)());

void* FUN_141bc5ea0(void* object)
{
    if (DAT_145c0a36c++ == 0)
        FUN_141b3fbd0(FUN_141bc5ee0, ShutdownSceneObjectTypes);
    return object;
}
}   // namespace f4m_141bc5ea0

// @f4 0x141bc5ee0
namespace f4m_141bc5ee0 {
// Runs once: initialises the scene graph library's subsystems and default values, then registers the creation
// function of every streamable object class by its class name.

class NiObject;

typedef NiObject* (*CreateFunction)();

extern bool DAT_145c0a360;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145c08f50;
extern float DAT_145c08f54;
extern float DAT_145c08f58;
extern float DAT_145c08f5c;

void FUN_141bb74a0();
void FUN_141ba88a0();
void FUN_141bab2f0();
void FUN_141bd2030();
void FUN_141bcf530();
void FUN_141bba390(const char* className, CreateFunction create);
void FUN_141bba480();
NiObject* FUN_141bd91b0();
NiObject* FUN_141bcf900();
NiObject* FUN_141bab230();
NiObject* FUN_141bcfc10();
NiObject* FUN_141bb6e60();
NiObject* FUN_141bd2eb0();
NiObject* FUN_141bb7ae0();
NiObject* FUN_141bd0080();
NiObject* FUN_141bd0440();
NiObject* FUN_141bd0870();
NiObject* FUN_141bac360();
NiObject* FUN_141baa360();
NiObject* FUN_141b98840();
NiObject* FUN_141bd0fa0();
NiObject* FUN_141bc0520();
NiObject* FUN_141bc2ca0();
NiObject* FUN_141b96520();
NiObject* FUN_141bd1460();
NiObject* FUN_141bd18f0();
NiObject* FUN_141bd1fa0();
NiObject* FUN_141bb5650();
NiObject* FUN_141bc46d0();
NiObject* FUN_141bd41f0();
NiObject* FUN_141bd3c40();
NiObject* FUN_141ba86f0();
void FUN_141bb3e50();
NiObject* FUN_141bd38f0();
NiObject* FUN_141bcf470();
NiObject* FUN_141bccdf0();
NiObject* FUN_141bcdf40();
NiObject* FUN_141bcab50();
NiObject* FUN_141bd4940();
NiObject* FUN_141baa010();
NiObject* FUN_141bd4f40();
NiObject* FUN_141ba74e0();
NiObject* FUN_141bd5810();
NiObject* FUN_141bc9dd0();
NiObject* FUN_141bc5170();
NiObject* FUN_141bd5e70();
NiObject* FUN_141bd7550();
NiObject* FUN_141bd6910();
NiObject* FUN_141bd8a10();
NiObject* FUN_141bd80a0();
NiObject* FUN_141bb6520();
NiObject* FUN_141b9c3e0();
void FUN_141bc5530();

void FUN_141bc5ee0()
{
    if (DAT_145c0a360)
        return;
    DAT_145c0a360 = true;
    FUN_141bb74a0();
    FUN_141ba88a0();
    FUN_141bab2f0();
    FUN_141bd2030();
    FUN_141bcf530();
    DAT_145c08f50 = DAT_145c08da0;
    DAT_145c08f54 = DAT_145c08da4;
    DAT_145c08f58 = DAT_145c08da8;
    DAT_145c08f5c = 0.0f;
    FUN_141bba480();
    FUN_141bba390("NiAdditionalGeometryData", FUN_141bd91b0);
    FUN_141bba390("NiAlphaAccumulator", FUN_141bcf900);
    FUN_141bba390("NiAlphaProperty", FUN_141bab230);
    FUN_141bba390("NiAmbientLight", FUN_141bcfc10);
    FUN_141bba390("NiAutoNormalParticles", FUN_141bb6e60);
    FUN_141bba390("NiAutoNormalParticlesData", FUN_141bd2eb0);
    FUN_141bba390("NiBillboardNode", FUN_141bb7ae0);
    FUN_141bba390("NiBinaryExtraData", FUN_141bd0080);
    FUN_141bba390("NiBooleanExtraData", FUN_141bd0440);
    FUN_141bba390("NiBSPNode", FUN_141bd0870);
    FUN_141bba390("NiCamera", FUN_141bac360);
    FUN_141bba390("BSPositionData", FUN_141baa360);
    FUN_141bba390("NiClusterAccumulator", FUN_141bcf900);
    FUN_141bba390("NiCollisionSwitch", FUN_141b98840);
    FUN_141bba390("NiColorExtraData", FUN_141bd0fa0);
    FUN_141bba390("NiDefaultAVObjectPalette", FUN_141bc0520);
    FUN_141bba390("NiDirectionalLight", FUN_141bc2ca0);
    FUN_141bba390("NiExtraData", FUN_141b96520);
    FUN_141bba390("NiFloatExtraData", FUN_141bd1460);
    FUN_141bba390("NiFloatsExtraData", FUN_141bd18f0);
    FUN_141bba390("NiFogProperty", FUN_141bd1fa0);
    FUN_141bba390("NiIntegerExtraData", FUN_141bb5650);
    FUN_141bba390("NiIntegersExtraData", FUN_141bc46d0);
    FUN_141bba390("NiNode", FUN_141b98840);
    FUN_141bba390("NiParticleMeshes", FUN_141bd41f0);
    FUN_141bba390("NiParticleMeshesData", FUN_141bd3c40);
    FUN_141bba390("NiParticles", FUN_141bb6e60);
    FUN_141bba390("NiParticlesData", FUN_141bd2eb0);
    FUN_141bba390("NiPointLight", FUN_141ba86f0);
    FUN_141bb3e50();
    FUN_141bba390("NiRotatingParticles", FUN_141bb6e60);
    FUN_141bba390("NiRotatingParticlesData", FUN_141bd38f0);
    FUN_141bba390("NiShadeProperty", FUN_141bcf470);
    FUN_141bba390("NiSkinData", FUN_141bccdf0);
    FUN_141bba390("NiSkinInstance", FUN_141bcdf40);
    FUN_141bba390("NiSkinPartition", FUN_141bcab50);
    FUN_141bba390("NiSpotLight", FUN_141bd4940);
    FUN_141bba390("NiStringExtraData", FUN_141baa010);
    FUN_141bba390("NiStringsExtraData", FUN_141bd4f40);
    FUN_141bba390("NiSwitchNode", FUN_141ba74e0);
    FUN_141bba390("NiSwitchStringExtraData", FUN_141bd5810);
    FUN_141bba390("NiTriShape", FUN_141bc9dd0);
    FUN_141bba390("BSSegmentedTriShape", FUN_141bc5170);
    FUN_141bba390("NiTriShapeData", FUN_141bd5e70);
    FUN_141bba390("NiTriStrips", FUN_141bd7550);
    FUN_141bba390("NiTriStripsData", FUN_141bd6910);
    FUN_141bba390("BSLODTriShape", FUN_141bd8a10);
    FUN_141bba390("NiVectorExtraData", FUN_141bd80a0);
    FUN_141bba390("BSTriShape", FUN_141bb6520);
    FUN_141bba390("BSGeometrySegmentData", FUN_141b9c3e0);
    FUN_141bc5530();
}
}   // namespace f4m_141bc5ee0
