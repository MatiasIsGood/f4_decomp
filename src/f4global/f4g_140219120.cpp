#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "TESForm.h"
#include "Workshop_ExtraData.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSPointerHandle.h"
#include "hkPlanarPrelude.h"

class NiAVObject;
class TESObjectCELL;
class bhkWorld;
class hknpBSWorld;

enum EXTRA_FLAGS_ENUM
{
    EXTRA_FLAG_POWER_CONNECTOR_FIXED = 0x40
};

extern BSUntypedPointerHandle<21, 5> DAT_1438cce04;   // hNull

class bhkWorld
{
public:
    unsigned char unknown000[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class ExtraDataList
{
public:
    bool GetBendableSplineInfo(float* af0, float* af1, NiPoint3* akHalfExtents, bool* ab0) const;
    void SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue);
};

class NiAVObject
{
public:
    const NiTransform& GetWorldTransform() const { return m_kWorld; }
    unsigned char unknown000[0x70];
    NiTransform m_kWorld;
    unsigned char unknown0b0[0x70];
};

class ActorValueOwner
{
public:
    virtual void unknown0();
    virtual float GetActorValue(void* apAV) const;
};
class BGSKeyword;
class IKeywordFormBase
{
public:
    virtual void unknown0();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const void* apUnused) const;
};
class TESObjectREFR : public TESForm
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(char ab0) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    unsigned char unknown020[0x30];
    IKeywordFormBase kwFormBase;
    ActorValueOwner avOwner;
    unsigned char unknown060[0x58];
    TESObjectCELL* pParentCell;
    unsigned char unknown0c0[0x40];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned char unknown108[0x8];
};

class lambda_7c2ec60caa6c4cd46aa73dd0e48fa526
{
public:
    lambda_7c2ec60caa6c4cd46aa73dd0e48fa526(const hknpBSWorld* &phkWorld, TESObjectREFR &arWire) : phkWorld(phkWorld), arWire(arWire) {}
    inline TESObjectREFR* operator()(const NiPoint3& kPoint) const;
    const hknpBSWorld* &phkWorld;
    TESObjectREFR &arWire;
};


struct hknpBodyId { unsigned int id; };
namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aId);
}
class ActorValue
{
public:
    static ActorValue& QInstance();
    void* pPad[0x80];
    void* pValue;
};

extern const BGSKeyword* DAT_1458df8e0;
class hknpWorld
{
public:
    void getClosestPoints(const void* aq, const void* ax, void* ac) const;
};
class hknpAllHitsCollector
{
public:
    void* vtbl;
    unsigned int flags;
    void* pHits;
    int numHits;
    int cap;
    unsigned char buf[9 * 0x60];
};
inline TESObjectREFR* lambda_7c2ec60caa6c4cd46aa73dd0e48fa526::operator()(const NiPoint3& kPoint) const
{
    hknpAllHitsCollector collector;
    collector.numHits = 0;
    float query[16];
    query[0] = kPoint.x;
    query[1] = (&kPoint.y)[0];
    query[2] = kPoint.z;
    query[3] = 1.0f;
    reinterpret_cast<const hknpWorld*>(phkWorld)->getClosestPoints(query, query + 4, &collector);
    TESObjectREFR* pResult = 0;
    for (int i = 0; i < collector.numHits; ++i)
    {
        hknpBodyId bid = reinterpret_cast<hknpBodyId*>(reinterpret_cast<char*>(collector.pHits) + i * 0x60 + 0x40)[0];
        TESObjectREFR* pRef = TESHavokUtilities::FindBodyIdRef(*phkWorld, bid);
        if (!pRef)
            continue;
        if (pRef->avOwner.GetActorValue(ActorValue::QInstance().pValue) != 0.0f)
            continue;
        if (!pRef->kwFormBase.HasKeyword(DAT_1458df8e0, 0))
            continue;
        if (arWire.spExtraList.pPtr == pRef->spExtraList.pPtr)
            continue;
        if (pRef->spExtraList.pPtr)
            pRef->spExtraList.pPtr->SetExtraFlag(EXTRA_FLAG_POWER_CONNECTOR_FIXED, true);
        pResult = pRef;
        break;
    }
    return pResult;
}

