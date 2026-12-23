// src/f4staging/f4blk_1401b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1401bc2a0
namespace f4m_1401bc2a0 {
void FUN_1401bc2a0()
{
}
}   // namespace f4m_1401bc2a0

// @f4 0x1401bc2f0
namespace f4m_1401bc2f0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned __int64 u18;
};
extern void* DAT_142c5d288[];

Object* FUN_1401bc2f0(Object* apThis)
{
	apThis->pVtable = DAT_142c5d288;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_1401bc2f0

// @f4 0x1401bc310
namespace f4m_1401bc310 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0xc];
	unsigned __int64 u18;
};
extern void* DAT_142c5d2b8[];

Object* FUN_1401bc310(Object* apThis)
{
	apThis->u18 = 0;
	apThis->u8 = 3;
	apThis->pVtable = DAT_142c5d2b8;
	return apThis;
}
}   // namespace f4m_1401bc310

// @f4 0x1401bc340
namespace f4m_1401bc340 {
struct NiColorA
{
    float red;
    float green;
    float blue;
    float alpha;
};

extern NiColorA DAT_1458d4ae8;

class BGSPrimitiveSphere
{
public:
    void FUN_1401bc340(const NiColorA& color);
};

void BGSPrimitiveSphere::FUN_1401bc340(const NiColorA& color)
{
    DAT_1458d4ae8 = color;
}
}   // namespace f4m_1401bc340

// @f4 0x1401bc420
namespace f4m_1401bc420 {
struct MemoryManager;
struct OcclusionPlane;
struct SceneNode;
struct OcclusionSettings;

struct OcclusionPlaneDescription
{
    float centerX;
    float centerY;
    float centerZ;
    float width;
    float depth;
    float height;
};

struct PlaneDimensions
{
    float width;
    float height;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern SceneNode DAT_145c08da0;
extern OcclusionSettings DAT_143848810;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
OcclusionPlane* FUN_141cc9c70(void* storage, SceneNode* node, const PlaneDimensions* dimensions,
                              OcclusionSettings* settings);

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

OcclusionPlane* FUN_1401bc420(const OcclusionPlaneDescription* description)
{
    AllocationContextScope scope;
    scope.Enter(0x1d);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x130, 16, true);
    OcclusionPlane* plane = static_cast<OcclusionPlane*>(storage);
    if (storage)
    {
        PlaneDimensions dimensions = { description->width, description->height };
        plane = FUN_141cc9c70(storage, &DAT_145c08da0, &dimensions, &DAT_143848810);
    }
    scope.Leave();
    return plane;
}
}   // namespace f4m_1401bc420

// @f4 0x1401bc630
namespace f4m_1401bc630 {
struct NiColorA
{
    float red;
    float green;
    float blue;
    float alpha;
};

extern NiColorA DAT_1458d4ae8;

class BGSPrimitiveSphere
{
public:
    void FUN_1401bc630(const NiColorA& color);
};

void BGSPrimitiveSphere::FUN_1401bc630(const NiColorA& color)
{
    DAT_1458d4ae8 = color;
}
}   // namespace f4m_1401bc630

// @f4 0x1401bc9d0
namespace f4m_1401bc9d0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = saved; }

	int32_t saved;
};

extern char     DAT_1438cc980[];  // MemoryManager instance
extern uint32_t DAT_1438cce00;    // MemoryManager init state

class MemoryManager
{
public:
	static MemoryManager& GetSingleton() throw()
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
	}

	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state) throw();
};

class NiMatrix3
{
public:
	void FromEulerAnglesXYZ(float x, float y, float z) throw();
	float entry[3][3];
};

extern const NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO

class BSOcclusionBox
{
public:
	BSOcclusionBox(const NiPoint3& center, const NiPoint3& extents, const NiMatrix3& rotation) throw();
};

class BGSPrimitiveBox
{
public:
	virtual BSOcclusionBox* MakeOcclusionBox(const NiPoint3& akAngle) const;

	uint32_t unk08;    // 08
	NiPoint3 extents;  // 0C
};

// src: PC_PDB_2019 0x1401bc9d0
BSOcclusionBox* BGSPrimitiveBox::MakeOcclusionBox(const NiPoint3& akAngle) const
{
	AllocContext context(29);
	NiMatrix3 mat;
	mat.FromEulerAnglesXYZ(akAngle.x, akAngle.y, akAngle.z);
	void* mem = MemoryManager::GetSingleton().Allocate(0x220, 0x10, true);
	BSOcclusionBox* box = mem ? new (mem) BSOcclusionBox(DAT_145c08da0, extents, mat) : 0;
	context.Restore();
	return box;
}
}   // namespace f4m_1401bc9d0

// @f4 0x1401bcb10
namespace f4m_1401bcb10 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0xc];
	unsigned __int64 u18;
};
extern void* DAT_142c5d368[];

Object* FUN_1401bcb10(Object* apThis)
{
	apThis->u18 = 0;
	apThis->u8 = 2;
	apThis->pVtable = DAT_142c5d368;
	return apThis;
}
}   // namespace f4m_1401bcb10

// @f4 0x1401bcb40
namespace f4m_1401bcb40 {
struct NiColorA
{
    float red;
    float green;
    float blue;
    float alpha;
};

extern NiColorA DAT_1458d4ae8;

class BGSPrimitiveSphere
{
public:
    void FUN_1401bcb40(const NiColorA& color);
};

void BGSPrimitiveSphere::FUN_1401bcb40(const NiColorA& color)
{
    DAT_1458d4ae8 = color;
}
}   // namespace f4m_1401bcb40

