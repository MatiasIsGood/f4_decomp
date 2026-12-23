// src/f4staging/f4blk_1403a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1403add60
namespace f4m_1403add60 {
class TESFile;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class BGSLoadFormBuffer;
class BSExtraData;

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator*=(float afScalar)
    {
        x *= afScalar;
        y *= afScalar;
        z *= afScalar;
        return *this;
    }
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

    NiMatrix3() {}
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int i = 0; i < 3; ++i) {
            const NiRow& source = other.row[i];
            row[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 r;
        r.x = row[0].x * pt.x + row[1].x * pt.y + row[2].x * pt.z;
        r.y = row[0].y * pt.x + row[1].y * pt.y + row[2].y * pt.z;
        r.z = row[0].z * pt.x + row[1].z * pt.y + row[2].z * pt.z;
        return r;
    }
};

extern const NiPoint3 DAT_1438487b0;      // NiPoint3::UNIT_Y

class BSReadWriteLock {
public:
    uint32_t owningThread;
    volatile uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* self);
extern void FUN_141b10bf0(BSReadWriteLock* self);

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { FUN_141b10930(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
            FUN_141b10bf0(pLock);
    }

    BSReadWriteLock* pLock;
};

class BaseExtraList {
public:
    void* pHead;
    void* pTail;
    void* pFlags;
};

extern BSExtraData* FUN_140080680(const BaseExtraList* self, unsigned char acType);
extern void FUN_140084700(class ExtraDataList* self, TESForm* apOwner);
extern void FUN_140094520(class ExtraDataList* self, float afVal);
extern void FUN_140099ec0(class ExtraDataList* self, const NiPoint3& arVelocity);

class ExtraDataList {
public:
    void* pRefCount;
    BaseExtraList kExtraData;
    mutable BSReadWriteLock kLock;

    BSExtraData* GetExtraData(unsigned char acType) const
    {
        BSAutoReadLock kLocker(kLock);
        return FUN_140080680(&kExtraData, acType);
    }
};

class BGSLocalizedString {
public:
    const char* pData;
};

extern void FUN_1401b2e60(BGSLocalizedString* self, const char* apData);

class TESForm {
public:
    virtual ~TESForm();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }
};

extern void FUN_140153d70(TESForm* self, bool abInit);
extern TESFile* FUN_140153690(const TESForm* self, int aiIndex);
extern void FUN_1401549f0(unsigned int& aiID, TESFile* apFile);
extern TESForm* FUN_140152c90(unsigned int aiSearchID);
extern void FUN_140152bc0(TESForm* self);
extern bool FUN_140131f50(const TESFile* self);

class BGSLightingTemplate : public TESForm {
public:
    virtual ~BGSLightingTemplate();
};

class TESFullName {
public:
    virtual ~TESFullName();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual uint32_t GetFullNameLength() const;
    virtual const char* GetFullName() const;

    BGSLocalizedString cFullName;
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

class TESBoundObject;

class TESObjectREFR : public TESForm {
public:
    BSHandleRefObject handleRef;                               // 20
    char pad30[0x90];
    NiPoint3 angle;                                            // c0
    float padCC;
    NiPoint3 location;                                         // d0
    float padDC;
    TESBoundObject* pObjectReference;                          // e0

    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }
};

class Actor : public TESObjectREFR {};

extern NiMatrix3& FUN_140408790(const TESObjectREFR* self, NiMatrix3& arRot);
extern float FUN_1403f8540(const TESObjectREFR* self);

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (apObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class NavMesh : public TESForm {
public:
    void* pChildCell;
    void* pNavmeshVtbl;
    volatile long uiRefCount;                                  // 30
};

template <class T>
class BSTSmartPointer {
public:
    T* pPtr;

    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }
    operator T*() const { return pPtr; }
};

extern BSReadWriteLock DAT_145a05fd0;

class NavMeshArray {
public:
    NavMesh** pData;
    uint32_t uiCapacity;
    uint32_t pad0C;
    uint32_t uiSize;

    uint32_t GetSize() const { return uiSize; }
    __forceinline BSTSmartPointer<NavMesh> GetAt(uint32_t auiIndex) const
    {
        BSAutoReadLock kLocker(DAT_145a05fd0);
        NavMesh* pMesh;
        if (auiIndex >= uiSize)
            pMesh = 0;
        else
            pMesh = pData[auiIndex];
        return BSTSmartPointer<NavMesh>(pMesh);
    }
};

