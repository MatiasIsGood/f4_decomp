// src/f4staging/f4blk_140400000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14040f560
namespace f4m_14040f560 {
extern "C" float sqrtf(float);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Object {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8;
    uint64_t unkC0; uint64_t unkC8;
    Vector3 position;   // +0xd0

    float Distance(const Vector3& p) const;
};

// src: reasoned name - distance from a point to this object's position
float Object::Distance(const Vector3& p) const {
    Vector3 diff = { p.x - position.x, p.y - position.y, p.z - position.z };
    return sqrtf(diff.y * diff.y + diff.x * diff.x + diff.z * diff.z);
}
}   // namespace f4m_14040f560

// @f4 0x14040f620
namespace f4m_14040f620 {
struct WorldPoint
{
    float x;
    float y;
    float z;
};

struct WorldReference
{
    static const size_t formFlagsOffset = 0x10;
    static const size_t positionOffset = 0xd0;

    uint32_t FormFlags() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + formFlagsOffset);
    }

    const WorldPoint& Position() const
    {
        return *reinterpret_cast<const WorldPoint*>(reinterpret_cast<const char*>(this) + positionOffset);
    }

    float FUN_14040f620(const WorldReference* target, bool allowDisabled, bool ignoreSpace) const;
};

bool FUN_1403eb220(const WorldReference* source, const WorldReference* target, bool allowExterior);

float WorldReference::FUN_14040f620(const WorldReference* target, bool allowDisabled, bool ignoreSpace) const
{
    float distance = FLT_MAX;
    if (target)
    {
        const uint32_t flags = target->FormFlags();
        const bool disabled = (static_cast<uint8_t>(flags >> 11) & 1) != 0;
        if ((!disabled || allowDisabled) && !(static_cast<uint8_t>(flags >> 5) & 1) &&
            (ignoreSpace || FUN_1403eb220(this, target, true)))
        {
            const WorldPoint displacement = {
                target->Position().x - Position().x,
                target->Position().y - Position().y,
                target->Position().z - Position().z
            };
            const float ySquared = displacement.y * displacement.y;
            const float zSquared = displacement.z * displacement.z;
            const float xSquared = displacement.x * displacement.x;
            distance = sqrtf(xSquared + ySquared + zSquared);
        }
    }
    return distance;
}
}   // namespace f4m_14040f620

// @f4 0x14040f9c0
#pragma push_macro("VPAD16")
#pragma push_macro("VPAD4")
namespace f4m_14040f9c0 {
class NiPoint2 {
public:
    float x, y;
};

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    bool operator!=(const NiPoint3& p) const { return x != p.x || y != p.y || z != p.z; }
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
};

struct __declspec(align(16)) NiRow {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW)
    {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};

