// src/f4staging/f4blk_141180000_c_f5_mbstarray-nipoint3a-nipoint3copy-nipoint3math-nipoint3ops-nirefobjectctor.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "AITimer.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include <math.h>
#include <float.h>
#include <new.h>
#include "NiPointer.h"

// @f4 0x14118cd50
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTCTOR_SPECIAL_MEMBERS")
#pragma push_macro("NI_MAX")
#pragma push_macro("NI_MIN")
namespace f4m_14118cd50 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS

extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinBackwardDistance;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinForwardDistance;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLocationWidthMult;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetAngle;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetMaxRotateMult;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMin;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMax;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralRotateMult;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAimAngle;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAngle;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeFullSpeedRadius;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeCheckPathTime;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDistanceMin;
extern const NiPoint3 DAT_145c08da0;
extern float DAT_142d79a04;
extern float DAT_142c4caf0;
extern float DAT_145ac7a08;
extern const float DAT_1437e5128;  // TWOPI
extern SettingT<GameSettingCollection> iCombatMaintainOptimalRangeLocationCount;

class Actor;
class CombatPath;
class CombatPathController;
class CombatState;
class CombatController;
class CombatInventory;
class HandleManager;

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: stand-in body of the handle look-up (called out of line here; the same text as the const-handle form matched
    // at 0x14000ac90 for another type)
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahObject)
        : pObject(apObject)
    {
        hObject.iBits = (apObject ? DAT_1438cce04 : ahObject).iBits;
    }

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class BaseFormStandin
{
public:
    virtual ~BaseFormStandin();
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

struct ActorData
{
    NiPoint3A Angle;
    NiPoint3A Location;
    void* unknown020;
};

class Actor : public BaseFormStandin, public BSHandleRefObject
{
public:
    float GetAimHeading() const;
    float GetRadius() const;
    // src: width query on the attacker at the range calculation.
    float FUN_140d86590() const;

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    ActorData data;
};

class CombatState
{
public:
    bool CheckTargetRecentlySeen() const;
    bool GetTargetLastSuspectedLocation(NiPoint3& aLocation) const;
};

class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
    float fMinRange;
    float fMaxRange;
};

class CombatAIFormulas
{
public:
    static void CalcOptimalRanges(Actor* apActor, const NiPoint3& aLocation, CombatRange& aRange);
};

class ActorStance
{
public:
    ActorStance() : unknown000(false), unknown001(false), unknown002(false) {}
    bool unknown000;
    bool unknown001;
    bool unknown002;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aValue) : value(aValue) {}
    T value;
};

class CombatInventory
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    float unknown1b0;
    uint32_t unk1b4;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint32_t unk1d8;
    float unknown1dc;
};

class CombatController
{
public:
    bool CheckStraightPath(NiPoint3& aLocation, float afSpeed, float afRadius, CombatFlagsT<int> aFlags) const;
    bool CheckAim(const ActorStance& aStance, const NiPoint3& aLocation, const NiPoint3& aTargetLocation) const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetAttackerHandle() const { return hAttacker; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, GetAttackerHandle()); }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetHandle() const { return hTarget; }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(pCachedTarget, GetTargetHandle()); }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    void* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    uint64_t unk058;
    uint64_t unk060;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    Actor* pCachedAttacker;
    Actor* pCachedTarget;
};

class CombatBehaviorController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatPositionMap
{
public:
    void CalculateUnreservedArc(Actor* apActor, const NiPoint3& aLocation, float afDistance, float& afLeftAngle, float& afRightAngle) const;

};


// The combat position map singleton (CombatPositionMap::pinstanceS).
extern CombatPositionMap* DAT_145a5cd58;

class BGSSaveGameBuffer;
class BGSLoadFormBuffer;

class CombatPath : public NiRefObject
{
public:
    enum SPEED {};
    enum DIRECTION {};
    virtual ~CombatPath();
    virtual unsigned int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();

    static float CalculateSpeed(Actor* apActor, SPEED aeSpeed, DIRECTION aeDirection);
    void AddPathController(CombatPathController* apController);
};

