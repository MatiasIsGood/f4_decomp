// src/f4staging/f4blk_141d60000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSFixedString.h"

// @f4 0x141d66b40
namespace f4m_141d66b40 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pString;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;            // 0x00
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}

    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;      // NiPoint3::ZERO

class NiQuaternion
{
public:
    float m_fW, m_fX, m_fY, m_fZ;
};

extern const NiQuaternion DAT_143848c00;  // NiQuaternion::IDENTITY

namespace BSConnectPoint
{
    class Parent : public BSIntrusiveRefCounted
    {
    public:
        Parent();

        BSFixedString ParentName;   // 0x08
        BSFixedString Name;         // 0x10
        NiQuaternion Rot;           // 0x18
        NiPoint3 Pos;               // 0x28
        float fScale;               // 0x34
    };
}

// src: PC_PDB_2019 0x141d66b40
BSConnectPoint::Parent::Parent() : Rot(DAT_143848c00), Pos(DAT_145c08da0), fScale(1.0f)
{
}
}   // namespace f4m_141d66b40

// @f4 0x141d66e10
namespace f4m_141d66e10 {
// BSFixedString::BSFixedString()
void FUN_141b41ca0(BSFixedString* apThis);
// BSFixedString::~BSFixedString()
void FUN_141b41e60(BSFixedString* apThis);

// A function-local string: built empty, released at scope exit.
class BSFixedStringLocal : public BSFixedString
{
public:
    BSFixedStringLocal() { FUN_141b41ca0(this); }
    ~BSFixedStringLocal() { FUN_141b41e60(this); }
};

template <class T>
inline T NiAbs(T a)
{
    return a < 0 ? -a : a;
}

class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        w = arPoint.w;
        return *this;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 entry[3];
    NiMatrix3& operator=(const NiMatrix3& arOther)
    {
        entry[0] = arOther.entry[0];
        entry[1] = arOther.entry[1];
        entry[2] = arOther.entry[2];
        return *this;
    }
};

class NiTransform
{
public:
    NiTransform operator*(const NiTransform& arOther) const;
    NiTransform& operator=(const NiTransform& arOther)
    {
        m_Rotate = arOther.m_Rotate;
        m_fScale = arOther.m_fScale;
        m_Translate.x = arOther.m_Translate.x;
        m_Translate.y = arOther.m_Translate.y;
        m_Translate.z = arOther.m_Translate.z;
        return *this;
    }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& arMatrix) const;

    float w;
    float x;
    float y;
    float z;
};

class NiBound
{
public:
    NiPoint3 center;      // name is a guess
    float fRadius;        // name is a guess
};

class NiCamera;

class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiNode;

class NiAVObject
{
public:
    // Slots 0x00-0x10 are not used here.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    // Slots 0x28-0x178 are not used here.
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int auiFlags);

    static void* operator new(size_t uiSize)
    {
        return MemoryManager::Instance().Allocate(uiSize, 16, true);
    }

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;      // NiPointer<NiCollisionObject>, not used here
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiChildArraySize);
    // Slots 0x188-0x1c8 are not used here.
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    // NiTObjectArray<NiPointer<NiAVObject> > m_kChildren (24 bytes), not used here.
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

// NiObjectNET::SetName (not bound in the symbol map).
void FUN_141b97810(NiAVObject* apObject, const BSFixedString& arName);

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abNoAllocate);
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};

namespace BSConnectPoint
{
bool GetNewName(const BSFixedString& arName, const char* apSuffix, BSFixedString& arNewName);

class Parent : public BSIntrusiveRefCounted
{
public:
    NiNode* FindParent(NiNode* apRoot, const char* apSuffix, NiNode* apAltSearchRoot) const;
    NiNode* FindOrCreateNode(NiNode* apRoot, const char* apSuffix, NiNode* apAltSearchRoot, void (*aAttachFunc)(NiAVObject*, NiNode*)) const;

    BSFixedString ParentName;
    BSFixedString Name;
    NiQuaternion Rot;
    NiPoint3 Pos;
    float fScale;
};

// src: PC_PDB_2019 0x141d66e10
NiNode* Parent::FindOrCreateNode(NiNode* apRoot, const char* apSuffix, NiNode* apAltSearchRoot, void (*aAttachFunc)(NiAVObject*, NiNode*)) const
{
    NiNode* pNode = 0;
    if (apRoot)
    {
        BSFixedStringLocal newName;
        GetNewName(Name, apSuffix, newName);

        NiAVObject* pObject = BSUtilities::GetObjectByName(apRoot, newName, true, true);
        if (!pObject && apAltSearchRoot)
            pObject = BSUtilities::GetObjectByName(apAltSearchRoot, newName, true, true);
        if (pObject)
            pNode = pObject->IsNode();

        if (!pNode)
        {
            pNode = new NiNode(0);
            FUN_141b97810(pNode, Name);
            Rot.ToRotation(pNode->m_kLocal.m_Rotate);
            pNode->m_kLocal.m_Translate = Pos;
            pNode->m_kLocal.m_fScale = NiAbs(fScale);

            NiNode* pParent = FindParent(apRoot, apSuffix, apAltSearchRoot);
            if (aAttachFunc)
            {
                aAttachFunc(pNode, pParent);
                NiTransform newWorld = pParent->m_kWorld * pNode->m_kLocal;
                pNode->m_kWorld = newWorld;
            }
            else
            {
                pParent->AttachChild(pNode, true);
                NiUpdateData UpdateData;
                UpdateData.fTime = 0.0f;
                UpdateData.pCamera = 0;
                UpdateData.Flags = 0;
                UpdateData.RenderObjects = 0;
                UpdateData.FadeNodeDepth = 0;
                pParent->UpdateDownwardPass(UpdateData, 0);
            }
        }
    }
    return pNode;
}
}
}   // namespace f4m_141d66e10
