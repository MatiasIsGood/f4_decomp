// src/f4staging/f4blk_141c60000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141c65940
namespace f4m_141c65940 {
class NiColorA;
class NiCamera;

// src: PC_PDB_2019 (class and member names)
class NiMatrix3 {
public:
    NiMatrix3() {}
    NiMatrix3& operator=(const NiMatrix3& kMat)
    {
        for (int i = 0; i < 3; i++) {
            m_pEntry[i][0] = kMat.m_pEntry[i][0];
            m_pEntry[i][1] = kMat.m_pEntry[i][1];
            m_pEntry[i][2] = kMat.m_pEntry[i][2];
            m_pEntry[i][3] = kMat.m_pEntry[i][3];
        }
        return *this;
    }
    void MakeRotation(float fAngle, float fX, float fY, float fZ);
    void MakeRotation(float fAngle, const NiPoint3& kAxis) { MakeRotation(fAngle, kAxis.x, kAxis.y, kAxis.z); }

    float m_pEntry[3][4];
};

// src: PC_PDB_2019 (class and member names)
class NiUpdateData {
public:
    explicit NiUpdateData(float fTime) : fTime(fTime), pCamera(nullptr), Flags(1), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PC_PDB_2019 (class name).  Reasoned: UpdateDownwardPass is virtual slot 48.
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void UpdateDownwardPass(NiUpdateData& kData, unsigned int uFlags);   // slot 48

    void SetRotate(const NiMatrix3& kRot) { m_kLocalRotate = kRot; }
    void SetTranslate(const NiPoint3& kTranslate) { m_kLocalTranslate = kTranslate; }
    void SetScale(float fScale) { m_fLocalScale = fScale; }

    uint8_t unk08[0x30 - 0x08];
    NiMatrix3 m_kLocalRotate;
    NiPoint3 m_kLocalTranslate;
    float m_fLocalScale;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiNode : public NiAVObject {
public:
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_pkChildren[uiIndex].m_pObject; }

    uint8_t unk70[0x128 - 0x70];
    NiPointer<NiAVObject>* m_pkChildren;
};

// src: PC_PDB_2019 (class and member names)
class NiParticleInfo {
public:
    uint8_t unk00[0x0c];
    float m_fAge;
    uint8_t unk10[0x20 - 0x10];
};

// src: PC_PDB_2019 (class and member names)
class NiPSysData {
public:
    unsigned short GetNumParticles() const { return m_usActiveVertices; }

    uint8_t unk00[0x14];
    unsigned short m_usActiveVertices;
    uint8_t unk16[0x48 - 0x16];
    float* m_pfRadii;
    float* m_pfSizes;
    float* m_pfRotationAngles;
    NiPoint3* m_pkRotationAxes;
    uint8_t unk68[0x90 - 0x68];
    NiParticleInfo* m_pkParticleInfo;
    uint8_t unk98[0xb0 - 0x98];
};

// src: PC_PDB_2019 (class name)
class NiMeshPSysData : public NiPSysData {
public:
    NiPointer<NiNode> m_spParticleMeshes;
};

// src: PC_PDB_2019 (class and member names)
class NiPSysMeshUpdateModifier {
public:
    virtual bool Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3* apNormals, NiColorA* apColors);
};

// src: PC_PDB_2019 0x141c65940
bool NiPSysMeshUpdateModifier::Update(float, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3*, NiColorA*)
{
    NiMeshPSysData* pkMeshData = static_cast<NiMeshPSysData*>(pkData);
    float* pfRotationAngles = pkData->m_pfRotationAngles;
    NiPoint3* pkRotationAxes = pkData->m_pkRotationAxes;
    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++) {
        NiAVObject* pkMesh = pkMeshData->m_spParticleMeshes->GetAt(us);
        NiParticleInfo* pkInfo = &pkData->m_pkParticleInfo[us];
        pkMesh->SetTranslate(apVerts[us]);
        if (pfRotationAngles && pkRotationAxes) {
            NiMatrix3 kRot;
            const NiPoint3 kAxis = pkRotationAxes[us];
            kRot.MakeRotation(pfRotationAngles[us], kAxis);
            pkMesh->SetRotate(kRot);
        }
        pkMesh->SetScale(fabsf(pkData->m_pfRadii[us] * pkData->m_pfSizes[us]));
        NiUpdateData kUpdate(pkInfo->m_fAge);
        pkMesh->UpdateDownwardPass(kUpdate, 0);
    }
    return true;
}
}   // namespace f4m_141c65940
