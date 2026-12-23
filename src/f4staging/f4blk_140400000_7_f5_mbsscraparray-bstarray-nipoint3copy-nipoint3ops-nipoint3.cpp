// src/f4staging/f4blk_140400000_7_f5_mbsscraparray-bstarray-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include <xmmintrin.h>

// @f4 0x1404076a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1404076a0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS 1
// src: PC_PDB_2019 0x1404076a0
#define BSTARRAY_SPECIAL_MEMBERS 1
#define BSSCRAPARRAY_SPECIAL_MEMBERS 1
#define NIPOINT3_SPECIAL_MEMBERS 1
#define NIPOINT3OPS_SPECIAL_MEMBERS 1

extern float DAT_1459d6ff8;
extern float DAT_1436ea378;
extern float DAT_142c48d60;
extern float DAT_142c4b1a0;

class bhkWorld;
class bhkNPCollisionObject;
class hknpBSWorld;
class NiAVObject;
class NiCamera;

void FUN_141d6d890(const hknpBSWorld* pWorld); // hknpBSWorld::markForWrite
void FUN_141d6d8b0(const hknpBSWorld* pWorld); // hknpBSWorld::unmarkForWrite
void FUN_141d6d8f0(const hknpBSWorld* pWorld); // hknpBSWorld::unmarkForRead

// src: PDB 1.10.155 (size 0x4, member uiFilter, constructors)
class CFilter
{
public:
    CFilter(unsigned int uiFilter);
    unsigned int GetLowerBits() const { return uiFilter & 0xffffu; }
    void SetSystemGroup(unsigned short usGroup) { uiFilter = GetLowerBits() | (static_cast<unsigned int>(usGroup) << 16); }
    void SetSubSystemFlag(unsigned int uiBit) { uiFilter |= (1u << uiBit); }
    unsigned int uiFilter;
};

// src: PDB 1.10.155 (members, the two-argument constructor)
class NiUpdateData
{
public:
    float fTime;
    uint32_t unk004;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
    uint32_t unk01c;
};

namespace BSCurrent
{
    class Action
    {
    public:
        enum TYPE
        {
            kType3 = 3
        };
    };

    // src: PDB 1.10.155 (members, Add)
    class ActionArray
    {
    public:
        Action* Add(const __m128& kLinear, const __m128& kAngular, const __m128& kPosition, const __m128& kDirection, Action::TYPE eType);
        __m128* pBuffer;
        unsigned int uiBufferSize;
        unsigned int uiEffectiveSize;
        unsigned int GetCount() const { return uiCount; }
        unsigned int uiCount;
    };
}

namespace BGSWaterCollisionManager
{
    class BGSWaterUpdateI
    {
    public:
        void SetCurrent(BSCurrent::ActionArray* pCurrent);
        uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070;
    };

    // src: PDB 1.10.155 (constructor taking the collision object)
    class bhkWaterfall : public BGSWaterUpdateI
    {
    public:
        bhkWaterfall(bhkNPCollisionObject* pCollisionObject);
    };
}

// src: PDB 1.10.155 (the spWorldNP member at 0x60)
class bhkWorld
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    hknpBSWorld* GetWorldNP() const { return spWorldNP; }
    hknpBSWorld* spWorldNP;
};

class ExtraDataList
{
public:
    void SetWater(BGSWaterCollisionManager::BGSWaterUpdateI* pWater);
    void GetWaterCurrentZoneLinearVelocity(NiPoint3& kLinearVelocity) const;
    void GetWaterCurrentZoneAngularVelocity(NiPoint3& kAngularVelocity) const;
    BSCurrent::ActionArray* GetWaterCurrentActionArray(bool bCreate, unsigned int uiSize);
    void ClearWaterCurrentActionArray();
};

template <class TSmartObject, template <class> class TSmartPolicy>
class BSTSmartPointer
{
public:
    TSmartObject* get() const { return pPtr; }
    TSmartObject* operator->() const { return get(); }
    TSmartObject* pPtr;
};

template <class TSmartObject>
struct BSTSmartPointerIntrusiveRefCount;

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
    void AddWaterObject(BGSWaterCollisionManager::BGSWaterUpdateI& rWater);
};

