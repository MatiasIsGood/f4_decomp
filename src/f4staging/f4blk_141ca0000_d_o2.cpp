// src/f4staging/f4blk_141ca0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>
#include "NiTransform.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141cad5c0
namespace f4m_141cad5c0 {
class NiPoint3 {
public:
    float x, y, z;

    float Dot(const NiPoint3& point) const {
        return x * point.x + y * point.y + z * point.z;
    }
};

class NiPlane {
public:
    enum Side { OnPlane, Positive, Negative };

    Side WhichSide(const NiPoint3& point) const {
        const float distance = normal.Dot(point) - constant;
        if (!(distance >= 0.0f))
            return Negative;
        if (distance > 0.0f)
            return Positive;
        return OnPlane;
    }

private:
    NiPoint3 normal;
    float constant;
};

class NiFrustumPlanes {
public:
    NiPlane planes[6];
    unsigned int activePlanes;
};

struct BoxCorner {
    NiPoint3 point;
};

struct BSMultiBoundAABB {
    virtual ~BSMultiBoundAABB();
    unsigned char shapeBase[0x18];
    NiPoint3 center;
    unsigned int centerPadding;
    NiPoint3 halfExtents;
};

struct BSMultiBoundOBB : BSMultiBoundAABB {
    virtual bool WithinFrustum(const NiFrustumPlanes& frustum) const;
};

void GetOrientedBoxCorners(const BSMultiBoundOBB& bound, BoxCorner* corners);

// src: PC_PDB_2019 0x141cad5c0
bool BSMultiBoundOBB::WithinFrustum(const NiFrustumPlanes& frustum) const {
    BoxCorner corners[8];
    GetOrientedBoxCorners(*this, corners);

    bool visible = true;
    unsigned int planeBit = 1;
    int cornerStep = 1;
    int firstCorner = 0;
    uint32_t depthBits;
    std::memcpy(&depthBits, &halfExtents.z, sizeof(depthBits));
    if (depthBits == 0) {
        cornerStep = 2;
        firstCorner = 1;
    }
    const int64_t start = firstCorner;
    const int64_t step = cornerStep;
    for (int plane = 0; plane < 6 && visible; ++plane, planeBit <<= 1) {
        if (frustum.activePlanes & planeBit) {
            bool allOutside = true;
            for (int64_t corner = start; corner < 8 && allOutside; corner += step)
                allOutside = frustum.planes[plane].WhichSide(corners[corner].point) == NiPlane::Negative;
            visible = !allOutside;
        }
    }
    return visible;
}
}   // namespace f4m_141cad5c0

// @f4 0x141cad790
namespace f4m_141cad790 {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3() {}
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
};

enum PlaneSide
{
    NO_SIDE,
    POSITIVE_SIDE,
    NEGATIVE_SIDE
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;

    PlaneSide WhichSide(const NiPoint3& kPoint) const
    {
        float fDistance = m_kNormal * kPoint - m_fConstant;
        if (!(fDistance >= 0.0f))
            return NEGATIVE_SIDE;
        return fDistance > 0.0f ? POSITIVE_SIDE : NO_SIDE;
    }
};

class BSMultiBoundOBB
{
public:
    virtual bool IntersectPlane(const NiPlane& aPlane) const;
    void GetVertices(NiPoint3* apVertices) const;
};

// src: PC_PDB_2019 0x141cad790
bool BSMultiBoundOBB::IntersectPlane(const NiPlane& aPlane) const
{
    NiPoint3 kboxpoints[8];
    GetVertices(kboxpoints);
    PlaneSide eFirstSide = aPlane.WhichSide(kboxpoints[0]);
    for (int i = 1; i < 8; ++i)
    {
        PlaneSide eSide = aPlane.WhichSide(kboxpoints[i]);
        if (eSide != eFirstSide)
            return true;
    }
    return false;
}
}   // namespace f4m_141cad790

// @f4 0x141cada30
namespace f4m_141cada30 {
class BSMultiBoundOBB;

struct VTable_141cada30
{
    void* unk00[0x30];
    void (*transform)(BSMultiBoundOBB* object, NiPoint3A* point);
};

class BSMultiBoundOBB
{
public:
    virtual bool MoveToWorld(const NiTransform& akWorld);