class TESWorldSpace {
public:
    char pad00[0x88];
    uint8_t cFlags;                                            // 88
    char pad89[0x2b8 - 0x89];
    float fNorthRotation;                                      // 2b8

    void SetNorthRotation(float afRotation) { fNorthRotation = afRotation; }
};

class BGSSaveLoadGame {
public:
    char pad00[0x360];
    uint32_t uiFlags;                                          // 360

    bool TestFlag(uint32_t auiBit) const { return (uiFlags >> auiBit) & 1; }
};

extern void FUN_140cdcd40(BGSSaveLoadGame* self, TESObjectCELL* apCell, BGSLoadFormBuffer& arBuffer);
extern bool FUN_140cdc6f0(BGSSaveLoadGame* self, TESForm* apForm, BGSLoadFormBuffer& arBuffer);

extern BGSSaveLoadGame* DAT_145a73360;
extern bool DAT_1436e9c00;
extern TESBoundObject* DAT_1459d6f40;     // north marker
extern TESBoundObject* DAT_1459d6fa0;     // water current marker

extern __declspec(thread) unsigned DAT_146a8c9c0;
extern __declspec(thread) unsigned DAT_146a8c8bc;

class MemoryContext {
public:
    explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }

    unsigned previous;
};

static inline bool SetThreadAllowChanges(bool abValue)
{
    bool bOld = !(DAT_146a8c8bc & 1);
    if (!abValue)
        DAT_146a8c8bc |= 1;
    else
        DAT_146a8c8bc &= ~1u;
    return bOld;
}

class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

extern void FUN_141b114b0(BSScrapArrayAllocator* self);
extern void FUN_141b10d00(BSTArrayBase* self);
extern void FUN_141b10fc0(BSTArrayBase* self);

extern const void* DAT_142c49db8[];       // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern const void* DAT_142c496c8[];       // BSTArrayBase::IAllocatorFunctor vtable

struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSScrapArray {
public:
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    BSScrapArray()
    {
        allocator.pHeap = 0;
        allocator.pData = 0;
        allocator.uiCapacity = 0;
        FUN_141b10d00(&base);
    }
    ~BSScrapArray()
    {
        if (allocator.pData) {
            FUN_141b114b0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
    uint32_t size() const { return base.size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(allocator.pData)[auiIndex]; }
    void Add(const T& arItem)
    {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t uiIndex = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                 allocator.uiCapacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (uiIndex != 0xffffffff) {
            T* pItem = &static_cast<T*>(allocator.pData)[uiIndex];
            if (pItem)
                *pItem = arItem;
        }
    }
};

struct RefVisitor {
    void operator()(TESObjectREFR* apRef) const;
};

template <class F>
struct SetForEachConstShimFunctor {
    SetForEachConstShimFunctor(const F& arFunctor) : rFunctor(arFunctor) {}

    const F& rFunctor;
};

extern void FUN_1403cfd50(const class RefSet* self, const void* aFunctor);

class RefSet {
public:
    char pad00[8];

    template <class F>
    void ForEach(const F& aFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim(aFunctor);
        FUN_1403cfd50(this, &kShim);
    }
};

class BSExtraData {
public:
    char pad00[0x68];
    RefSet kRefs;                                              // 68
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;                                // 30
    BSSpinLock GrassTaskLock;                                  // 38
    uint16_t sCellFlags;                                       // 40
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;                                // 48
    void* pCellData;                                           // 50
    void* pCellLand;                                           // 58
    float fWaterHeight;                                        // 60
    NavMeshArray* pNavMeshes;                                  // 68
    NiPointer<TESObjectREFR>* pReferences;                               // 70
    uint32_t uiReferencesCapacity;
    uint32_t pad7C;
    uint32_t uiReferencesSize;                                 // 80
    uint32_t pad84;
    void* spAutoWater;                                         // 88
    char WaterSet[0x30];                                       // 90
    BSSpinLock kSpinLock;                                      // c0
    TESWorldSpace* pWorldSpace;                                // c8
    void* pLoadedData;                                         // d0
    BGSLightingTemplate* pLightingTemplate;                    // d8

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    void CellRefLockExit() { kSpinLock.Unlock(); }

    void InitItem(BGSLoadFormBuffer& arBuffer);
};

extern void FUN_1403b3600(TESObjectCELL* self);
extern void FUN_1403c4720(TESObjectCELL* self);
extern TESWorldSpace* FUN_140008880(const TESObjectCELL* self);

// src: PC_PDB_2019 0x1403add60
void TESObjectCELL::InitItem(BGSLoadFormBuffer& arBuffer)
{
    MemoryContext kContext(0x67);

    if (!IsInitialized()) {
        FUN_140084700(spExtraList, this);
        if (!IsInterior()) {
            MemoryContext kNameContext(0x62);
            FUN_1401b2e60(&cFullName, 0);
        }
        FUN_140153d70(this, true);
        if (GetFullName())
            GetFullName();

        unsigned int uitempint = static_cast<unsigned int>(reinterpret_cast<size_t>(pLightingTemplate));
        if (uitempint) {
            FUN_1401549f0(uitempint, FUN_140153690(this, -1));
            pLightingTemplate = dynamic_cast<BGSLightingTemplate*>(FUN_140152c90(uitempint));
        }
    }

    bool bAllowChanges = SetThreadAllowChanges(false);
    if (!DAT_145a73360->TestFlag(1)) {
        bool bAllow = SetThreadAllowChanges(false);
        FUN_140cdcd40(DAT_145a73360, this, arBuffer);
        SetThreadAllowChanges(bAllow);
    }

    if (DAT_1436e9c00) {
        if (FUN_140153690(this, -1) && !FUN_140131f50(FUN_140153690(this, -1))) {
            FUN_1403b3600(this);
        } else {
            BSExtraData* pExtra = spExtraList->GetExtraData(0xc5);
            if (pExtra) {
                pExtra->kRefs.ForEach(RefVisitor());
            }
        }
    }

    FUN_1403c4720(this);
    BSScrapArray<Actor*> initactorsA;
    for (int i = uiReferencesSize - 1; i >= 0; --i) {
        NiPointer<TESObjectREFR> spRef(pReferences[i].m_pObject);
        if (spRef) {
            if (!spRef->IsInitialized()) {
                Actor* pActor = spRef->cFormType == 0x41 ? static_cast<Actor*>(spRef.m_pObject) : 0;
                if (pActor) {
                    initactorsA.Add(pActor);
                } else {
                    FUN_140152bc0(spRef);
                    if (!FUN_140cdc6f0(DAT_145a73360, spRef, arBuffer))
                        spRef->iFormFlags &= ~0x200000u;
                }
            }

            if (spRef->pObjectReference == DAT_1459d6f40) {
                if (IsInterior()) {
                    FUN_140094520(spExtraList, spRef->angle.z * -1.0f);
                } else if (FUN_140008880(this) && (FUN_140008880(this)->cFlags & 0x40)) {
                    FUN_140008880(this)->SetNorthRotation(spRef->angle.z * -1.0f);
                }
            }

            if (spRef->pObjectReference == DAT_1459d6fa0) {
                NiMatrix3 orient;
                orient = FUN_140408790(spRef, orient);
                NiPoint3 vec;
                vec = orient * DAT_1438487b0;
                vec *= FUN_1403f8540(spRef);
                FUN_140099ec0(spExtraList, vec);
            }
        }
    }
    CellRefLockExit();

    for (uint32_t i = 0; i < initactorsA.size(); ++i) {
        NiPointer<TESObjectREFR> spActor(initactorsA[i]);
        if (spActor) {
            FUN_140152bc0(spActor);
            if (!FUN_140cdc6f0(DAT_145a73360, spActor, arBuffer))
                spActor->iFormFlags &= ~0x200000u;
        }
    }

    if (pNavMeshes) {
        for (uint32_t i = 0;; ++i) {
            NavMeshArray* pArray = pNavMeshes;
            if (i >= pArray->GetSize())
                break;
            BSTSmartPointer<NavMesh> spNavMesh(pArray->GetAt(i));
            FUN_140152bc0(spNavMesh);
            FUN_140cdc6f0(DAT_145a73360, spNavMesh, arBuffer);
        }
    }

    SetThreadAllowChanges(bAllowChanges);
}
}   // namespace f4m_1403add60
