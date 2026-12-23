// src/f4staging/f4blk_141cc0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141cc9860
namespace f4m_141cc9860 {
class BSOcclusionBox;

bool FUN_141cc9860(const BSOcclusionBox*)
{
    return false;
}
}   // namespace f4m_141cc9860

// @f4 0x141cc9870
namespace f4m_141cc9870 {
class BSOcclusionBox;

bool FUN_141cc9870(const BSOcclusionBox*)
{
    return true;
}
}   // namespace f4m_141cc9870

// @f4 0x141cc9880
namespace f4m_141cc9880 {
extern "C" const unsigned char DAT_142e2f2c8[];
extern "C" void FUN_141b94ee0(void* object);

struct __declspec(align(4)) NiPoint3
{
    float x;
    float y;
    float z;
};

struct __declspec(align(8)) NiPoint3A : NiPoint3
{
};

union __declspec(align(16)) NiPoint4
{
    __m128 v;
    float m_pt[4];
};

struct __declspec(align(16)) NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

enum BSMBCullResult  // src: PDB 1.10.155
{
    BS_CULL_UNTESTED = 0,
};

struct __declspec(align(16)) BSOcclusionShape  // src: PDB 1.10.155
{
    const void* __vftable;      // 0x00
    unsigned int m_uiRefCount;  // 0x08
    NiPoint3A kCenter;          // 0x10
    NiMatrix3 kRotation;        // 0x20
    BSMBCullResult kCullResult; // 0x50
    bool bDirtyVertices;        // 0x54
};

BSOcclusionShape* FUN_141cc9880(  // src: PDB 1.10.155 BSOcclusionShape::BSOcclusionShape
    BSOcclusionShape* pThis,
    const NiPoint3* arCenter,
    const NiMatrix3* arRotation)
{
    FUN_141b94ee0(pThis);
    pThis->__vftable = DAT_142e2f2c8;
    static_cast<NiPoint3&>(pThis->kCenter) = *arCenter;
    _mm_store_ps(pThis->kRotation.m_pEntry[0].m_pt, _mm_load_ps(arRotation->m_pEntry[0].m_pt));
    _mm_store_ps(pThis->kRotation.m_pEntry[1].m_pt, _mm_load_ps(arRotation->m_pEntry[1].m_pt));
    _mm_store_ps(pThis->kRotation.m_pEntry[2].m_pt, _mm_load_ps(arRotation->m_pEntry[2].m_pt));
    pThis->bDirtyVertices = true;
    pThis->kCullResult = BS_CULL_UNTESTED;
    return pThis;
}
}   // namespace f4m_141cc9880

// @f4 0x141cc98f0
namespace f4m_141cc98f0 {
struct OcclusionGeometry
{
    virtual ~OcclusionGeometry();
};

extern const void* DAT_142e30a18[];
extern const void* DAT_142c4cc38[];
extern volatile long DAT_145c08e70;

struct OcclusionBox
{
    const void* const* dispatch;
    uint32_t references;
    uint8_t occlusionState[0x1c0];
    OcclusionGeometry* geometry;

    void FUN_141cc98f0();
};

void OcclusionBox::FUN_141cc98f0()
{
    dispatch = DAT_142e30a18;
    delete geometry;
    dispatch = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_141cc98f0

// @f4 0x141cc9930
namespace f4m_141cc9930 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x1c8];
    Object2* m1d0; // +0x1d0
};

struct Object2
{
    virtual void* vf0(int);
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e30a18[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);

void* FUN_141cc9930(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e30a18;
    if (apArg1->m1d0 != 0)
    {
        apArg1->m1d0->vf0(1);
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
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
}   // namespace f4m_141cc9930

// @f4 0x141cc99f0
namespace f4m_141cc99f0 {
struct NiRTTI;
extern const NiRTTI DAT_146098da0;

class BSOcclusionBox {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSOcclusionBox::GetRTTI() const
{
    return &DAT_146098da0;
}
}   // namespace f4m_141cc99f0

// @f4 0x141cc9a00
namespace f4m_141cc9a00 {
// A global singleton instance.
extern char DAT_146098c20[];

// Returns the global instance at DAT_146098c20.
void* FUN_141cc9a00()
{
    return DAT_146098c20;
}
}   // namespace f4m_141cc9a00

// @f4 0x141cc9a10
namespace f4m_141cc9a10 {
// FUN_141cc9a10: BSOcclusionPlane, virtual function slot 26 (RTTI).
// Clone an occlusion plane: allocate and construct a new one, copy the
// source data into it, then carry over the pointer field and set the flag.

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

void FUN_141b0f450(void* manager, BSSpinLock* lock);
void* FUN_141b0efd0(void* manager, uint32_t size, uint32_t align, bool aligned);
void* FUN_141cc9af0(void* object);
void FUN_141cbee50(void* self, void* object, void* arg);

struct BSOcclusionPlane {
    char pad[0x54];
    bool enabled;
    char pad2[0xb];
    void* link;
};

void* FUN_141cc9a10(BSOcclusionPlane* self, void* arg)
{
    if (DAT_1438cce00.owningThread != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(DAT_1438cc980, 0x130, 0x10, true);
    BSOcclusionPlane* result;
    if (storage)
        result = static_cast<BSOcclusionPlane*>(FUN_141cc9af0(storage));
    else
        result = 0;

    FUN_141cbee50(self, result, arg);
    void* link = self->link;
    result->link = link;
    result->enabled = true;
    return result;
}
}   // namespace f4m_141cc9a10

// @f4 0x141cc9ab0
namespace f4m_141cc9ab0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Arg1
{
	char pad00[0x54];
	unsigned char u54;
	char pad55[0xb];
	unsigned __int64 u60;
};

void FUN_141cbee50();

void FUN_141cc9ab0(Object* apThis, Arg1* apArg1)
{
	FUN_141cbee50();
	unsigned __int64 v0 = apThis->u60;
	apArg1->u54 = 1;
	apArg1->u60 = v0;
}
}   // namespace f4m_141cc9ab0

// @f4 0x141cc9fa0
namespace f4m_141cc9fa0 {
extern "C" void FUN_141cc9d20(void* self);
extern "C" void* DAT_142c18048;

extern "C" int FUN_141cc9fa0(void* self, void* dest)
{
    FUN_141cc9d20(self);
    return reinterpret_cast<int(__cdecl*)(void*, size_t, const void*, size_t)>(DAT_142c18048)(dest, 0x30, reinterpret_cast<uint8_t*>(self) + 0xD8, 0x30);
}
}   // namespace f4m_141cc9fa0

// @f4 0x141cc9fe0
namespace f4m_141cc9fe0 {
struct Point3
{
	float x;
	float y;
	float z;

	Point3 operator-(const Point3& other) const
	{
		Point3 result;
		result.x = x - other.x;
		result.y = y - other.y;
		result.z = z - other.z;
		return result;
	}
};

struct CornerShape
{
	char pad00[0xd8];
	Point3 corners[4];	// d8

	void FUN_141cc9d20(Point3* out, const Point3& origin);
	void FUN_141cc9fe0(Point3* out, const Point3& origin);
};

// Refreshes the shape, then writes its four corners relative to origin.
void CornerShape::FUN_141cc9fe0(Point3* out, const Point3& origin)
{
	FUN_141cc9d20(out, origin);
	out[0] = corners[0] - origin;
	out[1] = corners[1] - origin;
	out[2] = corners[2] - origin;
	out[3] = corners[3] - origin;
}
}   // namespace f4m_141cc9fe0