    uint8_t unk08[0x18];
    NiPoint3A Center;
    NiPoint3A HalfExtents;
    NiMatrix3 Axis;
};

struct Splat3_141cada30
{
    __m128 x;
    __m128 y;
    __m128 z;
};

struct Tail_141cada30
{
    float y;
    float z;
    float w;
    const Tail_141cada30& operator=(const NiPoint4& t) { y = t.v.y; z = t.v.z; w = t.v.w; return *this; }
};

// src: PC_PDB_2019 0x141cada30
bool BSMultiBoundOBB::MoveToWorld(const NiTransform& arg)
{
    __m128 v = _mm_load_ps(&Center.x);
    __m128 t = _mm_load_ps(&arg.m_Translate.x);

    __m128 vy = _mm_shuffle_ps(v, v, 0x55);
    __m128 vx = _mm_shuffle_ps(v, v, 0x00);
    __m128 vz = _mm_shuffle_ps(v, v, 0xaa);

    vy = _mm_mul_ps(vy, _mm_load_ps(&arg.m_Rotate.m_pEntry[1].v.x));
    vx = _mm_mul_ps(vx, _mm_load_ps(&arg.m_Rotate.m_pEntry[0].v.x));
    vz = _mm_mul_ps(vz, _mm_load_ps(&arg.m_Rotate.m_pEntry[2].v.x));

    vy = _mm_add_ps(vy, vx);
    vy = _mm_add_ps(vy, vz);
    __m128 scaleValue = _mm_shuffle_ps(t, t, 0xff);
    vy = _mm_mul_ps(vy, scaleValue);
    vy = _mm_add_ps(vy, t);

    __m128 result = vy;
    VTable_141cada30* vtable = *reinterpret_cast<VTable_141cada30**>(this);
    vtable->transform(this, reinterpret_cast<NiPoint3A*>(&result));

    __m128 scale = _mm_set_ps1(arg.m_fScale);
    __m128 scaled = _mm_load_ps(&HalfExtents.x);
    scaled = _mm_mul_ps(scaled, scale);
    _mm_store_ss(&HalfExtents.x, scaled);
    __m128 scaledY = _mm_shuffle_ps(scaled, scaled, 0x55);
    __m128 scaledZ = _mm_shuffle_ps(scaled, scaled, 0xaa);
    _mm_store_ss(&HalfExtents.y, scaledY);
    _mm_store_ss(&HalfExtents.z, scaledZ);

    __m128 c0 = _mm_load_ps(&Axis.m_pEntry[0].v.x);
    __m128 c1 = _mm_load_ps(&Axis.m_pEntry[1].v.x);
    __m128 a0 = _mm_load_ps(&arg.m_Rotate.m_pEntry[0].v.x);
    __m128 a1 = _mm_load_ps(&arg.m_Rotate.m_pEntry[1].v.x);
    __m128 a2 = _mm_load_ps(&arg.m_Rotate.m_pEntry[2].v.x);

    Splat3_141cada30 sp0 = { _mm_shuffle_ps(c0, c0, 0x00), _mm_shuffle_ps(c0, c0, 0x55), _mm_shuffle_ps(c0, c0, 0xaa) };
    __m128 c0x = sp0.x;
    __m128 c0y = sp0.y;
    __m128 c0z = sp0.z;
    __m128 c1y = _mm_shuffle_ps(c1, c1, 0x55);
    __m128 c1x = _mm_shuffle_ps(c1, c1, 0x00);
    c0x = _mm_mul_ps(c0x, a0);
    c1y = _mm_mul_ps(c1y, a1);
    c0z = _mm_mul_ps(c0z, a2);
    c0y = _mm_mul_ps(c0y, a1);
    __m128 new0 = _mm_add_ps(c0y, c0x);
    __m128 c1z = _mm_shuffle_ps(c1, c1, 0xaa);
    new0 = _mm_add_ps(new0, c0z);
    __m128 c2 = _mm_load_ps(&Axis.m_pEntry[2].v.x);
    _mm_store_ss(&Axis.m_pEntry[0].v.x, new0);
    c1x = _mm_mul_ps(c1x, a0);
    c1z = _mm_mul_ps(c1z, a2);
    __m128 new1 = _mm_add_ps(c1y, c1x);
    __m128 c2x = _mm_shuffle_ps(c2, c2, 0x00);
    new1 = _mm_add_ps(new1, c1z);
    __m128 c2y = _mm_shuffle_ps(c2, c2, 0x55);
    c2x = _mm_mul_ps(c2x, a0);
    __m128 c2z = _mm_shuffle_ps(c2, c2, 0xaa);
    _mm_store_ss(&Axis.m_pEntry[1].v.x, new1);
    c2z = _mm_mul_ps(c2z, a2);
    c2y = _mm_mul_ps(c2y, a1);
    __m128 new2 = _mm_add_ps(c2y, c2x);
    __m128 new0Y = _mm_shuffle_ps(new0, new0, 0x55);
    new2 = _mm_add_ps(new2, c2z);
    __m128 new0Z = _mm_shuffle_ps(new0, new0, 0xaa);
    __m128 new0W = _mm_shuffle_ps(new0, new0, 0xff);
    NiPoint4 tmp0;
    _mm_store_ps(&tmp0.v.x, new0);
    *reinterpret_cast<Tail_141cada30*>(&Axis.m_pEntry[0].v.y) = tmp0;

    __m128 new1Y = _mm_shuffle_ps(new1, new1, 0x55);
    __m128 new1Z = _mm_shuffle_ps(new1, new1, 0xaa);
    __m128 new1W = _mm_shuffle_ps(new1, new1, 0xff);
    _mm_store_ss(&Axis.m_pEntry[1].v.y, new1Y);
    _mm_store_ss(&Axis.m_pEntry[1].v.z, new1Z);
    _mm_store_ss(&Axis.m_pEntry[1].v.w, new1W);

    __m128 new2Y = _mm_shuffle_ps(new2, new2, 0x55);
    _mm_store_ss(&Axis.m_pEntry[2].v.x, new2);
    __m128 new2Z = _mm_shuffle_ps(new2, new2, 0xaa);
    __m128 new2W = _mm_shuffle_ps(new2, new2, 0xff);
    _mm_store_ss(&Axis.m_pEntry[2].v.y, new2Y);
    _mm_store_ss(&Axis.m_pEntry[2].v.z, new2Z);
    _mm_store_ss(&Axis.m_pEntry[2].v.w, new2W);

    return true;
}
}   // namespace f4m_141cada30

