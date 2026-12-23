// src/f4staging/f4blk_140810000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkcdRay.h"
#include <intrin.h>

// @f4 0x14081c630
namespace f4m_14081c630 {
extern const float DAT_145a58908; // fBS2HkScaleSC
extern const hkSimdFloat32 DAT_143828480; // hkVector4f 1.0f

class bhkPickData;

class bhkWorld
{
public:
    bool PickObject(bhkPickData& arData);
};

struct hknpQuery
{
    const void* m_filter;             // 0x00
    hkUint16 m_filterData;            // 0x08
    hkUint32 m_collisionFilterInfo;   // 0x0C
    const void* m_shapeTagCodec;      // 0x10
    hkUint8 m_levelOfDetail;          // 0x18

    __forceinline hknpQuery()
    {
        m_shapeTagCodec = 0;
        m_filter = 0;
        m_filterData = 0xFFFF;
        m_collisionFilterInfo = 0;
        m_levelOfDetail = 0;
    }
};

struct hknpRayCastQuery : public hknpQuery
{
    hkcdRay m_ray;                    // 0x20
    hkUint32 m_flags;                 // 0x50

    __forceinline hknpRayCastQuery()
        : m_flags(0)
    {
    }
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkUint32 m_bodyId;                 // 0x00
        hkUint16 m_materialId;             // 0x04
        hkUint32 m_shapeKey;               // 0x08
        hkUint32 m_shapeCollisionFilterInfo; // 0x0C
        hkUlong m_shapeUserData;           // 0x10

        __forceinline void reset()
        {
            m_bodyId = 0x7FFFFFFF;
            m_materialId = 0xFFFF;
            m_shapeKey = 0xFFFFFFFF;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;            // 0x00 (0x60)
    hkVector4f m_normal;              // 0x10 (0x70)
    float m_fraction;                 // 0x20 (0x80)
    BodyInfo m_queryBodyInfo;         // 0x28 (0x88)
    BodyInfo m_hitBodyInfo;           // 0x40 (0xA0)
    hkUlong m_userData;               // 0x58 (0xB8)

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_userData = 0;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};

class bhkPickData
{
public:
    hknpRayCastQuery m_query;                 // 0x00
    hknpCollisionResult m_result;             // 0x60
    hkRefPtr<hkReferencedObject> m_hitBody;   // 0xC0
    hkUint64 m_unkC8;                         // 0xC8
    hkUlong m_unkD0;                          // 0xD0
    hkUint32 m_unkD8;                         // 0xD8
    bool m_unkDC;                             // 0xDC
    bool m_unkDD;                             // 0xDD
    bool m_unkDE;                             // 0xDE

    __forceinline bhkPickData()
        : m_unkD0(0)
        , m_unkD8(3)
        , m_unkDC(true)
        , m_unkDD(true)
        , m_unkDE(false)
    {
    }

    __forceinline void SetRay(const hkVector4f& arStart, const hkVector4f& arEnd)
    {
        m_query.m_ray.m_direction.setAll(DAT_145a58908);
        m_query.m_ray.m_direction.mul(arStart);
        hkVector4f start = m_query.m_ray.m_direction;
        hkVector4f end;
        end.setAll(DAT_145a58908);
        end.mul(arEnd);
        hkVector4f dir;
        dir.setSub(end, start);
        dir.setW(DAT_143828480);
        dir.zeroIfTrue(dir.equalZero());
        m_query.m_ray.m_direction = dir;
        hkVector4f invDir;
        invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        invDir.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_query.m_ray.m_invDirection = invDir;
        m_query.m_ray.m_origin = start;
    }

    bool HasHit() const;
    float GetHitFraction() const;
};

class BSLimbIKModifierCastInfo
{
public:
    virtual ~BSLimbIKModifierCastInfo();
    hkUint32 m_layer;     // 0x08
    bhkWorld* m_world;    // 0x10
};

class BSLimbIKModifierUtility
{
private:
    virtual hkBool CastRayImpl(
        BSLimbIKModifierCastInfo* apCastInfo,
        const hkVector4f& arFromWS,
        const hkVector4f& arToWS,
        float& arHitFractionOut,
        hkVector4f& arNormalWSOut);
};

// src: PC_PDB_2019 0x14081c630
hkBool BSLimbIKModifierUtility::CastRayImpl(
    BSLimbIKModifierCastInfo* apCastInfo,
    const hkVector4f& arFromWS,
    const hkVector4f& arToWS,
    float& arHitFractionOut,
    hkVector4f& arNormalWSOut)
{
    bool hit = false;
    bhkWorld* world = apCastInfo->m_world;
    if (world)
    {
        bhkPickData pickData;
        pickData.m_query.m_collisionFilterInfo = apCastInfo->m_layer << 16;
        pickData.SetRay(arFromWS, arToWS);
        pickData.m_unkC8 = 0x000000010002200EULL;
        world->PickObject(pickData);
        hit = pickData.HasHit();
        if (hit)
        {
            arHitFractionOut = pickData.GetHitFraction();
            arNormalWSOut = pickData.m_result.m_normal;
            arNormalWSOut.normalize<3>();
        }
    }
    return hit;
}
}   // namespace f4m_14081c630

// @f4 0x14081ce00
namespace f4m_14081ce00 {
typedef uint64_t vfunc_t(...);

class BSFixedString;
class IAnimationGraphManagerHolder;
class IAnimationGraphManagerHolder {
public:
    void GetAnimationGraphProjectName(BSFixedString & arProjectName) const;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
void FUN_14081ffd0(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
inline void decref_14(uint8_t * v1, uint8_t * home_8)
{
    if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
        ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)home_8))(home_8,1);
    }
}

// src: PC_PDB_2019 0x14081ce00
void IAnimationGraphManagerHolder::GetAnimationGraphProjectName(BSFixedString & arProjectName) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arProjectName;
    uint8_t *v1;
    char v3;
    uint8_t *home_8;
    uint8_t *home_10;

    home_8 = (uint8_t *)0x0;
    MemoryContextScope ctx0(0x73);
    home_10 = a1;
    v3 = (*(char (**)(uint8_t *, uint8_t * *))(*(int64_t *)self + 0x20))(self,&home_8);
    if (v3 != '\0') {
        FUN_14081ffd0 (home_8,(uint8_t *)&home_10);
    }
    if (home_8 != (uint8_t *)0x0) {
        v1 = home_8 + 8;
        decref_14(v1, home_8);
    }
    return;
}
}   // namespace f4m_14081ce00

// @f4 0x14081cf50
namespace f4m_14081cf50 {
class RefCounted {
public:
    virtual ~RefCounted();

    volatile long refCount;
};

template <class T>
struct SmartPointer {
    SmartPointer() : object(0) {}
    ~SmartPointer() {
        T* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }

    T* object;
};

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

void FUN_1416080d0(RefCounted* package, TESForm* form);

class PackageBuilder {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Begin(SmartPointer<RefCounted>* package);
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual bool IsReady();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Prepare(SmartPointer<RefCounted>* package);
    virtual void Finish(SmartPointer<RefCounted>* package);

    bool FUN_14081cf50(TESForm* form);
};

// Builds a package for form.
bool PackageBuilder::FUN_14081cf50(TESForm* form) {
    bool result = false;
    SmartPointer<RefCounted> package;
    if ((form->formType != 0 || IsReady()) && Begin(&package)) {
        Prepare(&package);
        FUN_1416080d0(package.object, form);
        Finish(&package);
        result = true;
    }
    return result;
}
}   // namespace f4m_14081cf50
