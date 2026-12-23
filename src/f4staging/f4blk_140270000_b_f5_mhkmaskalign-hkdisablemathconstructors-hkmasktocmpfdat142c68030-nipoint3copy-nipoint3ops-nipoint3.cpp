// src/f4staging/f4blk_140270000_b_f5_mhkmaskalign-hkdisablemathconstructors-hkmasktocmpfdat142c68030-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142c68030
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"

// @f4 0x14027bd40
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14027bd40 {
#define HK_MASKTOCMP_F DAT_142c68030
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class bhkPickData;
class bhkWorld {
public:
    bool PickObject(bhkPickData&);
};

class hknpBSWorld : public hkReferencedObject {
public:
    char worldData[0x6c0];
    void* m_userData;
    bhkWorld* GetWorld() const { return static_cast<bhkWorld*>(m_userData); }
};

class CFilter {
public:
    unsigned int uiFilter;
};

struct hknpRayCastQueryResult {
    hkVector4 m_position;
    hkVector4 m_normal;
    char hitData[0x40];
};

class bhkPickData {
public:
    char npCastQuery[0x60];
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    void* pnpCollector;
    unsigned int eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;

    bhkPickData(CFilter, const NiPoint3&, const NiPoint3&);
    __forceinline void GetNormal(NiPoint3& normal) const {
        normal.x = npResult.m_normal.getComponent(0).getReal();
        normal.y = npResult.m_normal.getComponent(1).getReal();
        normal.z = npResult.m_normal.getComponent(2).getReal();
    }
    float GetHitFraction() const;
};

namespace NVFlex {
namespace timer { class CPU; }

template <class Clock>
class Timer {
    const char* name;
    double start;
    bool paused;
public:
    Timer(const char*);
    ~Timer();
};

// src: PC_PDB_2019 0x14027bd40
void ValidateSpawnLocation(const hknpBSWorld* apWorld, NiPoint3 origin, NiPoint3& pos, NiPoint3& n)
{
    Timer<timer::CPU> t("PickObject");
    bhkWorld* world = apWorld ? apWorld->GetWorld() : 0;
    if (!world)
        return;

    CFilter filter = { 0x60000 };
    bhkPickData pd(filter, origin + n, pos);
    pd.CustomCollideLayers = 0x606;
    if (world->PickObject(pd)) {
        NiPoint3 hit = pd.GetHitFraction() * (pos - origin);
        NiPoint3 remaining;
        if (pd.GetHitFraction() > 0.75f)
            remaining = (pos - origin) * 0.25f;
        else
            remaining = (1.0f - pd.GetHitFraction()) * (pos - origin);

        NiPoint3 normal;
        pd.GetNormal(normal);
        NiPoint3 reflected = remaining - 2.0f * normal.Dot(remaining) * normal;
        pos = hit + reflected;
        n = reflected;
        n.Unitize();
        if (normal.Dot(n) < 0.2)
            n = normal;
    }
}
}
}   // namespace f4m_14027bd40
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