inline NiPoint3A MulPt(const NiMatrix3& m, NiPoint3 pt)
{
    NiPoint3A res;
    res.x = (m.m_pEntry[1].v.x * pt.y + m.m_pEntry[0].v.x * pt.x) + m.m_pEntry[2].v.x * pt.z;
    res.y = (m.m_pEntry[1].v.y * pt.y + m.m_pEntry[0].v.y * pt.x) + m.m_pEntry[2].v.y * pt.z;
    res.z = (m.m_pEntry[1].v.z * pt.y + m.m_pEntry[0].v.z * pt.x) + m.m_pEntry[2].v.z * pt.z;
    return res;
}
inline NiPoint3A NiTransform::operator*(const NiPoint3& kPoint) const
{
    __declspec(align(16)) NiPoint3A kTranslate = m_Translate;
    __declspec(align(16)) NiPoint3A kResult = MulPt(m_Rotate, kPoint);
    kTranslate += NiPoint3A(_mm_mul_ps(_mm_set1_ps(m_fScale), _mm_load_ps(&kResult.x)));
    return NiPoint3A(_mm_load_ps(&kTranslate.x));
}
// Q14: the transform copied as four 16-byte rows, the translation row carrying the scale
inline void CopyRows(NiTransform& kDest, const NiTransform& kSrc)
{
    _mm_store_ps(kDest.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(kSrc.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(&kDest.m_Translate.x, _mm_load_ps(&kSrc.m_Translate.x));
    _mm_store_ps(kDest.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(kSrc.m_Rotate.m_pEntry[2].m_pt));
    _mm_store_ps(kDest.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(kSrc.m_Rotate.m_pEntry[1].m_pt));
}

namespace Workshop
{
// src: PC_PDB_2019 0x140219120
struct Box_p3D_140219120
{
    NiAVObject* v;
};

void FixSpline(ExtraData& arExtra, TESObjectREFR& arWire, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhEndpoint1, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhEndpoint2)
{
    Box_p3D_140219120 p3D;
    p3D.v = arWire.Get3D();
    if (!p3D.v)
        return;
    if (!arWire.pParentCell)
        return;
    bhkWorld* pBhkWorld = (&arWire.pParentCell)[0]->GetHavokWorld();
    if (pBhkWorld) {
      const hknpBSWorld* phkWorld = pBhkWorld->spWorldNP;
      if (!phkWorld)
          return;
    
      NiPoint3 halfExtents;
      arWire.spExtraList.pPtr->GetBendableSplineInfo(0, 0, &halfExtents, 0);
      NiTransform wireTransform;
      wireTransform.m_fScale = 1.0f;
      CopyRows(wireTransform, p3D.v->GetWorldTransform());
      NiPoint3 wireStart = wireTransform * NiPoint3(-halfExtents.x, -halfExtents.y, -halfExtents.z);
      NiPoint3 wireEnd = wireTransform * halfExtents;
      lambda_7c2ec60caa6c4cd46aa73dd0e48fa526 _findUnlinkedPowerConnector(phkWorld, arWire);
    
      TESObjectREFR* pStartConnector = _findUnlinkedPowerConnector(wireStart);
      union { TESObjectREFR* pEndConnector; unsigned char pad_1[16]; }; pEndConnector = _findUnlinkedPowerConnector(wireEnd);
      if ( pStartConnector && pEndConnector )
          arExtra.GetPowerGrid(*pStartConnector);
      if ( pEndConnector && pStartConnector )
          arExtra.GetPowerGrid(*pEndConnector);
      if ( !pStartConnector && !pEndConnector )
          return;
      if (arhEndpoint1 == DAT_1438cce04)
      {
          if (pStartConnector)
          {
              arhEndpoint1 = pStartConnector->GetHandle();
              pStartConnector = 0;
          }
          else
          {
              arhEndpoint1 = pEndConnector->GetHandle();
              pEndConnector = 0;
          }
      }
      if (arhEndpoint2 == DAT_1438cce04)
      {
          if (pStartConnector)
              arhEndpoint2 = pStartConnector->GetHandle();
          else if (pEndConnector)
              arhEndpoint2 = pEndConnector->GetHandle();
      }
      arWire.spExtraList.pPtr->SetExtraFlag(EXTRA_FLAG_POWER_CONNECTOR_FIXED, true);
      arWire.AddChange(0x80000000);
      return;
    }
}
}