template <class T>
class CombatObjectHandle : public BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >
{
public:
    CombatObjectHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahObject) : BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(ahObject) {}
    CombatObjectHandle(const CombatObjectHandle& arOther) : BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(arOther) {}
};

class CombatPathController : public NiRefObject
{
public:
    CombatPathController() {}
    virtual ~CombatPathController();

    NiPointer<CombatPath> pPath;

    // Q14: the engine's heap operators for its path controllers (allocation through the memory manager)
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMemory) { MemoryManager::Instance().Deallocate(pvMemory, false); }
};

class CombatApproachTargetPathController : public CombatPathController
{
public:
    CombatApproachTargetPathController(CombatObjectHandle<Actor> ahTarget, float afRange, float afFullSpeedRadius) : hTarget(ahTarget)
    {
        unknown024 = FLT_MAX;
        unknown028 = 5;
        unknown01c = afRange;
        unknown020 = afFullSpeedRadius + afRange;
        unknown02c = -FLT_MAX;
        unknown030 = -FLT_MAX;
        unknown034 = 2;
    }
    CombatObjectHandle<Actor> hTarget;
    float unknown01c;
    float unknown020;
    float unknown024;
    unsigned int unknown028;
    float unknown02c;
    float unknown030;
    unsigned int unknown034;
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateStraightPath(Actor* apActor, const NiPoint3& aLocation, float afSpeed, CombatFlagsT<__int64> aFlags);
};

namespace BSRandom
{
unsigned int UnsignedInt();
}

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    uint32_t QAllocSize() const { return uiAllocSize; }
    void Deallocate();
    void* QBuffer() { return uiUsingInternalBuffer ? static_cast<void*>(Buffer.InternalA) : Buffer.pExternal; }
    const void* QBuffer() const
    {
        return uiUsingInternalBuffer ? static_cast<const void*>(Buffer.InternalA) : Buffer.pExternal;
    }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <uint32_t SizeValue>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    uint32_t QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[SizeValue + 8];
    } ExtendedBuffer;
};

template <class ElementType, class ArrayAllocator = BSTArrayHeapAllocator>
class BSTArray : public ArrayAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    ElementType& operator[](uint32_t aiIndex) { return static_cast<ElementType*>(ArrayAllocator::QBuffer())[aiIndex]; }
    const ElementType& operator[](uint32_t aiIndex) const { return static_cast<const ElementType*>(ArrayAllocator::QBuffer())[aiIndex]; }
    uint32_t GetSize() const { return size; }

    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        ElementType* pItems = static_cast<ElementType*>(ArrayAllocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            pItems[i].~ElementType();
        }
    }

    void Clear(bool abFreeMemory)
    {
        if (ArrayAllocator::QBuffer()) {
            DestructItems(0, size);
            if (abFreeMemory) {
                ArrayAllocator::Deallocate();
            }
            size = 0;
        }
    }

    template <class ItemArgument>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, ItemArgument aArg)
    {
        ElementType* pItems = static_cast<ElementType*>(ArrayAllocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            new (&pItems[i]) ElementType(aArg);
        }
    }

    template <class FirstArgument, class SecondArgument>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, FirstArgument aFirst, SecondArgument aSecond)
    {
        ElementType* pItems = static_cast<ElementType*>(ArrayAllocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            new (&pItems[i]) ElementType(aFirst, aSecond);
        }
    }

    uint32_t AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<ArrayAllocator>(this), ArrayAllocator::QAllocSize(), sizeof(ElementType));
    }

    uint32_t Add(const ElementType& aItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) {
            ConstructItems<const ElementType&>(uiIndex, 1, aItem);
        }
        return uiIndex;
    }

    template <class FirstArgument, class SecondArgument>
    uint32_t Add(FirstArgument aFirst, SecondArgument aSecond)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) {
            ConstructItems<FirstArgument, SecondArgument>(uiIndex, 1, aFirst, aSecond);
        }
        return uiIndex;
    }

    bool InsertUninitialized(uint32_t aiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<ArrayAllocator>(this), ArrayAllocator::QBuffer(),
            ArrayAllocator::QAllocSize(), aiIndex, sizeof(ElementType));
    }

    bool Insert(uint32_t aiIndex, const ElementType& aValue)
    {
        const bool bInserted = InsertUninitialized(aiIndex);
        if (bInserted) {
            ConstructItems<const ElementType&>(aiIndex, 1, aValue);
        }
        return bInserted;
    }
};

