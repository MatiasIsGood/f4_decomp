// src/f4staging/f4blk_141bf0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141bf0500
namespace f4m_141bf0500 {
struct Object;
struct Arg1;

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	void** pVtable;
	Member8_Object k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	char pad00[0x8];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

extern void* DAT_142e1c038[];
void FUN_141baac60(void*);
void FUN_141bee5c0(Object*, void*);

Object* FUN_141bf0500(Object* apThis, Arg1* apArg1)
{
	apThis->pVtable = DAT_142e1c038;
	FUN_141baac60(&apThis->k8);
	FUN_141bee5c0(apThis, &apArg1->k8);
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	return apThis;
}
}   // namespace f4m_141bf0500

// @f4 0x141bf0550
namespace f4m_141bf0550 {
extern const float DAT_142c4b190;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x141bf0550
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        z = other.z;
        x = other.x;
        y = other.y;
        return *this;
    }
};

// src: PC_PDB_2019 0x141baac60
class NiPlane
{
public:
    NiPlane() throw();

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: RTTI
class __declspec(novtable) NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
};

// src: PC_PDB_2019 0x141bf0550
class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    NiHalfSpaceBV(const NiPoint3& kPoint, const NiPoint3& kNormal);
    virtual ~NiHalfSpaceBV();

private:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
};

// src: PC_PDB_2019 0x141bf0550
NiHalfSpaceBV::NiHalfSpaceBV(const NiPoint3& kPoint, const NiPoint3& kNormal)
    : m_kCenter(kPoint)
{
    NiPlane kPlane;
    __m128 vectorX = _mm_load_ss(&kNormal.x);
    __m128 vectorY = _mm_load_ss(&kNormal.y);
    __m128 vectorZ = _mm_load_ss(&kNormal.z);
    const float dot = _mm_cvtss_f32(vectorX) * kPoint.x + _mm_cvtss_f32(vectorY) * kPoint.y +
                      _mm_cvtss_f32(vectorZ) * kPoint.z;
    const __m128 squareXY = _mm_add_ss(_mm_mul_ss(vectorY, vectorY), _mm_mul_ss(vectorX, vectorX));
    const __m128 square = _mm_add_ss(squareXY, _mm_mul_ss(vectorZ, vectorZ));
    __m128 length = _mm_sqrt_ps(square);
    if (_mm_cvtss_f32(length) > DAT_142c4b190) {
        const __m128 inverseLength = _mm_div_ss(_mm_load_ss(&DAT_142c48d60), length);
        vectorX = _mm_mul_ss(vectorX, inverseLength);
        vectorY = _mm_mul_ss(vectorY, inverseLength);
        vectorZ = _mm_mul_ss(vectorZ, inverseLength);
    } else {
        length = _mm_setzero_ps();
        vectorX = length;
        vectorY = length;
        vectorZ = length;
    }
    kPlane.m_kNormal.x = _mm_cvtss_f32(vectorX);
    kPlane.m_kNormal.y = _mm_cvtss_f32(vectorY);
    kPlane.m_kNormal.z = _mm_cvtss_f32(vectorZ);
    kPlane.m_fConstant = dot / _mm_cvtss_f32(length);
    m_kPlane = kPlane;
}
}   // namespace f4m_141bf0550

// @f4 0x141bf0680
namespace f4m_141bf0680 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (NiBoundingVolume, vtable slot 0 is its scalar deleting destructor)
class NiBoundingVolume
{
public:
	virtual ~NiBoundingVolume() {}

	void* FUN_141bf0680(unsigned int flags);
};

void* NiBoundingVolume::FUN_141bf0680(unsigned int flags)
{
	this->NiBoundingVolume::~NiBoundingVolume();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bf0680

// @f4 0x141bf06d0
namespace f4m_141bf06d0 {
extern unsigned char DAT_1438487b0[];
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_145c08da0[];

void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_141bf0550(void*, void*, void*);

void FUN_141bf06d0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 40, 0, 0);
    if (result != 0) {
        FUN_141bf0550(result, DAT_145c08da0, DAT_1438487b0);
    }
}
}   // namespace f4m_141bf06d0

// @f4 0x141bf0760
namespace f4m_141bf0760 {
class NiHalfSpaceBV;

unsigned int FUN_141bf0760(const NiHalfSpaceBV*)
{
    return 5u;
}
}   // namespace f4m_141bf0760