// src: PDB 1.10.155 (object base with IsNode in slot 4 and IsTriShape in slot 10; the other slots by their offset)
class NiObject : public NiRefObject
{
public:
    virtual void unknown010();
    virtual void unknown018();
    virtual class NiNode* IsNode();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual class BSTriShape* IsTriShape();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
};

// src: PDB 1.10.155 (members m_kWorld and m_kWorldBound, SetAppCulled in slot 45, Update)
struct NiBound
{
    NiPoint3 m_kCenter;
    float GetRadius() const { return m_fRadius; }
    float m_fRadius;
};

class NiAVObject : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void SetAppCulled(bool bAppCulled);
    void Update(NiUpdateData& kUpdateData);
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068;
    NiTransform m_kWorld;
    const NiTransform& GetWorldTransform() const { return m_kWorld; }
    const NiPoint3& GetWorldTranslate() const { return GetWorldTransform().m_Translate; }
    const NiMatrix3& GetWorldRotate() const { return GetWorldTransform().m_Rotate; }
    const NiBound& GetWorldBound() const { return m_kWorldBound; }
    NiBound m_kWorldBound;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
};

class BSTriShape : public NiAVObject
{
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk120;
    NiAVObject** pChildren;
    uint16_t unk130;
    unsigned short usChildCount;
    unsigned int GetArrayCount() const { return usChildCount; }
    NiAVObject* GetChildUnchecked(unsigned int uiIndex) const { return pChildren[uiIndex]; }
    NiAVObject* GetAt(unsigned int uiIndex) const { if (GetArrayCount() > uiIndex) return GetChildUnchecked(uiIndex); return 0; }
};

// src: PDB 1.10.155 (AddToWorld in slot 46, SetCollisionFilterInfo in slot 48, GetCollisionFilterInfo)
class bhkNPCollisionObject : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void AddToWorld(bhkWorld& rWorld);
    virtual void unknown178();
    virtual bool SetCollisionFilterInfo(CFilter kFilter);
    CFilter GetCollisionFilterInfo() const;
};

// src: PDB 1.10.155 (Get3D in slot 140, pParentCell at 0xb8, spExtraList at 0x100; the other slots by their offset)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknownVirtual0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknownVirtual108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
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
    virtual void unknown458();
    virtual NiAVObject* Get3D() const;
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    ExtraDataList* GetExtraList() const { return spExtraList.get(); }
    void InitHavokForWaterfall();

    uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0;
    TESObjectCELL* pParentCell;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
    uint32_t unk10c;
};

template <class TArrayItem, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(); }
    void Clear()
    {
        if (QBuffer())
        {
            ReleaseBuffer();
            this->size = 0;
        }
    }
    void ReleaseBuffer() { TArrayAllocator::Deallocate(); }
    unsigned int QSize() const { return this->size; }
    bool empty() const { return QSize() == 0; }
    TArrayItem& operator[](unsigned int uiIndex) { return static_cast<TArrayItem*>(QBuffer())[uiIndex]; }
};

namespace
{
    static inline float ScaleToHavok(float fGameUnits) { return DAT_1459d6ff8 * fGameUnits; }
    static inline void ScaleToHavok(NiPoint3& rPoint) { rPoint *= DAT_1459d6ff8; }

    static inline const NiPoint4& GetMatrixCol(const NiMatrix3& rMat, unsigned int uiCol)
    {
        return rMat.m_pEntry[uiCol];
    }
    static inline float GetMatrixEntry(const NiMatrix3& rMat, unsigned int uiCol, unsigned int uiRow)
    {
        return GetMatrixCol(rMat, uiCol).m_pt[uiRow];
    }

    template <unsigned int UILane>
    static inline void SetQuadComponent(__m128& rQuad, float fValue)
    {
        rQuad.m128_f32[UILane] = fValue;
    }
    static inline void SetQuadXYZ(__m128& rQuad, float fX, float fY, float fZ)
    {
        SetQuadComponent<0>(rQuad, fX);
        SetQuadComponent<1>(rQuad, fY);
        SetQuadComponent<2>(rQuad, fZ);
    }
    static inline void SetQuadW(__m128& rQuad, float fW)
    {
        SetQuadComponent<3>(rQuad, fW);
    }