template <class ElementType, uint32_t CountValue>
class BSTSmallArray : public BSTArray<ElementType, BSTSmallArrayHeapAllocator<sizeof(ElementType) * CountValue> >
{
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(ElementType) * CountValue> ArrayAllocatorType;

};

template <class TupleFirstType, class TupleSecondType>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TupleFirstType& arFirst, const TupleSecondType& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

    TupleFirstType First;
    TupleSecondType Second;
};

namespace TupleUtils
{
template <class TupleFirstType, class TupleSecondType>
struct SecondObjectSortingFunctor
{
};
}

template <class ElementType, class SortingFunctorType, class ArrayAllocatorType>
uint32_t ArrayPartitionRecursive(BSTArray<ElementType, ArrayAllocatorType>& aArray, const SortingFunctorType& aFunctor, uint32_t auiBegin, uint32_t auiEnd);
template <class ElementType, class SortingFunctorType, class ArrayAllocatorType>
void ArrayQuickSortRecursive(BSTArray<ElementType, ArrayAllocatorType>& aArray, const SortingFunctorType& aFunctor, uint32_t auiBegin, uint32_t auiEnd);

class CombatBehaviorMaintainOptimalRange
{
protected:
    bool CreatePath();

public:
    NiPointer<CombatPath> spPath;
    AITimer CheckPathTimer;
    NiPoint3 TargetLocation;
};


// src: PC_PDB_2019 (CombatBehaviorRangedMovement.obj): this file's own angle constants, set at startup
extern const float DAT_1437e512c;                             // DEG_TO_RAD
static const float DAT_145ad9de8 = DAT_1437e512c;             // DEG_1
static const float DAT_145ad9e68 = DAT_145ad9de8 * 90.0f;     // DEG_90
static const float DAT_145ad9e34 = DAT_145ad9de8 * 180.0f;    // DEG_180
static const float DAT_145ad9e6c = DAT_145ad9de8 * 360.0f;    // DEG_360

#define NI_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define NI_MAX(a, b) (((a) > (b)) ? (a) : (b))
inline float GetAngleDelta(float afAngle1, float afAngle2, float& arSign)
{
    float fDelta = afAngle2 - afAngle1;
    arSign = 0.0f;
    if (fDelta != 0.0f)
    {
        arSign = 1.0f;
        if (fDelta < 0.0f)
        {
            if (fDelta > -3.1415927f)
            {
                fDelta = -fDelta;
                arSign = -1.0f;
            }
            else
            {
                fDelta += DAT_1437e5128;
            }
        }
        else if (fDelta > 3.1415927f)
        {
            arSign = -1.0f;
            fDelta = DAT_1437e5128 - fDelta;
        }
    }
    return fabsf(fDelta);
}
inline float Smaller(float a, float b) { return a < b ? a : b; }