// @f4 0x141cadbd0
namespace f4m_141cadbd0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c5b1d8[];
void FUN_141b0f450(void*, void*);
void FUN_141cabc10(Result1*);

Result1* FUN_141cadbd0()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x70, 0x10, true));
	if (r1)
	{
	FUN_141cabc10(r1);
	r1->pVtable = DAT_142c5b1d8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cadbd0

// @f4 0x141cadd00
namespace f4m_141cadd00 {
class BSXFlags;

BSXFlags* FUN_141cadd00(BSXFlags* self)
{
    return self;
}
}   // namespace f4m_141cadd00

// @f4 0x141cadd10
namespace f4m_141cadd10 {
void FUN_141bb5540();

void FUN_141cadd10(void)
{
    FUN_141bb5540();
    return;
}
}   // namespace f4m_141cadd10

// @f4 0x141cadd20
namespace f4m_141cadd20 {
void FUN_141bb5570();

void FUN_141cadd20(void)
{
    FUN_141bb5570();
    return;
}
}   // namespace f4m_141cadd20

// @f4 0x141cadd30
namespace f4m_141cadd30 {
void FUN_141bb55c0();

void FUN_141cadd30(void)
{
    FUN_141bb55c0();
    return;
}
}   // namespace f4m_141cadd30

// @f4 0x141cadd40
namespace f4m_141cadd40 {
unsigned char FUN_141bb55d0();

bool FUN_141cadd40()
{
    unsigned char result = FUN_141bb55d0();
    return result == 0;
}
}   // namespace f4m_141cadd40

// @f4 0x141cadd60
namespace f4m_141cadd60 {
void FUN_141bb55e0();

void FUN_141cadd60(void)
{
    FUN_141bb55e0();
    return;
}
}   // namespace f4m_141cadd60

// @f4 0x141cadd70
namespace f4m_141cadd70 {
void FUN_141bb5630();

void FUN_141cadd70(void)
{
    FUN_141bb5630();
    return;
}
}   // namespace f4m_141cadd70

// @f4 0x141cadd80
namespace f4m_141cadd80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
};

extern int DAT_1438cce00;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142e2eb88[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_145fff0f8[];
Object* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b965e0(Object*);
void* FUN_141b966c0(Object*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

Object* FUN_141cadd80()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result2 = (Object*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x20, 0, 0));
    Object* value6;
    if (result2 != 0)
    {
        FUN_141b965e0(result2);
        result2->m0 = DAT_142e2eb88;
        result2->m18 = 0;
        FUN_141b966c0(result2, DAT_145fff0f8);
        value6 = result2;
    }
    else
    {
        value6 = 0;
    }
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b966c0(value6, DAT_1458d4170);
    return value6;
}
}   // namespace f4m_141cadd80

// @f4 0x141cade40
namespace f4m_141cade40 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
};

extern char DAT_145fff0f8[];
extern void* DAT_142e2eb88[];
void FUN_141b965e0();
void FUN_141b966c0(Object*, void*);

Object* FUN_141cade40(Object* apThis)
{
	FUN_141b965e0();
	apThis->u18 = 0;
	apThis->pVtable = DAT_142e2eb88;
	FUN_141b966c0(apThis, DAT_145fff0f8);
	return apThis;
}
}   // namespace f4m_141cade40

// @f4 0x141cade80
namespace f4m_141cade80 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
};