    // src: PDB 1.10.155 (the collector holding the current planes and the 3D root)
    class CurrentPlaneCollector : public BSTArray<NiAVObject*, BSScrapArrayAllocator>
    {
    public:
        explicit CurrentPlaneCollector(NiAVObject* p3D) : sp3D(p3D) {}
        NiAVObject* GetRoot() const { return sp3D; }
        NiPointer<NiAVObject> sp3D;
    };

    // Closure capture for the collision object traversal callback.
    struct CollisionObjectCapture
    {
        explicit CollisionObjectCapture(bhkNPCollisionObject*& rpCollisionObject) : rpCollisionObject(rpCollisionObject) {}
        bhkNPCollisionObject*& rpCollisionObject;
    };

    // Byte at 0x1539 in the thread-local block (stand-in until a shared header names it).
    extern __declspec(thread) uint8_t DAT_146a8d539;

    // src: PDB 1.10.155 (the world write access taken for the waterfall registration; layout read from the bytes)
    class WorldAccessGuard
    {
    public:
        explicit WorldAccessGuard(bhkWorld* pWorld) : iMode(1)
        {
            Acquire(pWorld);
        }
        ~WorldAccessGuard()
        {
            Release();
        }
        void Acquire(bhkWorld* pWorld)
        {
            if (!DAT_146a8d539)
            {
                this->pWorldNP = pWorld->GetWorldNP();
                if (this->pWorldNP)
                    MarkForWrite();
            }
            else
            {
                this->pWorldNP = 0;
                iMode = 2;
            }
        }
        void Release()
        {
            if (pWorldNP)
            {
                if (!iMode)
                    UnmarkForRead();
                else
                    UnmarkForWrite();
            }
        }
        void MarkForWrite() { FUN_141d6d890(pWorldNP); }
        void UnmarkForRead() { FUN_141d6d8f0(pWorldNP); }
        void UnmarkForWrite() { FUN_141d6d8b0(pWorldNP); }
    private:
        hknpBSWorld* pWorldNP;
        int iMode;
    };
}

int FUN_140423a50(NiAVObject* pObject, CurrentPlaneCollector& rVisitor); // BSVisit::TraverseScenegraphAVObjects<CurrentPlaneCollector>
int FUN_140424040(NiAVObject* pObject, const CollisionObjectCapture& rCapture); // BSVisit::TraverseScenegraphNPCollision<lambda>

