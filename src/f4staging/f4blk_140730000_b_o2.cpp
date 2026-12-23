// src/f4staging/f4blk_140730000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14073b2c0
namespace f4m_14073b2c0 {
// src: PC_PDB_2019 0x14073b2c0

class TESObjectREFR;
class TESObjectCELL;
class NiMatrix3;
class NiPoint3;
class NiQuaternion;
class TES;
class HandleManager;

template <unsigned int BITS, unsigned int SHIFT>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class H>
class BSPointerHandle {
public:
    H m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class NiMatrix3 {
public:
    float entry[3][3];
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class NiQuaternion {
public:
    float w, x, y, z;
    void FromRotation(const NiMatrix3& m) throw();
};

class TESObjectREFR {
public:
    char m_pad00[0x20];
    BSHandleRefObject m_refObject;
    char m_pad01[0xa0];
    NiPoint3 m_position;

    NiMatrix3& GetOrientation(NiMatrix3& out) const throw();
};

class TESObjectCELL {
};

class TES {
public:
    TESObjectCELL* GetCellForPoint(NiPoint3 pt) throw();
};

extern "C" { extern TES* DAT_145aa4288; }

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(RefrHandle& handle, NiPointer<TESObjectREFR>& out) throw();
};

static inline void releaseRefr(TESObjectREFR* p) throw()
{
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

class BSTerrainEffect {
public:
    char m_pad00[0x10];
    TESObjectCELL* pCell;
    char m_pad01[0x24 - 0x20];
    bool bInitialized;
    char m_pad02[0x38 - 0x25];
    NiQuaternion Orientation;
    NiPoint3 Position;
    char m_pad03[0x9c - 0x54];
    RefrHandle hTarget;
    char m_pad04[0xa8 - 0xa0];
    unsigned int uiPhysGroup;

    virtual bool SetupTerrainEffect(char const* apEffectName, RefrHandle ahTarget, unsigned int auiPhysWorldCollisionGroup) throw();
    void BeginEffect() throw();
private:
    bool InitializeModel(char const* apEffectName) throw();
};

// src: PC_PDB_2019 0x14073b2c0
bool BSTerrainEffect::SetupTerrainEffect(char const* apEffectName, RefrHandle ahTarget, unsigned int auiPhysWorldCollisionGroup) throw()
{
    if (!bInitialized)
    {
        if (InitializeModel(apEffectName))
        {
            hTarget = ahTarget;

            NiPointer<TESObjectREFR> sptarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
            NiPointer<TESObjectREFR> localRefr(sptarget);
            if (localRefr.m_pObject)
            {
                NiMatrix3 rot;
                NiMatrix3& m = localRefr.m_pObject->GetOrientation(rot);
                Orientation.FromRotation(m);

                Position = localRefr.m_pObject->m_position;
                TESObjectCELL* cell = DAT_145aa4288->GetCellForPoint(Position);
                uiPhysGroup = auiPhysWorldCollisionGroup;
                pCell = cell;
                BeginEffect();
                releaseRefr(localRefr.m_pObject);
            }
        }
    }
    return bInitialized;
}
}   // namespace f4m_14073b2c0

// @f4 0x14073b3f0
namespace f4m_14073b3f0 {
struct Object;
struct Result0;
struct Type2_50;
struct Localm38;
class Type4_88;

struct Member70_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x20];
	float f20;
	unsigned char u24;
	char pad25[0x4b];
	Member70_Object k70;
	Type4_88* p88;
};

struct Result0
{
	char pad00[0x50];
	Type2_50* p50;
};

struct Type2_50
{
	unsigned __int64 u0;
};

struct Localm38
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

class Type4_88
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40(void*);
};

extern float DAT_1458d08b4;
Result0* FUN_141c0f840(Type4_88*);
void FUN_14073b830(Object*, void*);
void FUN_14073b940(Object*);

unsigned int FUN_14073b3f0(Object* apThis, float afArg1)
{
	Localm38 kLocalm38;
	Type4_88* v0 = apThis->p88;
	if (v0)
	{
	Result0* r0 = FUN_141c0f840(v0);
	if (r0)
	{
	Type2_50* v1 = r0->p50;
	if (r0->p50->u0)
	{
	Type4_88* v2 = apThis->p88;
	float v3 = afArg1 + apThis->f20;
	kLocalm38.u10 = 1;
	kLocalm38.u8 = 0;
	kLocalm38.u18 = 0;
	apThis->f20 = v3;
	float v4 = DAT_1458d08b4;
	kLocalm38.f0 = v4;
	v2->V40(&kLocalm38);
	FUN_14073b830(apThis, &apThis->k70);
	FUN_14073b940(apThis);
	}
	}
	}
	return apThis->u24;
}
}   // namespace f4m_14073b3f0

// @f4 0x14073b800
namespace f4m_14073b800 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

unsigned int FUN_14073b800(UnkObject* self) {
    return self->unk24;
}
}   // namespace f4m_14073b800

// @f4 0x14073b810
namespace f4m_14073b810 {
uint32_t FUN_14073b810(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    if (value1 != 0) {
        return 0;
    }
    *reinterpret_cast<uint8_t*>(arg1 - 0xc) = static_cast<uint8_t>(0);
    return 0;
}
}   // namespace f4m_14073b810