class NiMatrix3 {
public:
    NiRow row[3];
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int i = 0; i < 3; ++i) {
            const NiRow& source = other.row[i];
            row[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
    bool FUN_141b906a0(float& rfXAngle, float& rfYAngle, float& rfZAngle) const throw();
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct NiBound {
    NiPoint3 center;
    union {
        float radius;
        int radiusAsInt;
    };
};

class NiCamera;
struct NiUpdateData {
    float fTime;
    NiCamera* pCamera;
    uint32_t uiFlags;
    uint32_t uiRenderObjects;
    uint32_t uiFadeNodeDepth;

    NiUpdateData(float afTime, uint32_t auiFlags)
        : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DeleteThisNoThrow() throw() { DeleteThis(); }
    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThisNoThrow();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* apObject) throw() : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arOther) throw() : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class NiAVObject : public NiRefObject {
public:
    const char* name;
    void* controller;
    void* extraData;
    NiAVObject* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;

    void FUN_141ba3be0(NiUpdateData& arData) throw();
};
class NiNode : public NiAVObject {};

class bhkNPCollisionObjectBase : public NiRefObject {
public:
    NiAVObject* pSceneObject;
};

class TESObjectLAND {
public:
    NiPoint2 FUN_1403a3b70() throw();
};

class TESObjectCELL {
public:
    char pad00[0x40];
    uint16_t cellFlags;

    bool IsInterior() const { return (cellFlags & 1) != 0; }

    NiNode* FUN_140109d10(int aeIndex) const throw();
    TESObjectLAND* FUN_1403b1530() throw();
    int FUN_1403b58e0(const NiPoint3A& arPos) const throw();
    void FUN_1403bafb0(NiPoint3& aOutPos, NiPoint3& aOutRot, bool abAllowCellLoad) throw();
    NiNode* FUN_140267610() const throw();
};

class TESWorldSpace;

class TES {
public:
    char pad00[0x58];
    TESObjectCELL* pInteriorCell;

    TESWorldSpace* FUN_1400f7a80() const throw();
};

class TESDataHandler {
public:
    TESObjectCELL* FUN_140113420(float afX, float afY, TESWorldSpace* apWorldSpace, bool abCreateCell) throw();
};

class BGSSaveLoadGame {
public:
    bool FUN_14010d770(bool abValue) throw();
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long uiRefCount;
};

struct LOADED_REF_DATA {
    char pad00[0x20];
    uint16_t usFlags;

    bool TestFlag(uint32_t bit) const { return (usFlags >> bit) & 1; }
};

class TESBoundObject {
public:
    char pad00[0x1a];
    uint8_t cFormType;
};

#define VPAD4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();
#define VPAD16(n) VPAD4(n##a) VPAD4(n##b) VPAD4(n##c) VPAD4(n##d)

class TESObjectREFR {
public:
    VPAD4(v00) VPAD4(v04) VPAD4(v08)
    virtual void v0c();
    virtual void AddChange(uint32_t aiChange);                 // 068
    virtual void v0e();
    virtual void v0f();
    VPAD16(v10) VPAD16(v20) VPAD16(v30) VPAD16(v40) VPAD16(v50)
    VPAD4(v60) VPAD4(v64)
    virtual void v68();
    virtual void v69();
    virtual NiPoint3 GetLookingAtLocation() const;             // 350
    virtual void SetPosition(const NiPoint3& arPos);           // 358
    VPAD16(v6c) VPAD16(v7c)
    virtual NiAVObject* Get3D() const;                         // 460

    uint32_t pad08[2];
    uint32_t iFormFlags;                                       // 10
    uint32_t iFormID;
    uint8_t pad18[2];
    uint8_t cFormType;                                         // 1a
    BSHandleRefObject handleRef;                               // 20
    char pad30[0x88];
    TESObjectCELL* pParentCell;                                // b8
    NiPoint3 angle;                                            // c0
    float padCC;
    NiPoint3 location;                                         // d0
    float padDC;
    TESBoundObject* pObjectReference;                          // e0
    void* padE8;
    LOADED_REF_DATA* pLoadedData;                              // f0

    bool TestFormFlag(uint32_t bit) const { return ((iFormFlags >> bit) & 1) != 0; }
    bool TestLoadedFlag(uint32_t bit) const { return pLoadedData ? pLoadedData->TestFlag(bit) : false; }


    static void TransChangeCallback(bhkNPCollisionObjectBase* apCollision, uint32_t aiChanged);
};

class Actor : public TESObjectREFR {
public:
    char padF8[0x2d0 - 0xf8];
    uint32_t uiActorFlags;
};

static inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

extern TESObjectREFR* FUN_140408580(NiAVObject* apAVObjectIn) throw();
extern void FUN_141d81150(NiAVObject* apObject, bool abValue) throw();
extern void FUN_14040c060(TESObjectREFR* self, const NiPoint3& arPoint) throw();
extern float FUN_140410b80(const TESObjectREFR* self) throw();
extern void FUN_140153ee0(TESObjectREFR* self, bool abVal) throw();
extern bool FUN_1403f6520(NiNode* apNode) throw();
extern void FUN_1403f9030(TESObjectREFR* self, bool abMagic) throw();
extern bool FUN_1401f2e00(const TESObjectREFR& arRefr) throw();
extern void FUN_1401f3b50(TESObjectREFR& arChild) throw();
extern void FUN_14040d170(TESObjectREFR* apRef, TESObjectCELL* apInterior, TESWorldSpace* apWorld) throw();
extern void FUN_1403e1000(TESObjectREFR* apRef, NiNode* apParent, bool aMultiboundTest) throw();
extern void FUN_14040bd70(TESObjectREFR* self, const NiPoint3& arPoint) throw();

extern const NiPoint3 DAT_145c08da0;      // NiPoint3::ZERO
extern const NiMatrix3 DAT_143848810;     // NiMatrix3::IDENTITY
extern TES* DAT_145aa4288;
extern TESDataHandler* DAT_1458cf080;
extern BGSSaveLoadGame* DAT_145a73360;

extern uint32_t FUN_141b10d80(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiAllocSize,
                              uint32_t auiElemSize) throw();

// The scrap-heap array allocator: heap, block and capacity.
class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

struct TransChangeEntry {
    NiPointer<bhkNPCollisionObjectBase> spCollision;
    uint32_t uiChanged;

    TransChangeEntry(const NiPointer<bhkNPCollisionObjectBase>& aspCollision, uint32_t auiChanged) throw()
        : spCollision(aspCollision), uiChanged(auiChanged) {}
};

struct TransChangeQueue {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    __forceinline void Add(const TransChangeEntry& arEntry) throw()
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t uiIndex = FUN_141b10d80(&base, functor, allocator.uiCapacity, sizeof(TransChangeEntry));
        TransChangeEntry* pEntry = &static_cast<TransChangeEntry*>(allocator.pData)[uiIndex];
        if (pEntry) {
            new (pEntry) TransChangeEntry(arEntry);
            pEntry->spCollision.m_pObject = arEntry.spCollision.m_pObject;
            pEntry->uiChanged = arEntry.uiChanged;
        }
    }
};

