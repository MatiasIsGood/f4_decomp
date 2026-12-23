// src/f4staging/f4blk_142840000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>

// @f4 0x142841650
namespace f4m_142841650 {
// Sets the thread's memory context for a scope; Restore puts the previous one back.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kOther) : x(kOther.x), y(kOther.y), z(kOther.z) {}

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    float x, y, z;
};

// A 16-byte aligned NiPoint3.
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& kPoint) : NiPoint3(kPoint) {}
};

class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3C
};

class NiAVObject {
};

class NiNode : public NiAVObject {
};

class BSMaterialObject {
public:
    struct DIRECTIONAL_DATA {
        char pad00[0x10];
        NiPoint3 kDirection;  // 10
        char pad1c[0x30 - 0x1c];
    };

    virtual ~BSMaterialObject();

    DIRECTIONAL_DATA DirectionalData;  // 08
};

class BSShaderUtil {
public:
    static void GenerateModelSpaceFromWorldSpaceVector(const NiPoint3A& kWorld, const NiMatrix3& kRotate,
                                                       NiPoint3A& kModel);
};

namespace BSVisit {
    enum BSVisitControl { BSVISIT_CONTINUE = 0, BSVISIT_STOP = 1 };

    template <class T>
    BSVisitControl TraverseScenegraphAVObjectsPostOrder(NiAVObject* pObject, T& kFunctor);
}

extern bool DAT_1438c50c6;          // multi-index geometry processing enabled
extern const float DAT_1438c92fc;   // DEG_TO_RAD

namespace BSMultiIndexTriShapeUtils {
    class DoProcessMultiIndexGeometry {
    public:
        BSVisit::BSVisitControl operator()(NiAVObject* apAVObject);

        NiPoint3 vWorldDirection;  // 00
        float fThreshold;          // 0C
        bool& bProcessed;          // 10
    };

    bool ProcessMultiIndexGeometry(NiNode* apNode, const NiTransform& aObjectWorldTrans, BSMaterialObject* apMaterial,
                                   float afThreshold);
}

// src: PC_PDB_2019 0x142841650
bool BSMultiIndexTriShapeUtils::ProcessMultiIndexGeometry(NiNode* apNode, const NiTransform& aObjectWorldTrans,
                                                          BSMaterialObject* apMaterial, float afThreshold)
{
    MemoryContextScope kContext(0x24);
    bool bprocessed = false;
    bool bResult;
    if (DAT_1438c50c6) {
        NiPoint3A kWorldDir(-apMaterial->DirectionalData.kDirection);
        NiPoint3A kmodelspacedir;
        BSShaderUtil::GenerateModelSpaceFromWorldSpaceVector(kWorldDir, aObjectWorldTrans.m_Rotate, kmodelspacedir);
        float fCosThreshold = cosf(DAT_1438c92fc * afThreshold);
        if (fabsf(fCosThreshold) <= 0.01f)
            fCosThreshold = 0.0f;
        DoProcessMultiIndexGeometry processMultiIndexGeomFunctor = {kmodelspacedir, fCosThreshold, bprocessed};
        BSVisit::TraverseScenegraphAVObjectsPostOrder(apNode, processMultiIndexGeomFunctor);
        bResult = bprocessed;
    } else {
        bResult = false;
    }
    kContext.Restore();
    return bResult;
}
}   // namespace f4m_142841650
