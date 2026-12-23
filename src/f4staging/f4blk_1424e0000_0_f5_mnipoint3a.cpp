// src/f4staging/f4blk_1424e0000_0_f5_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3A.h"

// @f4 0x1424e02d0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_1424e02d0 {
// The function-local static of SnapPositionToWorld, written out as the compiler generates it (guard bit and
// construction), because the checker binds only placeholders.
// SnapPositionToWorld copies the start position to the output, casts a shape in the world and raises the
// output height to the highest qualifying hit.
#define NIPOINT3A_SPECIAL_MEMBERS


class bhkWorld;
class hknpShape;
class TESObjectREFR;
class BGSDefaultObject;

extern hkVector4f DAT_146593fa0;
extern BGSDefaultObject DAT_1458e0118;
extern BGSDefaultObject DAT_1458e0150;
extern unsigned __int64 DAT_146593fc0; // customDecalLayerCollision, the function's own static value
extern int DAT_146593fc8;             // the guard bit of that static

// src: PDB 1.10.155 (the creation test)
class TESForm
{
public:
    bool IsCreated() const;
};

// src: PDB 1.10.155 (base class)
class TESObjectREFR : public TESForm
{
};

// src: PDB 1.10.155 (the scoped accessor and its reference member; access zero is the read access)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    template <int ACCESS>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }

        hknpThreadSafetyCheck& m_owner;
    };

    uint8_t unknown000[0x38];
};

struct hknpBodyIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;

// src: PDB 1.10.155 (base class, the converting and default constructors, the size, 0x4)
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& b) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(b) {}
};

// src: PDB 1.10.155 (base class, the converting and default constructors, the size, 0x2)
struct hknpMaterialId : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    hknpMaterialId(const hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>& b) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(b) {}
};

// src: PDB 1.10.155 (the enumerators)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

// src: PDB 1.10.155 (the position, normal, fraction and body info members, the trailing gap named by its offset, the size, 0x60)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned __int64 unknown058; // the query type and hit result members, four bytes each, cleared by one zero store

    __forceinline hknpCollisionResult()
    {
        unknown058 = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }
};

// src: PDB 1.10.155 (base class, the hints and early-out members, the virtual slots in slot order, the size, 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(nbytes)); }
    __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}
    __forceinline hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
    virtual ~hknpCollisionQueryCollector() {}

    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& result) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (base class, the hits member, the size, 0x3f0)
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpAllHitsCollector() {}
    __forceinline ~hknpAllHitsCollector() { reset(); } // the deleting copy inlines this body

    void reset() { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); m_hits.clear(); }
    void addHit(const hknpCollisionResult& result);
    bool hasHit() const;
    __forceinline int getNumHits() const { return m_hits.getSize(); }
    __forceinline const hknpCollisionResult* getHits() const { return m_hits.begin(); }

private:
    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

// src: PDB 1.10.155 (the shape member, the gaps named by their offsets, the size, 0x90)
struct hknpBody
{
    uint8_t unknown000[0x48];
    const hknpShape* m_shape;
    uint8_t unknown050[0x90 - 0x50];
};

// src: PDB 1.10.155 (the bodies member and the body getter, the gaps named by their offsets, the size, 0xc8)
struct hknpBodyManager
{
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[(int)id.m_value]; }

    uint8_t unknown000[0x10];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown020[0xc8 - 0x20];
};

// src: PDB 1.10.155 (base class, the body manager and thread-safety members, the unchecked body getter, the gaps named by their offsets, the size, 0x6d0)
class hknpWorld : public hkReferencedObject
{
public:
    const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_bodyManager.getBody(bodyId);
    }

private:
    hknpBodyManager m_bodyManager;
    uint8_t unknown0d8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    uint8_t unknown06c8[0x8];
};

// src: PDB 1.10.155 (base class)
class hknpBSWorld : public hknpWorld
{
};

// src: PDB 1.10.155 (the behavior-world pointer member, the gap named by its offset)
class bhkWorld
{
public:
    uint8_t unknown000[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

namespace DecalCaster
{
    enum CUSTOM_PICK
    {
        CUSTOM_PICK_ACTORS = 0,
        CUSTOM_PICK_BIPED = 1,
        CUSTOM_PICK_COUNT = 2
    };

    unsigned __int64 GenerateDecalLayerCollisions(CUSTOM_PICK aeCustomPick, bool abIgnoreActorRagdoll);
    unsigned int ShapeCast(bhkWorld* apWorld, const NiPoint3A& arFrom, const NiPoint3A& arTo, float afRadius,
                           hknpCollisionQueryCollector& arCollector, const unsigned __int64 aCustomCollideLayers);
}

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int aKey);
}

namespace Workshop
{
    bool IsMatchingMaterial(unsigned int aeMaterial, const BGSDefaultObject& arMaterialObject);
}

namespace
{

// src: PC_PDB_2019 0x1424e02d0
void SnapPositionToWorld(bhkWorld* apWorld, const NiPoint3A& arStartPos, const float afMaxZ, NiPoint3A& arOUTPos)
{
    arOUTPos = arStartPos;
    if (afMaxZ < arStartPos.z || !apWorld)
        return;

    hknpAllHitsCollector collector;
    collector.reset();

    NiPoint3A endPos;
    endPos.x = arStartPos.x;
    endPos.y = arStartPos.y;
    endPos.z = afMaxZ;

    unsigned __int64 customDecalLayerCollision;
    if ((DAT_146593fc8 & 1) == 0)
    {
        DAT_146593fc8 |= 1;
        customDecalLayerCollision =
            DecalCaster::GenerateDecalLayerCollisions(DecalCaster::CUSTOM_PICK_ACTORS, true);
        DAT_146593fc0 = customDecalLayerCollision;
    }
    else
    {
        customDecalLayerCollision = DAT_146593fc0;
    }

    DecalCaster::ShapeCast(apWorld, endPos, arStartPos, 0.1f, collector, customDecalLayerCollision);

    for (int i = 0; i < collector.getNumHits(); ++i)
    {
        const hknpCollisionResult& hit = collector.getHits()[i];
        TESObjectREFR* refr = TESHavokUtilities::FindBodyIdRef(*apWorld->spWorldNP, hit.m_hitBodyInfo.m_bodyId);
        if (!refr || !refr->IsCreated())
        {
            unsigned int material = bhkUtilFunctions::GetMaterialForShape(
                apWorld->spWorldNP->getBodyUnchecked(hit.m_hitBodyInfo.m_bodyId).m_shape, hit.m_hitBodyInfo.m_shapeKey);
            if (Workshop::IsMatchingMaterial(material, DAT_1458e0118) ||
                Workshop::IsMatchingMaterial(material, DAT_1458e0150))
            {
                hkVector4f maskedHit;
                // the scale vector is loaded aligned through its first component address and multiplied lane by lane
                maskedHit.m_quad = _mm_mul_ps(_mm_load_ps(DAT_146593fa0.getComponentAddress<0>()), hit.m_position.m_quad);
                float hitZ = maskedHit.getComponent<2>();
                arOUTPos.z = hitZ > arOUTPos.z ? hitZ : arOUTPos.z;
            }
        }
    }
}

} // namespace
}   // namespace f4m_1424e02d0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