extern __declspec(thread) TransChangeQueue* DAT_146a8c710;
extern __declspec(thread) unsigned DAT_146a8c8bc;

static inline bool SetThreadAllowChanges(bool abValue)
{
    bool bOld = !(DAT_146a8c8bc & 1);
    if (!abValue)
        DAT_146a8c8bc |= 1;
    else
        DAT_146a8c8bc &= ~1u;
    return bOld;
}

// src: PC_PDB_2019 0x14040f9c0
void TESObjectREFR::TransChangeCallback(bhkNPCollisionObjectBase* apCollision, uint32_t aiChanged)
{
    if (DAT_146a8c710) {
        NiPointer<bhkNPCollisionObjectBase> spCollision(apCollision);
        DAT_146a8c710->Add(TransChangeEntry(spCollision, aiChanged));
        return;
    }

    NiAVObject* pObject = apCollision->pSceneObject;
    TESObjectREFR* pRef = FUN_140408580(pObject);
    if (!pRef)
        return;
    pRef->handleRef.IncRefCount();

    if (aiChanged & 1) {
        TESObjectCELL* pCell = pRef->pParentCell;
        if (pCell) {
            const NiPoint3 newPos(pObject->world.translate);
            bool bReset = true;
            if (_finite(newPos.x) && _finite(newPos.y) && _finite(newPos.z) && !_isnan(newPos.x) &&
                !_isnan(newPos.y) && !_isnan(newPos.z)) {
                bReset = false;
                bool bFell = false;
                if (pCell->IsInterior()) {
                    NiNode* pNode = pCell->FUN_140109d10(3);
                    if (pNode) {
                        NiBound bound = pNode->worldBound;
                        if (bound.center != DAT_145c08da0 &&
                            bound.center.z - pObject->world.translate.z > bound.radius) {
                            bReset = true;
                            if (bound.center.z - pRef->GetLookingAtLocation().z > bound.radius)
                                bFell = true;
                        }
                    }
                } else if (pCell->FUN_1403b1530() && pCell->FUN_1403b58e0(newPos) < 2) {
                    float fMinZ = pCell->FUN_1403b1530()->FUN_1403a3b70().x - 4096.0f;
                    if (fMinZ > pObject->world.translate.z) {
                        bReset = true;
                        if (fMinZ > pRef->GetLookingAtLocation().z)
                            bFell = true;
                    }
                }
                if (bFell) {
                    NiPoint3 safepos(DAT_145c08da0);
                    NiPoint3 ignore;
                    pCell->FUN_1403bafb0(safepos, ignore, false);
                    pRef->SetPosition(safepos);
                }
            }
            if (bReset) {
                NiAVObject* p3D = pRef->Get3D();
                if (p3D) {
                    p3D->local.translate = pRef->GetLookingAtLocation();
                    p3D->local.rotate = DAT_143848810;
                    FUN_141d81150(p3D, true);
                    NiUpdateData UpdateData(0.0f, 1);
                    p3D->FUN_141ba3be0(UpdateData);
                }
            }
        }

        NiPoint3 oldloc(pRef->location);
        NiPoint3 prevloc;
        prevloc.z = oldloc.z;
        prevloc.x = oldloc.x;
        prevloc.y = oldloc.y;
        bool bAllow = SetThreadAllowChanges(false);
        FUN_14040c060(pRef, pObject->world.translate);
        SetThreadAllowChanges(bAllow);

        if (pRef->TestLoadedFlag(15))
            pRef->AddChange(6);
        else
            pRef->AddChange(4);

        if (pRef->pObjectReference->cFormType == 0x22 && !pRef->TestFormFlag(7)) {
            if (pRef->location.z < FUN_140410b80(pRef)) {
                FUN_140153ee0(pRef, true);
                FUN_1403f6520(static_cast<NiNode*>(pRef->Get3D()));
                FUN_1403f9030(pRef, false);
            }
        }

        if (FUN_1401f2e00(*pRef)) {
            if (fabsf(prevloc.x - pRef->location.x) >= 1.0f || fabsf(prevloc.y - pRef->location.y) >= 1.0f ||
                fabsf(prevloc.z - pRef->location.z) >= 1.0f) {
                FUN_1401f3b50(*pRef);
            }
        }

        if (!DAT_145aa4288->pInteriorCell) {
            TESWorldSpace* pWorld = DAT_145aa4288->FUN_1400f7a80();
            Actor* pActor = AsActor(pRef);
            if (pActor)
                pActor->uiActorFlags &= ~0x2000u;
            TESObjectCELL* pNewCell = DAT_1458cf080->FUN_140113420(pRef->location.x, pRef->location.y, pWorld, false);
            if (pNewCell != pCell) {
                if (!pNewCell) {
                    bool bAllowChanges = SetThreadAllowChanges(false);
                    FUN_14040c060(pRef, oldloc);
                    DAT_145a73360->FUN_14010d770(bAllowChanges);
                    pObject->local.translate = prevloc;
                } else {
                    FUN_14040d170(pRef, 0, pWorld);
                    if (!AsActor(pRef) && pRef->Get3D() && !pRef->TestLoadedFlag(5) && !pRef->TestLoadedFlag(13)) {
                        NiNode* pDynamic = pNewCell->FUN_140267610();
                        if (pDynamic)
                            FUN_1403e1000(pRef, pDynamic, true);
                    }
                }
            }
        }
    }

    if (aiChanged & 2) {
        NiPoint3 rot;
        pObject->world.rotate.FUN_141b906a0(rot.x, rot.y, rot.z);
        bool bAllow = SetThreadAllowChanges(false);
        FUN_14040bd70(pRef, rot);
        SetThreadAllowChanges(bAllow);
    }

    pRef->handleRef.DecRefCount();
}
}   // namespace f4m_14040f9c0
#pragma pop_macro("VPAD16")
#pragma pop_macro("VPAD4")
