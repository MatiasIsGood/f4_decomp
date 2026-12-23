// src/f4staging/f4blk_140fa0000_5_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiTransform.h"

// @f4 0x140fa5a80
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140fa5a80 {
// ScaleBeamUtil::ScaleYRotation: scales the local Y axis of a beam geometry's rotation by afScale (the beam's length over
// the length its mesh was built for). The axis is unitised first; a degenerate axis (UnitizeGetLength returns 0) is
// rebuilt as Z x X from the other two rows so the mesh keeps its orientation. The scaled axis goes back into row 1 with a
// zero fourth component, the matrix is assigned to the object member by member and its world data is updated.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiRTTI;
class NiStream;
struct NiCloningProcess;
struct NiUpdateData;
class NiNode;
class NiCollisionObject;

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiRefObject
{
public:
    virtual ~NiAVObject();                                                   // 00
    // 08: NiRefObject::DeleteThis
    virtual const NiRTTI* GetRTTI() const;                                   // 10
    virtual bool unk18();                                                    // 18
    virtual bool unk20();                                                    // 20
    virtual bool unk28();                                                    // 28
    virtual bool unk30();                                                    // 30
    virtual bool unk38();                                                    // 38
    virtual bool unk40();                                                    // 40
    virtual bool unk48();                                                    // 48
    virtual bool unk50();                                                    // 50
    virtual int unk58();                                                     // 58
    virtual bool unk60();                                                    // 60
    virtual bool unk68();                                                    // 68
    virtual bool unk70();                                                    // 70
    virtual bool unk78();                                                    // 78
    virtual bool unk80();                                                    // 80
    virtual bool unk88();                                                    // 88
    virtual bool unk90();                                                    // 90
    virtual bool unk98();                                                    // 98
    virtual bool unkA0();                                                    // A0
    virtual int unkA8();                                                     // A8
    virtual bool unkB0();                                                    // B0
    virtual int unkB8();                                                     // B8
    virtual bool unkC0();                                                    // C0
    virtual void* unkC8();                                                   // C8
    virtual NiAVObject* CreateClone(NiCloningProcess& kCloning);              // D0
    virtual void LoadBinary(NiStream& kStream);                              // D8
    virtual void LinkObject(NiStream& kStream);                              // E0
    virtual bool RegisterStreamables(NiStream& kStream);                     // E8
    virtual void SaveBinary(NiStream& kStream);                              // F0
    virtual bool IsEqual(NiAVObject* pkObject);                              // F8
    virtual void ProcessClone(NiCloningProcess& kCloning);                   // 100
    virtual void PostLinkObject(NiStream& kStream);                          // 108
    virtual bool unk110();                                                   // 110
    virtual const NiRTTI* GetStreamableRTTI() const;                         // 118
    virtual bool unk120();                                                   // 120
    virtual bool unk128();                                                   // 128
    virtual void unk130();                                                   // 130
    virtual bool unk138();                                                   // 138
    virtual void unk140();                                                   // 140
    virtual void unk148();                                                   // 148
    virtual void unk150();                                                   // 150
    virtual void unk158();                                                   // 158
    virtual void unk160();                                                   // 160
    virtual void SetAppCulled(bool abAppCulled);                             // 168
    virtual void unk170();                                                   // 170
    virtual void SetSelectiveUpdateFlags(bool& abUpdateTransform, bool abUpdateRigid, bool abUpdateControllers);   // 178
    virtual void unk180();                                                   // 180
    virtual void UpdateSelectedDownwardPass(NiUpdateData& kUpdateData, unsigned int uiUpdateFlags);   // 188
    virtual void unk190();                                                   // 190
    virtual void unk198();                                                   // 198
    virtual void UpdateWorldData(NiUpdateData* pkUpdateData);                // 1A0

    unsigned char unk010[0x18];                     // 10: NiObjectNET's name and extra data
    NiNode* m_pkParent;                             // 28
    NiTransform m_kLocal;                           // 30
    NiTransform m_kWorld;                           // 70
    NiBound m_kWorldBound;                          // B0
    NiTransform m_kPreviousWorld;                   // C0
    NiCollisionObject* m_spCollisionObject;          // 100
    unsigned __int64 m_uFlags;                      // 108
    unsigned __int64 uiUserData;                    // 110
    float fFadeAmount;                              // 118
    unsigned char eMultType;                        // 11C
    unsigned char cMeshLODFadingLevel;              // 11D
    unsigned char ucCurrentMeshLODLevel;            // 11E
    unsigned char ucPreviousMeshLODLevel;           // 11F
};

namespace
{
    // The engine's NiMatrix3::operator= (0x140042ab0), inlined: row by row, float by float.
    // Q14: written as loops over the entries. Twelve plain statements compile to the same copies but let the
    // compiler pull row 1's zero fourth component ahead and push its three scaled components behind row 2.
    void AssignRows(NiMatrix3& kDest, const NiMatrix3& kSrc)
    {
        for (unsigned int uiRow = 0; uiRow < 3; ++uiRow)
        {
            for (unsigned int ui = 0; ui < 4; ++ui)
                kDest.m_pEntry[uiRow].m_pt[ui] = kSrc.m_pEntry[uiRow].m_pt[ui];
        }
    }
}

namespace ScaleBeamUtil
{
// src: PC_PDB_2019 0x140fa5a80
void ScaleYRotation(NiAVObject& arGeometry, float afScale)
{
    // Q14: the copy is taken through a reference to the transform; taken straight from the object it leaves the tail
    // call's vtable load behind the member stores.
    const NiTransform& kLocal = arGeometry.m_kLocal;
    NiMatrix3 localRot = kLocal.m_Rotate;

    // Q14: the three rows are built with the three-float constructor from the entries named one by one (a helper
    // returning the row, or the engine's copy constructor in between, pairs the cross product's products differently).
    NiPoint3 kY(localRot.m_pEntry[1].v.x, localRot.m_pEntry[1].v.y, localRot.m_pEntry[1].v.z);
    if (kY.UnitizeGetLength() == 0.0f)
    {
        NiPoint3 kX(kLocal.m_Rotate.m_pEntry[0].v.x, kLocal.m_Rotate.m_pEntry[0].v.y, kLocal.m_Rotate.m_pEntry[0].v.z);
        NiPoint3 kZ(kLocal.m_Rotate.m_pEntry[2].v.x, kLocal.m_Rotate.m_pEntry[2].v.y, kLocal.m_Rotate.m_pEntry[2].v.z);
        kY = kZ.Cross(kX);
    }
    kY *= afScale;

    localRot.m_pEntry[1].v.x = kY.x;
    localRot.m_pEntry[1].v.y = kY.y;
    localRot.m_pEntry[1].v.z = kY.z;
    localRot.m_pEntry[1].v.w = 0.0f;

    AssignRows(arGeometry.m_kLocal.m_Rotate, localRot);
    arGeometry.UpdateWorldData(0);
}
}
}   // namespace f4m_140fa5a80
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