// @f4 0x141bf0770
namespace f4m_141bf0770 {
// src: PC_PDB_2019 0x141bf0770
// NiSphereBV::CreateFromStream: stream factory for sphere bounding volumes; builds a unit sphere at the origin and
// lets it load itself from the stream.

extern char DAT_1438cc980[];          // MemoryManager singleton storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its init state (uiinitFence)

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiStream;

// src: PC_PDB_2019 (Gamebryo NiPoint3)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO

// src: PC_PDB_2019 (Gamebryo NiSphere)
class NiSphere {
public:
    NiSphere() : m_kCenter(DAT_145c08da0), m_fRadius(0.0f) {}

    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PC_PDB_2019
class NiBoundingVolume {
public:
    static void* operator new(unsigned __int64 uiSize)
    {
        return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
    }
    static void operator delete(void*) {}

    virtual void LoadBinary(NiStream& kStream);
};

// src: PC_PDB_2019
class NiSphereBV : public NiBoundingVolume {
public:
    NiSphereBV()
    {
        m_kSphere.m_kCenter = DAT_145c08da0;
        m_kSphere.m_fRadius = 1.0f;
    }

    virtual void LoadBinary(NiStream& kStream);

    static NiBoundingVolume* CreateFromStream(NiStream& kStream);

    NiSphere m_kSphere;
};

NiBoundingVolume* NiSphereBV::CreateFromStream(NiStream& kStream)
{
    NiSphereBV* pkSphereBV = new NiSphereBV;
    pkSphereBV->LoadBinary(kStream);
    return pkSphereBV;
}
}   // namespace f4m_141bf0770

// @f4 0x141bf0850
namespace f4m_141bf0850 {
extern "C" {
    void FUN_141bf3570(void* param);
    void FUN_141c026b0(void* param1, void* param2);
}

void FUN_141bf0850(void* param, void* param2) {
    FUN_141bf3570(param);
    FUN_141c026b0((uint8_t*)param + 8, param2);
}
}   // namespace f4m_141bf0850

// @f4 0x141bf0890
namespace f4m_141bf0890 {
extern "C" {
    void FUN_141bf3580(void* param);
    void FUN_141c02700(void* param1, void* param2);
}

void FUN_141bf0890(void* param, void* param2) {
    FUN_141bf3580(param);
    FUN_141c02700((uint8_t*)param + 8, param2);
}
}   // namespace f4m_141bf0890

// @f4 0x141bf08d0
namespace f4m_141bf08d0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A point or a direction in 3D.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// The point (0, 0, 0).  src: reasoned (.data)
extern NiPoint3 DAT_145c08da0;

// A sphere: a center and a radius.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct NiBound {
    NiBound() : center(DAT_145c08da0), radius(0.0f) {}

    NiPoint3 center;
    float radius;
};

// A bounding sphere.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiSphereBV {
public:
    NiSphereBV(float radius, NiPoint3& center);

    virtual ~NiSphereBV();
    NiBound sphere;
};

// src: modding community (Buffout 4 PDB)
NiSphereBV::NiSphereBV(float radius, NiPoint3& center)
{
    sphere.center = center;
    sphere.radius = radius;
}
}   // namespace f4m_141bf08d0

