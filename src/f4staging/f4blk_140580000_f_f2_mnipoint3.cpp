// src/f4staging/f4blk_140580000_f_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>

// @f4 0x14058f2f0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14058f2f0 {
#define NIPOINT3_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const
    {
        if (!size) return 0;
        return static_cast<const T*>(Allocator::data);
    }
    const T* end() const
    {
        if (!size) return 0;
        const T* d = static_cast<const T*>(Allocator::data);
        return d + size;
    }

    template <class F>
    void ForEach(F& func) const
    {
        for (const T* entry = begin(), *last = end(); entry != last; ++entry)
            if (func(*entry) != BSContainer::FER_CONTINUE)
                break;
    }
};

class TESQuest;
class BGSScenePhase;
class BGSSceneAction;

class BGSScene
{
public:
    NiPoint3 FindSceneCenterPoint(bool abIgnoreParentScene);

    const BSTArray<unsigned>& GetActors() const
    {
        return pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    }

private:
    class FindCenterPointFunctor
    {
    public:
        FindCenterPointFunctor(BGSScene* scene, bool ignoreParentScene);
        BSContainer::ForEachResult operator()(unsigned actorID);

        BGSScene* pScene;
        NiPoint3 minimum;
        NiPoint3 maximum;
        unsigned short actorCount;
        bool bIgnoreParentScene;
    };

    char formData[0x30];
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned> ActorsA;
    BSTArray<unsigned> ActorFlagsA;
    BSTArray<unsigned> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    char sceneState[0x20];
    float fMaxREFDistanceCenter;
};

class PlayerCharacter
{
public:
    char referenceData[0xd0];
    NiPoint3 Position;
};

extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" const NiPoint3 DAT_145c08da0;
extern "C" const float DAT_142c9bdc0;

inline BGSScene::FindCenterPointFunctor::FindCenterPointFunctor(BGSScene* scene, bool ignoreParentScene)
    : pScene(scene),
      minimum(FLT_MAX, FLT_MAX, FLT_MAX),
      maximum(DAT_142c9bdc0, DAT_142c9bdc0, DAT_142c9bdc0),
      actorCount(0),
      bIgnoreParentScene(ignoreParentScene)
{
}

static inline NiPoint3 operator+(const NiPoint3& lhs, const NiPoint3& rhs)
{
    return NiPoint3(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z);
}

static inline NiPoint3 operator-(const NiPoint3& lhs, const NiPoint3& rhs)
{
    return NiPoint3(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
}

static inline NiPoint3 operator*(const NiPoint3& point, float scale)
{
    return NiPoint3(point.x * scale, point.y * scale, point.z * scale);
}

static inline float Length(const NiPoint3& point)
{
    return sqrtf(point.x * point.x + point.y * point.y + point.z * point.z);
}

static inline void Assign(NiPoint3& d, const NiPoint3& s)
{
    d.x = s.x;
    d.y = s.y;
    d.z = s.z;
}

// src: PC_PDB_2019 0x14058f2f0
NiPoint3 BGSScene::FindSceneCenterPoint(bool abIgnoreParentScene)
{
    FindCenterPointFunctor func(this, abIgnoreParentScene);
    GetActors().ForEach(func);

    NiPoint3 minimum(func.minimum.x, func.minimum.y, func.minimum.z);
    NiPoint3 center(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
    if (minimum.x == FLT_MAX)
        Assign(minimum, DAT_145aa4388->Position);

    if (func.actorCount <= 1)
        Assign(center, minimum);
    else
        Assign(center, (func.maximum + minimum) * 0.5f);

    fMaxREFDistanceCenter = Length(func.maximum - center);
    return center;
}
}   // namespace f4m_14058f2f0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