extern char DAT_145fff0f8[];
extern void* DAT_142e2eb88[];
void FUN_141b965e0();
void FUN_141b966c0(Object*, void*);

Object* FUN_141cade80(Object* apThis, unsigned int auiArg1)
{
	FUN_141b965e0();
	apThis->pVtable = DAT_142e2eb88;
	apThis->u18 = (unsigned int)auiArg1;
	FUN_141b966c0(apThis, DAT_145fff0f8);
	return apThis;
}
}   // namespace f4m_141cade80

// @f4 0x141cadef0
namespace f4m_141cadef0 {
extern char DAT_145fff0f8;

void* FUN_141b97a10(void* object, void* table);

// src: reasoned; FUN_141b97a10 against the global table, or null without an object. Name unknown.
void* FUN_141cadef0(void* object)
{
    if (object) {
        return FUN_141b97a10(object, &DAT_145fff0f8);
    }
    return 0;
}
}   // namespace f4m_141cadef0

// @f4 0x141cadf10
namespace f4m_141cadf10 {
extern unsigned char DAT_145fff0f8[];
void FUN_141b966c0(void*, void*);

void FUN_141cadf10(void* apArg1)
{
    FUN_141b966c0(apArg1, DAT_145fff0f8);
}
}   // namespace f4m_141cadf10

// @f4 0x141cadf30
namespace f4m_141cadf30 {
void FUN_141cadd80();

void FUN_141cadf30(void)
{
    FUN_141cadd80();
    return;
}
}   // namespace f4m_141cadf30

// @f4 0x141cadf40
namespace f4m_141cadf40 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
};

extern void* DAT_142e16748[];
void FUN_141b965e0();

Object* FUN_141cadf40(Object* apThis, unsigned int auiArg1)
{
	FUN_141b965e0();
	apThis->u18 = (unsigned int)auiArg1;
	apThis->pVtable = DAT_142e16748;
	return apThis;
}
}   // namespace f4m_141cadf40

// @f4 0x141cadf70
namespace f4m_141cadf70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b96670(void* object);

// src: RTTI (NiIntegerExtraData, vtable slot 0 is its scalar deleting destructor)
class NiIntegerExtraData
{
public:
	virtual ~NiIntegerExtraData() { FUN_141b96670(this); }

	void* FUN_141cadf70(unsigned int flags);
};

void* NiIntegerExtraData::FUN_141cadf70(unsigned int flags)
{
	this->NiIntegerExtraData::~NiIntegerExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141cadf70

// @f4 0x141cadfd0
namespace f4m_141cadfd0 {
struct NiRTTI;
extern const NiRTTI DAT_145fff0e8;

class BSXFlags {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSXFlags::GetRTTI() const
{
    return &DAT_145fff0e8;
}
}   // namespace f4m_141cadfd0

// @f4 0x141cadfe0
namespace f4m_141cadfe0 {
class BSXFlags;

bool FUN_141cadfe0(const BSXFlags*)
{
    return true;
}
}   // namespace f4m_141cadfe0

// @f4 0x141cadff0
namespace f4m_141cadff0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class NiCloningProcess_141cadff0;

class BSValueNodeBase_FUN_141cd4710
{
public:
    BSValueNodeBase_FUN_141cd4710() throw();
    virtual ~BSValueNodeBase_FUN_141cd4710() throw();

    char pad08[0x140 - 0x8];
};

struct ValueData_141cadff0
{
    ValueData_141cadff0() : type(0), ptr(0) {}
    uint8_t type;
    uint32_t value;
    void* ptr;
};

// src: RTTI (vtable ??_7BSValueNode@@6B@)
class BSValueNode : public BSValueNodeBase_FUN_141cd4710
{
public:
    BSValueNode() throw()
    {
        data.value = 0;
        data.type = 0;
    }
    virtual ~BSValueNode() throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0x10, true);
    }

    void v1(); void v2(); void v3(); void v4(); void v5(); void v6(); void v7(); void v8(); void v9();
    void v10(); void v11(); void v12(); void v13(); void v14(); void v15(); void v16(); void v17();
    void v18(); void v19(); void v20(); void v21(); void v22(); void v23(); void v24(); void v25();

    void FUN_141cae0b0(BSValueNode* clone, NiCloningProcess_141cadff0* process) throw();
    BSValueNode* FUN_141cadff0(NiCloningProcess_141cadff0* process);

    ValueData_141cadff0 data;
};

BSValueNode* BSValueNode::FUN_141cadff0(NiCloningProcess_141cadff0* process)
{
    BSValueNode* clone = new BSValueNode();
    FUN_141cae0b0(clone, process);
    return clone;
}
}   // namespace f4m_141cadff0
