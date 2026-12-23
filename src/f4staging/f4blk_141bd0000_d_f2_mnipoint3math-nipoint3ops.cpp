// src/f4staging/f4blk_141bd0000_d_f2_mnipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiTransform.h"

// @f4 0x141bddd10
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141bddd10 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class NiRTTI {
public:
    const char *m_pcName;
    const NiRTTI *m_pkBaseRTTI;
};
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI *GetRTTI() const;
    bool IsKindOf(const NiRTTI *type) const {
        for (const NiRTTI *base = GetRTTI(); base; base = base->m_pkBaseRTTI)
            if (base == type)
                return true;
        return false;
    }
};
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};
class NiAVObject : public NiObject {
public:
    char objectNetAndParent[0x20];
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
    char collisionAndFlags[0x60];
};
namespace BSSkin { class Instance; }
class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    void *spProperties[2];
    BSSkin::Instance *spSkinInstance;
};
class BSTriShape : public BSGeometry {};
extern const NiRTTI DAT_145c0a160;
class NiPick {
public:
    class Record {
    public:
        NiAVObject *m_spObject;
        NiPoint3 m_intersect, m_normal;
        float m_fDistance;
    };
    class Results {
    public:
        Record *AddNew(NiAVObject *);
    };
    enum IntersectType { BOUND_INTERSECT, TRIANGLE_INTERSECT };
    int m_ePickType, m_eSortType;
    IntersectType m_eIntersectType;
    int m_eCoordinateType;
    bool m_bFrontOnly, m_bObserveAppCullFlag;
    NiAVObject *m_spRoot;
    Results m_pickResults;
};
class BSShaderResourceManager {
public:
    struct Dispatch {
        void *resourceOperations[46];
        bool (*FindIntersectionsTriShapeFastPath)(BSShaderResourceManager *, const NiPoint3 &, const NiPoint3 &, NiPick &, BSTriShape *);
    };
    const Dispatch *methods;
};
extern BSShaderResourceManager *DAT_145c08f08;

namespace NiCollisionTraversals {
// src: PC_PDB_2019 0x141bddd10
bool FindIntersectionsTriBasedGeom(const NiPoint3 &kOrigin, const NiPoint3 &kDir,
                                   NiPick &kPick, BSGeometry *pkTBG) {
    if (kPick.m_eIntersectType != NiPick::BOUND_INTERSECT && !pkTBG->spSkinInstance) {
        if (pkTBG->IsKindOf(&DAT_145c0a160))
            return DAT_145c08f08->methods->FindIntersectionsTriShapeFastPath(
                DAT_145c08f08, kOrigin, kDir, kPick, static_cast<BSTriShape *>(pkTBG));
        return false;
    }
    NiPoint3 diff = pkTBG->m_kWorldBound.m_kCenter - kOrigin;
    if (diff.Dot(kDir) < 0.0f)
        return false;
    NiPick::Record *record = kPick.m_pickResults.AddNew(pkTBG);
    record->m_fDistance = diff.Length();
    if (kPick.m_eIntersectType == NiPick::TRIANGLE_INTERSECT) {
        NiPoint3 hit(kDir);
        hit *= record->m_fDistance;
        hit += kOrigin;
        record->m_intersect = hit;
    }
    return true;
}
}
}   // namespace f4m_141bddd10
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