// @f4 0x141bf0930
namespace f4m_141bf0930 {
class MemoryManager;
class NiBoundingVolume;
class NiPoint3;
class NiSphereBV;
class NiStream;
class MemoryManager {
    friend class NiSphereBV;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiPoint3 {
public:
    void LoadBinary(NiStream &);
};
class NiSphereBV {
public:
    static NiBoundingVolume * ConvertLozengeToSphereBoundingVolume(NiStream & kStream);
};

extern uint8_t DAT_142e1c0a8;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct SphereBV {
    void *vt;
    float c[3];
    float r;
};

// src: PC_PDB_2019 0x141bf0930
NiBoundingVolume * NiSphereBV::ConvertLozengeToSphereBoundingVolume(NiStream & kStream)
{
    uint8_t * a1 = (uint8_t *)&kStream;
    int64_t *v1;
    int64_t v2;
    SphereBV *v3;
    float home_8;
    uint64_t home_10;
    uint64_t home_18;
    float m_s38[3];
    uint8_t s28[16];
    uint8_t s18[16];

    ((NiPoint3 *)((uint8_t *)m_s38))->LoadBinary(*(NiStream *)(a1));
    ((NiPoint3 *)(s28))->LoadBinary(*(NiStream *)(a1));
    ((NiPoint3 *)(s18))->LoadBinary(*(NiStream *)(a1));
    v1 = *(int64_t **)(a1 + 0x398);
    v2 = (int64_t)((*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x28))(v1,(uint8_t *)(&home_10),4));
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x398);
    v2 = (int64_t)((*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x28))(v1,(uint8_t *)(&home_18),4));
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x398);
    v2 = (int64_t)((*(int64_t (**)(int64_t *, uint32_t *, uint64_t))(*v1 + 0x28))(v1,(uint32_t *)(&home_8),4));
    v1[1] = v1[1] + v2;
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v3 = (SphereBV *)((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x18, 0, false)));
    if (v3) {
        float r = home_8;
        v3->vt = &DAT_142e1c0a8;
        v3->c[0] = DAT_145c08da0;
        v3->c[1] = DAT_145c08da4;
        v3->c[2] = DAT_145c08da8;
        v3->r = 0;
        v3->c[0] = m_s38[0];
        v3->c[1] = m_s38[1];
        v3->c[2] = m_s38[2];
        v3->r = r;
        return (NiBoundingVolume *)(v3);
    }
    return (NiBoundingVolume *)(0);
}
}   // namespace f4m_141bf0930

// @f4 0x141bf0a80
namespace f4m_141bf0a80 {
// src: PC_PDB_2019 0x141bf0a80 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint3A and NiTransform::operator* as brief
//      023's proven forms have them)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator*, operator+); a point held in one SSE
// register, 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};

// src: PDB 1.10.155 (members)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (member, operator*); column i is entry i
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, operator*)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const { return m_Rotate * pt * m_fScale + NiPoint3A(m_Translate); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiStream;

// src: PDB 1.10.155 (members)
class NiSphere
{
public:
    NiPoint3 m_kCenter;  // 00
    float m_fRadius;     // 0C
};

// src: PDB 1.10.155 (virtual slots 0-5)
class NiBoundingVolume
{
public:
    virtual void LoadBinary(NiStream& arStream);
    virtual void SaveBinary(NiStream& arStream);
    virtual ~NiBoundingVolume();
    virtual int Type() const;
    virtual unsigned int WhichObjectIntersect() const;
    virtual void UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld);
};

// src: PDB 1.10.155 (member, UpdateWorldData)
class NiSphereBV : public NiBoundingVolume
{
public:
    virtual void UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld);

    NiSphere m_kSphere;  // 08
};

// The world sphere of a model sphere: its centre taken through the world transform, its radius scaled.
void NiSphereBV::UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld)
{
    const NiSphereBV& modelSphere = static_cast<const NiSphereBV&>(kModelABV);
    m_kSphere.m_kCenter = kWorld * modelSphere.m_kSphere.m_kCenter;
    m_kSphere.m_fRadius = modelSphere.m_kSphere.m_fRadius * kWorld.m_fScale;
}
}   // namespace f4m_141bf0a80

// @f4 0x141bf0b80
namespace f4m_141bf0b80 {
// src: REASONED copies the observed fields in order.
void CopyDword8To8AndCToCAnd10To10And14To14(uint32_t* dest, const uint32_t* src) {
    dest[2] = src[2];
    dest[3] = src[3];
    dest[4] = src[4];
    dest[5] = src[5];
}
}   // namespace f4m_141bf0b80

// @f4 0x141bf0ba0
namespace f4m_141bf0ba0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

// src: modding community (NiPoint3)
struct SpherePoint3 {
    float x;
    float y;
    float z;