// src: PC_PDB_2019 0x14118cd50
bool CombatBehaviorMaintainOptimalRange::CreatePath()
{
    bool bResult = false;
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());
    CombatController* pCombatController = DAT_146a8c8f0->pController->pCombatController;
    if (pCombatController->pCombatState->CheckTargetRecentlySeen()
        && pCombatController->pCombatState->GetTargetLastSuspectedLocation(TargetLocation))
    {
        __declspec(align(16)) NiPoint3A kTargetA;
        kTargetA = TargetLocation;
        __declspec(align(16)) NiPoint3A kDiff;
        kDiff = spattacker->data.Location - kTargetA;
        NiPoint3 targetVec = kDiff;
        float fDistanceToTarget = targetVec.UnitizeGetLength();
        CombatRange optimalRange;
        CombatAIFormulas::CalcOptimalRanges(spattacker, TargetLocation, optimalRange);
        bool bBeyondMax = fDistanceToTarget > optimalRange.fMaxRange;
        float fRange = optimalRange.fMaxRange;
        if (!bBeyondMax)
            fRange = optimalRange.fMinRange;
        const float fForward = fCombatMaintainOptimalRangeMinForwardDistance.uValue.f;
        if (bBeyondMax)
            fDistanceToTarget = NI_MIN(fRange, fDistanceToTarget - fForward);
        else
            fDistanceToTarget = NI_MAX(fRange, fCombatMaintainOptimalRangeMinBackwardDistance.uValue.f + fDistanceToTarget);
        float fSettingLimit = Smaller(pCombatController->pCombatInventory->unknown1b0, pCombatController->pCombatInventory->unknown1dc);
        if (fDistanceToTarget < fSettingLimit)
        {
            float fWidthRatio = spattacker->FUN_140d86590() / fDistanceToTarget;
            float funreservedLeftAngle = DAT_145ad9e68;
            float funreservedRightAngle = DAT_145ad9e68;
            DAT_145a5cd58->CalculateUnreservedArc(spattacker, TargetLocation, fDistanceToTarget, funreservedLeftAngle, funreservedRightAngle);
            float fAngle;
            if (targetVec.x == 0.0f && targetVec.y == 0.0f)
            {
                fAngle = fmodf(spattacker->GetAimHeading() - DAT_145ad9e34, DAT_145ad9e6c);
                if (fAngle < 0.0f)
                    fAngle += DAT_145ad9e6c;
            }
            else
            {
                fAngle = targetVec.GetZAngleFromVector();
            }
            float fSign;
            float fAngleDiff = GetAngleDelta(sptarget->GetAimHeading(), fAngle, fSign);
            bool bNegative = fSign < 0.0f;
            if (fAngleDiff < fCombatMaintainOptimalRangeSwitchDirectionAimAngle.uValue.f * DAT_145ad9de8)
            {
                float fFirstAngle = bNegative ? funreservedRightAngle : funreservedLeftAngle;
                float fSecondAngle = bNegative ? funreservedLeftAngle : funreservedRightAngle;
                bool bSwitchSide = false;
                if (fFirstAngle < fCombatMaintainOptimalRangeSwitchDirectionAngle.uValue.f * DAT_145ad9de8 && fSecondAngle > fFirstAngle + fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle.uValue.f * DAT_145ad9de8)
                    bSwitchSide = true;
                else if (fSecondAngle > fCombatMaintainOptimalRangeSwitchDirectionAngle.uValue.f * DAT_145ad9de8)
                    bSwitchSide = BSRandom::UnsignedInt() < 0x7fffffffu;
                if (bSwitchSide)
                {
                    fAngleDiff = -fAngleDiff;
                    fSign = -fSign;
                    bNegative = !bNegative;
                }
            }
            float fArcLimit = fCombatMaintainOptimalRangeOffsetAngle.uValue.f * DAT_145ad9de8;
            float fOffsetLimit = fCombatMaintainOptimalRangeOffsetMaxRotateMult.uValue.f * fArcLimit;
            float fAngleOffset = 0.0f;
            if (bBeyondMax && fAngleDiff < fCombatMaintainOptimalRangeLateralAimAngleMin.uValue.f * DAT_145ad9de8)
            {
                float fOffsetAngle = fCombatMaintainOptimalRangeLateralRotateMult.uValue.f * fWidthRatio;
                float fRemainingAngle = fCombatMaintainOptimalRangeLateralAimAngleMin.uValue.f * DAT_145ad9de8 - fAngleDiff;
                if (fOffsetAngle >= fRemainingAngle)
                    fOffsetAngle = fRemainingAngle;
                float fSideAngle = bNegative ? funreservedRightAngle : funreservedLeftAngle;
                if (fOffsetAngle >= fSideAngle)
                    fOffsetAngle = fSideAngle;
                fAngleOffset = fOffsetAngle;
                bool bRightGreater = funreservedRightAngle > funreservedLeftAngle;
                if (bRightGreater == bNegative)
                {
                    if (!bRightGreater)
                    {
                        if (funreservedRightAngle < fArcLimit)
                        {
                            float fTestAngle = fAngleOffset * 2.0f + funreservedRightAngle;
                            if (funreservedLeftAngle > fTestAngle)
                            {
                                float fValue = fArcLimit - funreservedRightAngle;
                                if (fValue >= fOffsetLimit)
                                    fValue = fOffsetLimit;
                                float fHalfDifference = (funreservedLeftAngle - funreservedRightAngle) * 0.5f;
                                if (fValue >= fHalfDifference)
                                    fValue = fHalfDifference;
                                if (fAngleOffset <= fValue)
                                    fAngleOffset = fValue;
                            }
                        }
                    }
                    else if (funreservedLeftAngle < fArcLimit)
                    {
                        float fTestAngle = fAngleOffset * 2.0f + funreservedLeftAngle;
                        if (funreservedRightAngle > fTestAngle)
                        {
                            float fValue = fArcLimit - funreservedLeftAngle;
                            if (fValue >= fOffsetLimit)
                                fValue = fOffsetLimit;
                            float fHalfDifference = (funreservedRightAngle - funreservedLeftAngle) * 0.5f;
                            if (fValue >= fHalfDifference)
                                fValue = fHalfDifference;
                            if (fAngleOffset <= fValue)
                                fAngleOffset = fValue;
                        }
                    }
                }
                fAngleOffset *= fSign;
            }
            else
            {
                if (funreservedRightAngle + funreservedLeftAngle < fArcLimit * 2.0f)
                {
                    bool bRightGreater = funreservedRightAngle > funreservedLeftAngle;
                    const float fSpread = fabsf(funreservedRightAngle - funreservedLeftAngle);
                    fAngleOffset = NI_MIN(fSpread * 0.5f, fOffsetLimit);
                    if (bBeyondMax && fAngleDiff < fCombatMaintainOptimalRangeLateralAimAngleMax.uValue.f * DAT_145ad9de8)
                    {
                        float fSideAngle = bNegative ? funreservedRightAngle : funreservedLeftAngle;
                        float fRemainingAngle = fCombatMaintainOptimalRangeLateralAimAngleMax.uValue.f * DAT_145ad9de8 - fAngleDiff;
                        fSideAngle = NI_MIN(fSideAngle, fRemainingAngle);
                        if (bRightGreater == bNegative)
                        {
                            fAngleOffset = NI_MAX(fAngleOffset, (fSideAngle + fAngleOffset) * 0.5f);
                        }
                        else
                        {
                            fAngleOffset = NI_MAX((fSideAngle - fAngleOffset) * 0.5f, 0.0f);
                        }
                        fAngleOffset *= fSign;
                    }
                    else
                    {
                        fAngleOffset *= bRightGreater ? -1.0f : 1.0f;
                    }
                }
                else
                {
                    if (funreservedLeftAngle < fArcLimit)
                    {
                        fAngleOffset = fArcLimit - funreservedLeftAngle;
                        if (fAngleOffset >= fOffsetLimit)
                            fAngleOffset = fOffsetLimit;
                        fAngleOffset = -fAngleOffset;
                    }
                    else if (funreservedRightAngle < fArcLimit)
                    {
                        fAngleOffset = fArcLimit - funreservedRightAngle;
                        if (fAngleOffset >= fOffsetLimit)
                            fAngleOffset = fOffsetLimit;
                    }
                }
                if (bNegative)
                {
                    fAngleOffset = NI_MIN(fAngleOffset, fAngleDiff - fCombatMaintainOptimalRangeLateralAimAngleMin.uValue.f * DAT_145ad9de8);
                }
                else
                {
                    fAngleOffset = NI_MAX(fAngleOffset, fCombatMaintainOptimalRangeLateralAimAngleMin.uValue.f * DAT_145ad9de8 - fAngleDiff);
                }
            }
            fAngle += fAngleOffset;
            BSTSmallArray<NiPoint3, 8> locationArray;
            float fStepSign = -1.0f;
            for (unsigned int uiIndex = 1; uiIndex < (unsigned int)(iCombatMaintainOptimalRangeLocationCount.uValue.i + 1); ++uiIndex)
            {
                float fLocationAngle = (float)(uiIndex / 2) * fStepSign * fWidthRatio * fCombatMaintainOptimalRangeLocationWidthMult.uValue.f + fAngle;
                fStepSign *= -1.0f;
                NiPoint3 kLocation(DAT_145c08da0);
                kLocation.x = sinf(fLocationAngle);
                kLocation.y = cosf(fLocationAngle);
                kLocation *= fDistanceToTarget;
                kLocation += TargetLocation;
                locationArray.Add(kLocation);
            }
            float fMinRadius = fCombatMaintainOptimalRangeDistanceMin.uValue.f;
            float fRadius = spattacker->GetRadius() * 2.0f;
            fRadius = NI_MAX(fRadius, fMinRadius);
            float fSpeed = CombatPath::CalculateSpeed(spattacker, (CombatPath::SPEED)2, (CombatPath::DIRECTION)(bBeyondMax ? 0 : 1));
            ActorStance stance;
            BSTSmallArray<BSTTuple<NiPoint3, float>, 5> secondaryLocationArray;
            NiPoint3 chosenLocation(DAT_145c08da0);
            NiPoint3 newLocation;
            for (uint32_t uiIndex = 0; uiIndex < locationArray.size; ++uiIndex)
            {
                newLocation = locationArray[uiIndex];
                if (!pCombatController->CheckStraightPath(newLocation, fSpeed, fRadius, 3))
                    continue;
                NiPoint3& kLocation = locationArray[uiIndex];
                float fDeltaX = kLocation.x - newLocation.x;
                float fDeltaY = kLocation.y - newLocation.y;
                float fDistanceSquared = fDeltaX * fDeltaX + fDeltaY * fDeltaY;
                if (fDistanceSquared > DAT_142c4caf0)
                {
                    secondaryLocationArray.Add(newLocation, fDistanceSquared);
                }
                else if (pCombatController->CheckAim(stance, newLocation, TargetLocation))
                {
                    chosenLocation = newLocation;
                    bResult = true;
                    break;
                }
            }
            if (!bResult && secondaryLocationArray.size != 0)
            {
                if (secondaryLocationArray.size > 1)
                {
                    uint32_t uiLastIndex = secondaryLocationArray.size - 1;
                    if (uiLastIndex != 0)
                    {
                        TupleUtils::SecondObjectSortingFunctor<NiPoint3, float> kSortingFunctor;
                        uint32_t uiPartition = ArrayPartitionRecursive(secondaryLocationArray, kSortingFunctor, 0, uiLastIndex);
                        if (uiPartition != 0)
                            ArrayQuickSortRecursive(secondaryLocationArray, kSortingFunctor, 0, uiPartition - 1);
                        if (uiPartition < secondaryLocationArray.size - 1)
                            ArrayQuickSortRecursive(secondaryLocationArray, kSortingFunctor, uiPartition + 1, uiLastIndex);
                    }
                }
                for (uint32_t uiIndex = 0; uiIndex < secondaryLocationArray.size; ++uiIndex)
                {
                    if (pCombatController->CheckAim(stance, secondaryLocationArray[uiIndex].First, TargetLocation))
                    {
                        chosenLocation = secondaryLocationArray[uiIndex].First;
                        bResult = true;
                        break;
                    }
                }
            }
            if (bResult)
            {
                spPath = CombatPathUtilities::CreateStraightPath(spattacker, chosenLocation, DAT_142d79a04, 2);
                spPath->AddPathController(bBeyondMax ? new CombatApproachTargetPathController(DAT_146a8c8f0->pController->pCombatController->GetTargetHandle(), fRange, fCombatMaintainOptimalRangeFullSpeedRadius.uValue.f) : nullptr);
                spPath->Start();
                float fCheckPathInterval = fCombatMaintainOptimalRangeCheckPathTime.uValue.f;
                CheckPathTimer.fStartTime = DAT_145ac7a08;
                CheckPathTimer.fTargetTime = fCheckPathInterval;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14118cd50
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTCTOR_SPECIAL_MEMBERS")
#pragma pop_macro("NI_MAX")
#pragma pop_macro("NI_MIN")