// @f4 0x1401bcb90
namespace f4m_1401bcb90 {
// A point in the primitive's local space.
struct NiPoint3
{
    float x;
    float y;
    float z;

    float SquaredLength() const { return x * x + y * y + z * z; }
};

// Sphere-shaped primitive of a placed object.  src: RTTI
class BGSPrimitiveSphere
{
public:
    virtual ~BGSPrimitiveSphere();

    uint32_t type;   // 0x08
    float radius;    // 0x0c

    bool FUN_1401bcb90(const NiPoint3& point) const;
};

// True when the local point lies strictly inside the sphere.
bool BGSPrimitiveSphere::FUN_1401bcb90(const NiPoint3& point) const
{
    return radius * radius > point.SquaredLength();
}
}   // namespace f4m_1401bcb90

// @f4 0x1401bcbd0
namespace f4m_1401bcbd0 {
struct BGSPrimitiveSphere
{
    char pad0[0xc];
    float mc;
};

struct Object2
{
    uint8_t pad8[0x10];
    void* vtable;
    void* m18;
    unsigned int m20;
    float m24;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142c5d3c8[];
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_141b0f450(void*, void*) throw();
void* FUN_141b0efd0(void*, int, int, int) throw();
void* FUN_141cc2c50(Object2*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

Object2* FUN_1401bcbd0(BGSPrimitiveSphere* apThis)
{
    ContextGuard guard(0x1d);
    if (2 != DAT_1438cce00)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Object2* result;
    result = (Object2*)FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, 0);
    if (result != nullptr)
    {
        float radius = apThis->mc;
        FUN_141cc2c50(result);
        auto t1 = (void**)result;
        (t1)[0] = (void*)DAT_142c5d3c8;
        result->m18 = 0;
        (&result->m20)[0] = 0;
        result->m24 = radius;
    }
    return result;
}
}   // namespace f4m_1401bcbd0

// @f4 0x1401bcd10
namespace f4m_1401bcd10 {
void* FUN_1401bcd10(void** self) { *self = NULL; return self; }
}   // namespace f4m_1401bcd10

// @f4 0x1401bcd20
namespace f4m_1401bcd20 {
void* FUN_1401bcd20(void** self) { *self = NULL; return self; }
}   // namespace f4m_1401bcd20

// @f4 0x1401bcd30
namespace f4m_1401bcd30 {
class BSMultiBoundShape
{
public:
	BSMultiBoundShape();
	virtual ~BSMultiBoundShape();

	uint64_t unk08;  // 08
	uint32_t unk10;  // 10
	uint32_t unk14;  // 14
};

class BSMultiBoundSphere : public BSMultiBoundShape
{
public:
	BSMultiBoundSphere(const NiPoint3& arCenter, float afRadius);
	virtual ~BSMultiBoundSphere();

	struct Radius
	{
		Radius(float af) : f(af) {}
		float f;
	};

	NiPoint3 kCenter;  // 18
	Radius fRadius;    // 24
};

// src: PC_PDB_2019 0x1401bcd30
BSMultiBoundSphere::BSMultiBoundSphere(const NiPoint3& arCenter, float afRadius)
 :
	kCenter(arCenter),
	fRadius(afRadius)
{
}
}   // namespace f4m_1401bcd30

// @f4 0x1401bcd80
namespace f4m_1401bcd80 {
// src: RTTI (BSPortal). Constructor: base part (FUN_141cc9c70), then the portal's fields cleared, the flag at +0x54
// set and its node pointer reset.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* object) throw()
    {
        T* old = m_pObject;
        if (old != object) {
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BSOcclusionShape;
void FUN_141cc9c70(BSOcclusionShape* shape) throw();

// src: RTTI (BSOcclusionShape)
class __declspec(novtable) BSOcclusionShape
{
public:
    BSOcclusionShape() { FUN_141cc9c70(this); }
    virtual ~BSOcclusionShape() throw();

    char unk08[0x50 - 0x08];
    uint32_t unk50;          // 50
    bool enabled;            // 54
    char unk55[0x130 - 0x55];
};

// src: RTTI (BSPortal)
class BSPortal : public BSOcclusionShape
{
public:
    BSPortal();
    virtual ~BSPortal() throw();

    void* unk130;                    // 130
    void* unk138;                    // 138
    NiPointer<NiRefObject> node;     // 140
};

BSPortal::BSPortal()
{
    enabled = true;
    unk50 = 0;
    unk138 = 0;
    unk130 = 0;
    node = 0;
}
}   // namespace f4m_1401bcd80

// @f4 0x1401bcf50
namespace f4m_1401bcf50 {
extern "C" void* DAT_142c4cc38;
extern "C" volatile long DAT_145c08e70;

struct RefCounted_1401bcf50 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    volatile long refCount;
};

struct Object_1401bcf50 {
    void* vtable;
    uint8_t unk08[0x138];
    RefCounted_1401bcf50* unk140;
};

extern "C" void FUN_1401bcf50(Object_1401bcf50* self)
{
    RefCounted_1401bcf50* ref = self->unk140;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(RefCounted_1401bcf50*)>(vtbl[1])(ref);
        }
    }
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_1401bcf50

// @f4 0x1401bcf90
namespace f4m_1401bcf90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1401bcf90(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_1401bcf90

// @f4 0x1401bcfe0
namespace f4m_1401bcfe0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401bcfe0(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1401bcfe0
