// src/f4staging/f4blk_140da0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <type_traits>
#include <atomic>

// @f4 0x140dab110
namespace f4m_140dab110 {
struct Vec3_140dab110
{
    float x;
    float y;
    float z;
};

extern const float DAT_142c5c8d8;

class Finder_140dab110
{
public:
    bool FUN_140dab110(const Vec3_140dab110* point, float radius);
    void* FUN_140dab180(const Vec3_140dab110* point, Vec3_140dab110* found, float radius);
};

bool Finder_140dab110::FUN_140dab110(const Vec3_140dab110* point, float radius)
{
    Vec3_140dab110 found;
    bool result = true;
    if (FUN_140dab180(point, &found, radius))
    {
        float dx = found.x - point->x;
        float dy = found.y - point->y;
        float dz = found.z - point->z;
        result = !(dx * dx + dy * dy + dz * dz >= DAT_142c5c8d8);
    }
    return result;
}
}   // namespace f4m_140dab110

// @f4 0x140dab180
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_140dab180 {
#define HK_DISABLE_MATH_CONSTRUCTORS


class Actor;
class NiAVObject;
class TESForm;
class BGSLocation;

// src: PC_PDB_2019 0x140e72d50
class bhkCharacterController;

// src: PC_PDB_2019 0x140e72d50
class AIProcess
{
public:
    bhkCharacterController* GetCharController();
};

// src: reasoned name for the collision filter's layer and system group.
class CFilter
{
public:
    enum Layer { kLineOfSight = 41 };

    CFilter() : bits(0) {}
    CFilter(Layer layer, uint16_t group) : bits((uint32_t(group) << 16) | layer) {}

    union
    {
        uint32_t bits;
        struct
        {
            uint16_t layerAndFlags;
            uint16_t systemGroup;
        };
    };
};

// src: PC_PDB_2019 0x141d80640
class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const throw(); // Q14: Preserve the conditional filter temporary.
};

class bhkCharacterController : public bhkNPCollisionObject {};

// src: reasoned names for the cell attachment state read by the LOS query.
class TESObjectCELL
{
public:
    enum State : uint8_t { kAttached = 8 };

    std::aligned_storage<0x44, 4>::type cellFormData;
    State cellState;
};

// src: PC_PDB_2019 0x140dab330
enum ACTOR_LOS_LOCATION { kLOSEye = 1 };

// src: reasoned name for the dispatch table containing CalculateLOSLocation.
struct ActorVirtualFunctions
{
    typedef void (*VirtualFunction)();

    VirtualFunction inheritedAndEarlierMethods[275];
    // The returned point is constructed in caller-provided storage.
    NiPoint3* (*CalculateLOSLocation)(const Actor*, NiPoint3*, ACTOR_LOS_LOCATION);
};

// src: reasoned names for the reference data and the cell it belongs to.
class TESObjectREFR
{
protected:
    const ActorVirtualFunctions* virtualFunctions;
    std::aligned_storage<0xB0, 8>::type referenceData;
    TESObjectCELL* parentCell;
    std::aligned_storage<0x50, 8>::type referenceRuntimeData;
};

// src: PC_PDB_2019 0x140dab180
class Actor : public TESObjectREFR
{
public:
    NiAVObject* CalculateLOS(const NiPoint3& arTargetLocation, NiPoint3& arHitLocation, float afFOV);
    float CalculateViewDelta(const NiPoint3& arTargetLocation) const;

private:
    // The secondary base subobjects precede the Actor fields.
    std::aligned_storage<0x1C0, 8>::type secondaryBases;
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// src: reasoned names for the query data and the returned hit.
struct hknpRayCastQueryResult
{
    hkVector4f hitPosition;
    hkVector4f hitNormal;
    std::aligned_storage<0x40, 8>::type hitBodyData;
};

class SpecificItemCollector;

// src: PC_PDB_2019 0x140105f20
class bhkPickData
{
public:
    bhkPickData(CFilter filter, const NiPoint3& start, const NiPoint3& end);

    hkVector4f rayStart;
    hkVector4f rayEnd;
    std::aligned_storage<0x40, 16>::type rayQuery;
    hknpRayCastQueryResult rayResult;
    hkRefPtr<hkReferencedObject> collisionObject;
    void* world;
    SpecificItemCollector* hitCollector;
    unsigned int collectorMode;
};

// src: PC_PDB_2019 0x14063b2c0
class __declspec(align(16)) SpecificItemCollector : public hkBaseObject
{
public:
    SpecificItemCollector(Actor* actor) throw(); // Q14: The query has no unwind cleanup.
    ~SpecificItemCollector() {}

private:
    float earlyOutThreshold;
    unsigned int hints;
    hknpRayCastQueryResult closestHit;
    Actor* ignoredActor;
    std::aligned_storage<0x20, 16>::type filterData;
};

// src: PC_PDB_2019 0x1400fbe70
class TES
{
public:
    NiAVObject* Pick(bhkPickData& pickData) throw(); // Q14: The query has no unwind cleanup.
};

extern TES* DAT_145aa4288;
extern float DAT_143719968;
extern const float DAT_145ac66e0;
extern const float DAT_145ac6788;
void FUN_140243ab0(NiPoint3& hitLocation, const hkVector4f& position) throw(); // Q14: The query has no unwind cleanup.

// src: PC_PDB_2019 0x140dab180
NiAVObject* Actor::CalculateLOS(const NiPoint3& arTargetLocation, NiPoint3& arHitLocation, float afFOV)
{
    if (!(afFOV >= 0.0f))
        afFOV = DAT_145ac66e0 * DAT_143719968; // Q14: Preserve the operand order.

    if (!parentCell || parentCell->cellState != TESObjectCELL::kAttached)
        return 0;

    if (!(afFOV >= DAT_145ac6788))
    {
        float viewDelta = CalculateViewDelta(arTargetLocation);
        afFOV *= 0.5f;
        if (viewDelta >= afFOV)
            return 0;
    }

    NiPoint3 origin;
    virtualFunctions->CalculateLOSLocation(this, &origin, kLOSEye);

    bhkCharacterController* controller = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    // Q14: Bind directly to the selected filter temporary.
    const CFilter& filter = controller ? static_cast<const CFilter&>(controller->GetCollisionFilterInfo())
                                       : static_cast<const CFilter&>(CFilter());
    bhkPickData pickRes(CFilter(CFilter::kLineOfSight, filter.systemGroup), origin, arTargetLocation);
    SpecificItemCollector collector(this);
    TES* tes = DAT_145aa4288; // Q14: Read the singleton before setting the collector.
    pickRes.hitCollector = &collector;
    pickRes.collectorMode = 1;

    NiAVObject* hit = tes->Pick(pickRes);
    if (hit)
        FUN_140243ab0(arHitLocation, pickRes.rayResult.hitPosition);

    return hit;
}
}   // namespace f4m_140dab180
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x140dab330
namespace f4m_140dab330 {
struct NiAVObject {
    char precedingWorldTranslation[0xa0];
    NiPoint3 worldTranslation;