    SpherePoint3(const SpherePoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern SpherePoint3 DAT_145c08da0;  // NiPoint3::ZERO

// src: modding community (Gamebryo NiSphere: center and radius)
struct SphereShape {
    SpherePoint3 center;  // 00
    float radius;         // 0C

    SphereShape() : center(DAT_145c08da0), radius(0.0f) {}
};

// src: RTTI (.?AVNiSphereBV@@); its sphere at +8 (modding community: Gamebryo NiSphereBV)
class NiSphereBV {
public:
    // src: modding community (NiMemObject::operator new: the engine heap, null when it fails)
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    NiSphereBV() {}
    virtual ~NiSphereBV();

    SphereShape sphere;  // 08
};

// src: modding community (NiBoundingVolume::Clone, slot 7, here NiSphereBV's) and RTTI. A new sphere volume on the
// engine heap with this volume's sphere.
NiSphereBV* Clone(const NiSphereBV* volume)
{
    NiSphereBV* clone = new NiSphereBV;
    if (clone) {
        clone->sphere.center = volume->sphere.center;
        clone->sphere.radius = volume->sphere.radius;
    }
    return clone;
}
}   // namespace f4m_141bf0ba0

// @f4 0x141bf0c50
namespace f4m_141bf0c50 {
struct Sphere141bf0c50 {
    float x, y, z, radius;
};
// NiBound::operator==
bool FUN_141c02630(const Sphere141bf0c50* a, const Sphere141bf0c50* b);

// NiBoundingVolume; slot 3 is the volume type (0 = sphere).
struct BoundingVolume141bf0c50 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual int32_t Type();
    Sphere141bf0c50 sphere;  // 08

    bool FUN_141bf0c50(BoundingVolume141bf0c50* other);
};

// src: RTTI - NiSphereBV, virtual function slot 9: equal to `other` when it is a sphere with the same bound.
bool BoundingVolume141bf0c50::FUN_141bf0c50(BoundingVolume141bf0c50* other)
{
    return other->Type() == 0 && FUN_141c02630(&other->sphere, &sphere);
}
}   // namespace f4m_141bf0c50

// @f4 0x141bf0ca0
namespace f4m_141bf0ca0 {
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08();
  virtual void Unknown10();
  virtual void Unknown18();
  virtual void Unknown20();
  virtual void Unknown28();
  virtual void Unknown30();
  virtual void Unknown38();
  virtual void Unknown40();
  virtual bool Check();
};

bool FUN_141bf0ca0(VirtualObject *object) { return !object->Check(); }
}   // namespace f4m_141bf0ca0

// @f4 0x141bf0cc0
namespace f4m_141bf0cc0 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator-(const NiPoint3& point) const
    {
        return NiPoint3(x - point.x, y - point.y, z - point.z);
    }

    float Dot(const NiPoint3& point) const
    {
        return x * point.x + y * point.y + z * point.z;
    }

    float SqrLength() const { return Dot(*this); }
};

class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
};

class NiSphereBV : public NiBoundingVolume
{
public:
    static bool SphereSphereTestIntersect(float time, const NiBoundingVolume& first,
        const NiPoint3& firstVelocity, const NiBoundingVolume& second,
        const NiPoint3& secondVelocity);

private:
    NiPoint3 center;
    float radius;
};

// src: PC_PDB_2019 0x141bf0cc0
bool NiSphereBV::SphereSphereTestIntersect(float time, const NiBoundingVolume& first,
    const NiPoint3& firstVelocity, const NiBoundingVolume& second,
    const NiPoint3& secondVelocity)
{
    const NiSphereBV& firstSphere = static_cast<const NiSphereBV&>(first);
    const NiSphereBV& secondSphere = static_cast<const NiSphereBV&>(second);
    const NiPoint3 velocity = secondVelocity - firstVelocity;
    const float speedSquared = velocity.SqrLength();
    const NiPoint3 separation = secondSphere.center - firstSphere.center;
    const float distanceSquared = separation.SqrLength();
    const float radiusSum = firstSphere.radius + secondSphere.radius;
    const float radiusSquared = radiusSum * radiusSum;
    if (speedSquared > 0.0f) {
        const float projection = separation.Dot(velocity);
        if (!(projection > 0.0f)) {
            const float scaledTime = speedSquared * time;
            if (!(-scaledTime > projection)) {
                return distanceSquared * speedSquared - projection * projection <=
                    radiusSquared * speedSquared;
            }
            return (projection * 2.0f + scaledTime) * time + distanceSquared <= radiusSquared;
        }
    }
    return radiusSquared >= distanceSquared;
}
}   // namespace f4m_141bf0cc0
