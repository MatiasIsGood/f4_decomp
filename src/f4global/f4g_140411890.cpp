#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "OBJ_REFR.h"
#include <intrin.h>

class TESObjectCELL;
class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };

class __declspec(align(16)) NiPoint4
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
    float x, y, z, w;  // src: reasoned (NiPoint3's x, y, z plus w)
};

class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    NiPoint4 m_pEntry[3];  // src: reasoned (Gamebryo NiMatrix3 rows)
};

class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    NiMatrix3 m_Rotate;     // src: reasoned (Gamebryo NiTransform)
    NiPoint3 m_Translate;
    float m_fScale;
};

namespace BSNavmeshMath
{
    class OrientedBoundingBox
    {
    public:
        NiTransform Transform;  // src: reasoned
        NiPoint3 MinLocalPos;   // src: reasoned
        NiPoint3 MaxLocalPos;   // src: reasoned
    };
}

class NavMesh
{
public:
    virtual ~NavMesh();

    char cUnknown008[0x28];   // layout not needed here
    volatile long iRefCount;  // +30, src: reasoned
};

template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

template<> class BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        NavMesh* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
            delete pObject;
    }

    NavMesh* pPtr;
};

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class TESBoundObject : public TESForm
{
public:
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual bool IsMarker() const;   // +280, src: reasoned
};

class TESObjectREFR;

class BGSNavmeshableObject
{
public:
    static BGSNavmeshableObject* GetAsNavmeshableObject(TESBoundObject* apObject);
    void GetEmbeddedNavmesh(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh) const;
};

class DynamicNavmesh
{
public:
    void AddNavmeshForObject(const TESObjectREFR* const apRef, BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh, const BSNavmeshMath::OrientedBoundingBox& arOBB, unsigned char aLayer);
    void RemoveNavmeshesForObject(const TESObjectREFR* const apRef);
    void SetPrecutActivation(unsigned int aFormID, BSNavmeshMath::OrientedBoundingBox& arOBB, bool aIsActive);
};

extern DynamicNavmesh* DAT_1458e0ae8;

namespace Workshop
{
    bool IsWorkshopItem(const TESObjectREFR& arRef);
    unsigned char GetNavmeshLayer(TESObjectREFR* const apRef);
    bool WorkshopCanScrapRef(const TESObjectREFR& arRef, bool abCheck);
    bool WorkshopCanCreateRef(const TESObjectREFR* apWorkshop, const TESObjectREFR& arRef);
}

class TESObjectREFR : public TESForm
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450(), UnknownVirtual458();
    virtual void UnknownVirtual460(), UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480(), UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual NiPoint3 GetBoundMin() const;   // +498, src: reasoned
    virtual NiPoint3 GetBoundMax() const;   // +4A0, src: reasoned

    float GetScale() const;
    NiMatrix3& GetOrientation(NiMatrix3& arOrientation) const;

protected:
    void UpdateDynamicNavmesh(bool aIsActive);

public:
    char cUnknown020[0x98];       // layout not needed here
    TESObjectCELL* pParentCell;   // +B8
    OBJ_REFR data;                // +C0
};

// src: PC_PDB_2019 0x140411890
void TESObjectREFR::UpdateDynamicNavmesh(bool aIsActive)
{
    // Skip actors (form type 0x41): the engine tests the cast pointer, not the type.
    if (!DAT_1458e0ae8 || (cFormType == 0x41 ? this : 0))
        return;
    if (data.pObjectReference && data.pObjectReference->IsMarker())
        return;
    if (!pParentCell)
        return;

    if (Workshop::IsWorkshopItem(*this))
    {
        if (!data.pObjectReference)
            return;
        if (aIsActive)
        {
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spnewNavmesh;
            BGSNavmeshableObject* pNavmeshable = BGSNavmeshableObject::GetAsNavmeshableObject(data.pObjectReference);
            if (pNavmeshable)
                pNavmeshable->GetEmbeddedNavmesh(spnewNavmesh);

            NiTransform parentXF;
            GetOrientation(parentXF.m_Rotate);
            parentXF.m_Translate = data.Location;
            parentXF.m_fScale = GetScale();

            BSNavmeshMath::OrientedBoundingBox obb;
            obb.Transform = parentXF;
            obb.MinLocalPos = GetBoundMin();
            obb.MaxLocalPos = GetBoundMax();
            DynamicNavmesh* pDynamicNavmesh = DAT_1458e0ae8;
            pDynamicNavmesh->AddNavmeshForObject(this, spnewNavmesh, obb, Workshop::GetNavmeshLayer(this));
        }
        else
        {
            DAT_1458e0ae8->RemoveNavmeshesForObject(this);
        }
    }
    else if (Workshop::WorkshopCanScrapRef(*this, true) || Workshop::WorkshopCanCreateRef(0, *this))
    {
        BSNavmeshMath::OrientedBoundingBox obb;
        GetOrientation(obb.Transform.m_Rotate);
        obb.Transform.m_Translate = data.Location;
        obb.Transform.m_fScale = GetScale();
        obb.MinLocalPos = GetBoundMin();
        obb.MaxLocalPos = GetBoundMax();
        DAT_1458e0ae8->SetPrecutActivation(iFormID, obb, aIsActive);
    }
}
