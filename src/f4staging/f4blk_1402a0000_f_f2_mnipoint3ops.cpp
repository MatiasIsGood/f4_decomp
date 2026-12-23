// src/f4staging/f4blk_1402a0000_f_f2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <cmath>

// @f4 0x1402af2d0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1402af2d0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern float DAT_1437283d0;

class NiAVObject {
public:
    char pad00[0xa0];
    NiPoint3 m_kWorldTranslate;
    char padac[4];
    NiPoint3 m_kWorldBoundCenter;
};

namespace BGSBodyPartDefs {
enum LIMB_ENUM {
    LIMB_NONE = 0
};
}

class Actor {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
};

namespace ActorUtils {
NiAVObject* GetBodyPart3D(Actor const& arActor, BGSBodyPartDefs::LIMB_ENUM const& aeLimb, bool ab1, bool ab2);
}

namespace bhkUtilFunctions {
void AddVelocity(NiAVObject* apObject, NiPoint3 const& arVelocity, bool abFlag);
}

class BGSDismembermentManager {
public:
    void AddDismembermentVelocityToLimb(Actor const& arActor, NiAVObject& arLimb3d);
};

// src: PC_PDB_2019 0x1402af2d0
void BGSDismembermentManager::AddDismembermentVelocityToLimb(Actor const& arActor, NiAVObject& arLimb3d)
{
    NiAVObject* root = arActor.Get3D(false);
    if (!root) {
        return;
    }

    BGSBodyPartDefs::LIMB_ENUM limb = BGSBodyPartDefs::LIMB_NONE;
    NiAVObject* head = ActorUtils::GetBodyPart3D(arActor, limb, false, false);
    const NiPoint3& origin = head ? head->m_kWorldTranslate : root->m_kWorldBoundCenter;

    NiPoint3 velocity = arLimb3d.m_kWorldTranslate - origin;
    float len = sqrtf(velocity.y * velocity.y + velocity.x * velocity.x + velocity.z * velocity.z);
    if (len > 1e-6f) {
        float inv = 1.0f / len;
        velocity.x *= inv;
        velocity.y *= inv;
        velocity.z *= inv;
    } else {
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
    }

    bhkUtilFunctions::AddVelocity(&arLimb3d, velocity * DAT_1437283d0, false);
}
}   // namespace f4m_1402af2d0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