// src: PC_PDB_2019 0x1404076a0
void TESObjectREFR::InitHavokForWaterfall()
{
    if (!GetParentCell())
        return;
    NiAVObject* p3D = Get3D();
    if (!p3D)
        return;
    CurrentPlaneCollector visitor(p3D);
    FUN_140423a50(visitor.GetRoot(), visitor);
    if (visitor.empty())
        return;
    NiUpdateData update;
    update.fTime = 0.0f;
    update.pCamera = 0;
    update.Flags = 0;
    update.RenderObjects = 0;
    update.FadeNodeDepth = 0;
    Get3D()->Update(update);
    bhkWorld* pWorld = GetParentCell()->GetbhkWorld();
    if (!pWorld)
        return;
    bhkNPCollisionObject* pcolObj = 0;
    FUN_140424040(Get3D(), CollisionObjectCapture(pcolObj));
    if (!pcolObj)
        return;
    BGSWaterCollisionManager::bhkWaterfall* pWaterfall;
    {
        WorldAccessGuard guard(pWorld);
        pcolObj->AddToWorld(*pWorld);
        CFilter bodyFilter = pcolObj->GetCollisionFilterInfo();
        bodyFilter.SetSystemGroup(0);
        bodyFilter.SetSubSystemFlag(17);
        pcolObj->SetCollisionFilterInfo(bodyFilter);
        pWaterfall = new BGSWaterCollisionManager::bhkWaterfall(pcolObj);
        GetExtraList()->SetWater(pWaterfall);
        GetParentCell()->AddWaterObject(*pWaterfall);
    }
    __m128 angular4;
    NiPoint3 linear3 = NiPoint3::ZERO;
    GetExtraList()->GetWaterCurrentZoneLinearVelocity(linear3);
    if (linear3 == NiPoint3::ZERO)
        linear3.y = DAT_1436ea378;
    NiPoint3 angular3 = NiPoint3::ZERO;
    GetExtraList()->GetWaterCurrentZoneAngularVelocity(angular3);
    SetQuadXYZ(angular4, angular3.x, angular3.y, angular3.z);
    SetQuadW(angular4, DAT_142c48d60);
    BSCurrent::ActionArray* pActionArray = GetExtraList()->GetWaterCurrentActionArray(false, 0x400);
    if (!pActionArray || pActionArray->GetCount() != visitor.QSize())
    {
        if (pActionArray)
            GetExtraList()->ClearWaterCurrentActionArray();
        pActionArray = GetExtraList()->GetWaterCurrentActionArray(true, visitor.QSize() * 4);
        for (unsigned int uiIndex = 0; uiIndex < visitor.QSize(); ++uiIndex)
        {
            NiAVObject* pPlane = visitor[uiIndex];
            pPlane->SetAppCulled(true);
            BSTriShape* pTriShape = pPlane->IsTriShape();
            if (!pTriShape)
            {
                NiNode* pNode = pPlane->IsNode();
                NiAVObject* pChild = pNode ? pNode->GetAt(0) : 0;
                pTriShape = pChild ? pChild->IsTriShape() : 0;
            }
            if (pTriShape)
            {
                __m128 v0;
                __m128 linear4;
                __m128 v1;
                NiPoint3 kPosition;
                kPosition.x = pTriShape->GetWorldTranslate().x;
                kPosition.y = pTriShape->GetWorldTranslate().y;
                // Constant lane defaults for linear velocity w and position type.
                linear4.m128_f32[3] = 0.0f;
                v0.m128_f32[3] = 3.0f;
                kPosition.z = pTriShape->GetWorldTranslate().z;
                ScaleToHavok(kPosition);
                const NiMatrix3& kRotate = pTriShape->GetWorldRotate();
                NiPoint4 kDirection;
                kDirection.v.x = GetMatrixEntry(kRotate, 0, 0) * NiPoint3::UNIT_Z.x + GetMatrixEntry(kRotate, 1, 0) * NiPoint3::UNIT_Z.y + GetMatrixEntry(kRotate, 2, 0) * NiPoint3::UNIT_Z.z;
                kDirection.v.y = GetMatrixEntry(kRotate, 0, 1) * NiPoint3::UNIT_Z.x + GetMatrixEntry(kRotate, 1, 1) * NiPoint3::UNIT_Z.y + GetMatrixEntry(kRotate, 2, 1) * NiPoint3::UNIT_Z.z;
                kDirection.v.z = GetMatrixEntry(kRotate, 0, 2) * NiPoint3::UNIT_Z.x + GetMatrixEntry(kRotate, 1, 2) * NiPoint3::UNIT_Z.y + GetMatrixEntry(kRotate, 2, 2) * NiPoint3::UNIT_Z.z;
                NiPoint3 kLinear;
                kLinear.x = GetMatrixEntry(kRotate, 0, 0) * linear3.x + GetMatrixEntry(kRotate, 1, 0) * linear3.y + GetMatrixEntry(kRotate, 2, 0) * linear3.z;
                kLinear.y = GetMatrixEntry(kRotate, 0, 1) * linear3.x + GetMatrixEntry(kRotate, 1, 1) * linear3.y + GetMatrixEntry(kRotate, 2, 1) * linear3.z;
                kLinear.z = GetMatrixEntry(kRotate, 0, 2) * linear3.x + GetMatrixEntry(kRotate, 1, 2) * linear3.y + GetMatrixEntry(kRotate, 2, 2) * linear3.z;
                linear4.m128_f32[0] = kLinear.x;
                linear4.m128_f32[1] = kLinear.y;
                linear4.m128_f32[2] = kLinear.z;
                v0.m128_f32[0] = kPosition.x;
                v0.m128_f32[1] = kPosition.y;
                v0.m128_f32[2] = kPosition.z + DAT_142c4b1a0;
                v1.m128_f32[0] = kDirection.v.x;
                v1.m128_f32[1] = kDirection.v.y;
                v1.m128_f32[2] = kDirection.v.z;
                v1.m128_f32[3] = ScaleToHavok(pTriShape->GetWorldBound().GetRadius());
                pActionArray->Add(linear4, angular4, v0, v1, BSCurrent::Action::kType3);
            }
        }
    }
    pWaterfall->SetCurrent(pActionArray);
}
}   // namespace f4m_1404076a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