// @f4 0x14073b830
namespace f4m_14073b830 {
// src: shared symbol map (class keys and member functions come from the executable's RTTI)

// src: shared symbol map (NiMatrix3 const& in BoneAdjustment::SampleOrientation)
class NiMatrix3 {
public:
    __m128 row[3];
};

class TerrainTransform {
public:
    char pad00[0x70];
    NiMatrix3 rotate;
    NiPoint3 translate;
    char padAC[4];
};

class TES {
public:
    bool GetLandHeight(const NiPoint3& point, float& height);
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class BSTerrainEffect {
public:
    class BoneAdjustment {
    public:
        char pad00[0x30];
        TerrainTransform* object;
        float relativeHeight;
        char pad3C[4];

        void SampleOrientation(const NiMatrix3& rotation);
    };

    typedef BSTArray<BoneAdjustment, BSTArrayHeapAllocator> BoneAdjustmentArray;

private:
    void SampleAdjustments(BoneAdjustmentArray& arAdjustmentsA);

    char pad00[0x88];
    TerrainTransform* view;
};

extern const __m128 DAT_142c48f50;
extern void* DAT_145aa4288;
void BSTerrainEffect::SampleAdjustments(BoneAdjustmentArray& arAdjustmentsA)
{
    TerrainTransform* view = this->view;
    if (!view) {
        return;
    }
    BoneAdjustment* end = 0;
    BoneAdjustment* adjustment = 0;
    __m128 row0 = _mm_load_ps((const float*)&view->rotate.row[0]);
    __m128 row1 = _mm_load_ps((const float*)&view->rotate.row[1]);
    __m128 row2 = _mm_load_ps((const float*)&view->rotate.row[2]);
    __m128 row3 = DAT_142c48f50;
    float viewHeight = view->translate.z;
    NiMatrix3 rotation;
    NiMatrix3 rotation2 = {
        _mm_shuffle_ps(_mm_shuffle_ps(row0, row1, 0x44), _mm_shuffle_ps(row2, row3, 0x44), 0x88),
        _mm_shuffle_ps(_mm_shuffle_ps(row0, row1, 0x44), _mm_shuffle_ps(row2, row3, 0x44), 0xDD),
        _mm_shuffle_ps(_mm_shuffle_ps(row0, row1, 0xEE), _mm_shuffle_ps(row2, row3, 0xEE), 0x88),
    };
    rotation = rotation2;

    if (arAdjustmentsA.size) {
        adjustment = static_cast<BoneAdjustment*>(arAdjustmentsA.data);
        end = adjustment + arAdjustmentsA.size;
    }
    for (BoneAdjustment* p = adjustment; p != end; ++p) {
        BoneAdjustment* adjustment = p;
        float height;
        static_cast<TES*>(DAT_145aa4288)->GetLandHeight(adjustment->object->translate, height);
        adjustment->relativeHeight = height - viewHeight;
        adjustment->SampleOrientation(rotation);
    }
}
}   // namespace f4m_14073b830

// @f4 0x14073b940
namespace f4m_14073b940 {
struct Point4_14073b940
{
    float x;
    float y;
    float z;
    float w;

    void Set(float ax, float ay, float az, float aw)
    {
        x = ax;
        y = ay;
        z = az;
        w = aw;
    }
    Point4_14073b940& operator=(const Point4_14073b940& o)
    {
        Set(o.x, o.y, o.z, o.w);
        return *this;
    }
};

struct Matrix3_14073b940
{
    Point4_14073b940 entry[3];
};

struct Point3_14073b940
{
    float x;
    float y;
    float z;

    Point3_14073b940() {}
    Point3_14073b940(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    Point3_14073b940& operator=(const Point3_14073b940& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Node_14073b940
{
    char pad00[0x30];
    Matrix3_14073b940 rotate;       // 0x30
    Point3_14073b940 translate;     // 0x60
};

struct Placement_14073b940
{
    Matrix3_14073b940 rotate;       // 0x00
    Node_14073b940* node;           // 0x30
    float zOffset;                  // 0x38
    char pad3c[4];
};

struct PlacementArray_14073b940
{
    Placement_14073b940* data;
    uint32_t capacity;
    char pad0c[4];
    uint32_t size;

    Placement_14073b940* begin() { return size == 0 ? 0 : data; }
    Placement_14073b940* end() { return size == 0 ? 0 : data + size; }
};

struct Owner_14073b940
{
    char pad00[0x58];
    PlacementArray_14073b940 first;     // 0x58
    PlacementArray_14073b940 second;    // 0x70

    void FUN_14073b940();
};

static inline void Apply_14073b940(Placement_14073b940* p)
{
    Point3_14073b940 pos(p->node->translate.x, p->node->translate.y, p->node->translate.z + p->zOffset);
    p->node->translate = pos;
    p->node->rotate = p->rotate;
}

void Owner_14073b940::FUN_14073b940()
{
    for (Placement_14073b940* it = first.begin(), *last = first.end(); it != last; ++it)
        Apply_14073b940(it);
    for (Placement_14073b940* it = second.begin(), *last = second.end(); it != last; ++it)
        Apply_14073b940(it);
}
}   // namespace f4m_14073b940

// @f4 0x14073bf10
namespace f4m_14073bf10 {
extern "C" {
    void FUN_14073c590(void* param_rcx, void* param_rdx);
}

int32_t FUN_14073bf10(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref_1 = *(void**)param_rcx;
    void* param_rdx_deref = *(void**)param_rdx;
    void* param_rcx_deref_2 = *(void**)param_rcx_deref_1;

    FUN_14073c590(param_rcx_deref_2, param_rdx_deref);

    return 1;
}
}   // namespace f4m_14073bf10

// @f4 0x14073bf50
namespace f4m_14073bf50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14073bf50(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14073bf50

// @f4 0x14073bfd0
namespace f4m_14073bfd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14073bfd0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14073bfd0