    void GetWorldTranslation(NiPoint3& result) const
    {
        result.x = worldTranslation.x;
        const float y = worldTranslation.y;
        const float z = worldTranslation.z;
        result.y = y;
        result.z = z;
    }
};

class Actor;
class AIProcess {
public:
    bool GetActorEyeLocation(const Actor*, NiPoint3&) const;
};

extern "C" const NiAVObject* FUN_140e78520(const AIProcess*);
extern "C" const NiAVObject* FUN_140e78540(const AIProcess*);
extern "C" const float DAT_142c5fed0, DAT_142c4b1a0, DAT_142c57bb8;

enum ACTOR_LOS_LOCATION { kOrigin, kEyes, kHead, kTorso, kLowerBody };

class Actor {
public:
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION) const;
    float GetCurrentHeight() const;

private:
    float GetCurrentEyeLevel() const
    {
        typedef float (*EyeHeightMethod)(const Actor*);
        const EyeHeightMethod* methods = *reinterpret_cast<const EyeHeightMethod* const*>(this);
        return methods[0x6e8 / sizeof(void*)](this);
    }

    char precedingLocation[0xd0 - sizeof(void*)];
    NiPoint3 location;
    char precedingCurrentProcess[0x300 - 0xdc];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140dab330
NiPoint3 Actor::CalculateLOSLocation(ACTOR_LOS_LOCATION locationType) const
{
    NiPoint3 result = location;
    const NiAVObject* node;
    switch (locationType) {
    case kEyes: {
        NiPoint3 eyeLocation;
        if (currentProcess && currentProcess->GetActorEyeLocation(this, eyeLocation)) {
            const float x = eyeLocation.x, y = eyeLocation.y;
            result.x = x;
            const float z = eyeLocation.z;
            result.y = y;
            result.z = z;
        } else if ((node = currentProcess ? FUN_140e78520(currentProcess) : nullptr) != nullptr) {
            node->GetWorldTranslation(result);
        } else {
            result.z += GetCurrentEyeLevel();
        }
        break;
    }
    case kHead:
        if ((node = currentProcess ? FUN_140e78520(currentProcess) : nullptr) != nullptr)
            node->GetWorldTranslation(result);
        else
            result.z += GetCurrentHeight() * DAT_142c57bb8;
        break;
    case kTorso:
        if ((node = currentProcess ? FUN_140e78540(currentProcess) : nullptr) != nullptr)
            node->GetWorldTranslation(result);
        else
            result.z += GetCurrentHeight() * DAT_142c4b1a0;
        break;
    case kLowerBody:
        result.z += GetCurrentHeight() * DAT_142c5fed0;
        break;
    default:
        break;
    }
    return result;
}
}   // namespace f4m_140dab330

// @f4 0x140dab4a0
namespace f4m_140dab4a0 {
extern "C" float FUN_140dab4d0(float a, float b);
extern "C" float DAT_142c4b1a0;

extern "C" bool FUN_140dab4a0(float a, float b, float c)
{
    float r = FUN_140dab4d0(a, b);
    c *= DAT_142c4b1a0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return c > r;
}
}   // namespace f4m_140dab4a0

// @f4 0x140dab700
namespace f4m_140dab700 {
extern "C" float FUN_140dab8b0(float a, float b);
extern "C" float DAT_142c4b1a0;

extern "C" bool FUN_140dab700(float a, float b, float c)
{
    float r = FUN_140dab8b0(a, b);
    c *= DAT_142c4b1a0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return c > r;
}
}   // namespace f4m_140dab700

// @f4 0x140dab9c0
namespace f4m_140dab9c0 {
// Computes the distance of the point from the object.  src: traced callee
extern "C" float FUN_140dabac0(void* pObject, void* pPoint);

// The comparison scale.  src: data in the executable
extern "C" float DAT_142c4b1a0;

// Tells whether the point is farther than the scaled limit.
// src: reasoned name
bool FUN_140dab9c0(void* pObject, void* pPoint, float fLimit)
{
    float fDistance = FUN_140dabac0(pObject, pPoint);

    float& fScaled = fLimit;
    fScaled *= DAT_142c4b1a0;
    return fScaled > fDistance;
}
}   // namespace f4m_140dab9c0
