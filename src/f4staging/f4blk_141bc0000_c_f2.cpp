// src/f4staging/f4blk_141bc0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141bcccb0
namespace f4m_141bcccb0 {
// src: PC_PDB_2019 0x141bcccb0

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

class NiTransform {
public:
    bool operator!=(const NiTransform& kTransform) const;

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound {
public:
    bool operator!=(const NiBound& kBound) const {
        return (m_kCenter.x != kBound.m_kCenter.x ||
                m_kCenter.y != kBound.m_kCenter.y ||
                m_kCenter.z != kBound.m_kCenter.z ||
                m_fRadius != kBound.m_fRadius);
    }

    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject : public NiRefObject {
public:
    virtual bool IsEqual(NiObject* pkObject);
};

class NiSkinData : public NiObject {
public:
    class BoneVertData {
    public:
        unsigned short m_usVert;
        float m_fWeight;
    };

    class BoneData {
    public:
        NiTransform m_kSkinToBone;
        NiBound m_kBound;
        BoneVertData* m_pkBoneVertData;
        unsigned short m_usVerts;
    };

    virtual bool IsEqual(NiObject* pkObject);

    NiTransform m_kRootParentToSkin;
    BoneData* m_pkBoneData;
    unsigned int m_uiBones;
};

bool NiSkinData::IsEqual(NiObject* pkObject) {
    if (!NiObject::IsEqual(pkObject)) {
        return false;
    }

    NiSkinData* pkData = static_cast<NiSkinData*>(pkObject);

    if (m_kRootParentToSkin != pkData->m_kRootParentToSkin) {
        return false;
    }

    if (m_uiBones != pkData->m_uiBones) {
        return false;
    }

    for (unsigned int ui = 0; ui < m_uiBones; ui++) {
        BoneData* pkBoneData = &m_pkBoneData[ui];
        BoneData* pkOtherBoneData = &pkData->m_pkBoneData[ui];

        if (pkBoneData->m_kSkinToBone != pkOtherBoneData->m_kSkinToBone) {
            return false;
        }
        if (pkBoneData->m_kBound != pkOtherBoneData->m_kBound) {
            return false;
        }
        if (pkBoneData->m_usVerts != pkOtherBoneData->m_usVerts) {
            return false;
        }

        unsigned int uiVerts = pkBoneData->m_usVerts;
        unsigned int j = 0;
        if (uiVerts != 0) {
            const unsigned int nVerts = uiVerts;
            do {
                if (pkBoneData->m_pkBoneVertData[j].m_usVert !=
                    pkOtherBoneData->m_pkBoneVertData[j].m_usVert) {
                    return false;
                }
                if (pkBoneData->m_pkBoneVertData[j].m_fWeight !=
                    pkOtherBoneData->m_pkBoneVertData[j].m_fWeight) {
                    return false;
                }
                j++;
            } while (j < nVerts);
        }
    }

    return true;
}
}   // namespace f4m_141bcccb0
