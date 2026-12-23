// src/f4staging/f4blk_1409b0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Actor.h"
#include "AITimer.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <new>

// @f4 0x1409ba070
namespace f4m_1409ba070 {
struct BGSLoadGameBuffer
{
    virtual void unk00() = 0;
    virtual uint8_t GetVersion() = 0;
};

struct PathingSolutionRef_1409ba070
{
    void* object;
};

struct CombatObject_1409ba070
{
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    long refCount;
};

struct RefCountedMember_1409ba070
{
    virtual void unk00() {}
    virtual void DeleteThis() {}
    long refCount;
};

struct CombatDelegate_1409ba070;

struct EventSource_1409ba070
{
    void FUN_14087a350(uint32_t event, const CombatDelegate_1409ba070* delegate);
};

struct Actor_1409ba070
{
    uint8_t unk00[0x20];
    RefCountedMember_1409ba070 pathRef;
    uint8_t unk30[0x2f8];
    EventSource_1409ba070* pCombatController;
};

struct CombatDelegate_1409ba070
{
    void* unk00;
    void* handleBits;
    void (*pFunction)();
};

struct PathingStream_1409ba070;

typedef void (*PathingStreamEntry_1409ba070)(PathingStream_1409ba070*, PathingSolutionRef_1409ba070*);

void FUN_140f3fa40(PathingStream_1409ba070* stream);

struct PathingStream_1409ba070
{
    PathingStreamEntry_1409ba070* vftable;
    void* loadGameBuffer;

    ~PathingStream_1409ba070()
    {
        FUN_140f3fa40(this);
    }
};

struct CombatFlagsObj_1409ba070
{
    uint32_t flags;
};

__declspec(noalias) void FUN_140023740(uint32_t* handle, Actor_1409ba070** actor);

struct ActorPtr_1409ba070
{
    Actor_1409ba070* p;
    Actor_1409ba070* cached;

    ActorPtr_1409ba070(uint32_t handle)
    {
        p = 0;
        FUN_140023740(&handle, &p);
    }

    ~ActorPtr_1409ba070() throw() {}
};

struct CombatTunnelPathController
{
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t unk00[0x10];
    uint32_t hActor;
    uint32_t unk1c;
    PathingSolutionRef_1409ba070 spPath;
    CombatObject_1409ba070* spTargetSelector;
    uint64_t tunnelTimer;
    uint64_t updateTimer;
    CombatFlagsObj_1409ba070 Flags;
};

extern uint32_t DAT_145a5d178;
extern uint32_t DAT_145a5ccf0;

void FUN_1411de820(CombatTunnelPathController* controller, BGSLoadGameBuffer* buffer);
void FUN_14001de60(BGSLoadGameBuffer* buffer, uint32_t* handle);
void FUN_140e8f110(uint64_t* timer, BGSLoadGameBuffer* buffer);
void FUN_1408ab020(CombatFlagsObj_1409ba070* flags, BGSLoadGameBuffer* buffer);
void FUN_140f3fa20(PathingStream_1409ba070* stream, BGSLoadGameBuffer* buffer);
void FUN_140f3fa40(PathingStream_1409ba070* stream);
CombatObject_1409ba070* FUN_14108b190(BGSLoadGameBuffer* buffer);
void FUN_1409b3be0(CombatDelegate_1409ba070* delegate, void* controller);
void FUN_1409baea0();
void FUN_1409bae80();

// src: PC_PDB_2019 0x1409ba070
void CombatTunnelPathController::LoadGame(BGSLoadGameBuffer* buffer)
{
    BGSLoadGameBuffer* stream = buffer;

    FUN_1411de820(this, stream);
    FUN_14001de60(stream, &hActor);
    FUN_140e8f110(&tunnelTimer, stream);
    FUN_140e8f110(&updateTimer, stream);

    if (stream->GetVersion() >= 0x1a)
        FUN_1408ab020(&Flags, stream);
    else
        Flags.flags |= 1;

    PathingStream_1409ba070 pathStream;
    FUN_140f3fa20(&pathStream, stream);
    pathStream.vftable[14](&pathStream, &spPath);

    CombatObject_1409ba070* loaded = FUN_14108b190(stream);
    CombatObject_1409ba070* previous = spTargetSelector;
    if (previous != loaded)
    {
        if (loaded)
            _InterlockedIncrement(&loaded->refCount);
        spTargetSelector = loaded;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            previous->DeleteThis();
    }

    ActorPtr_1409ba070 spactor(hActor);

    if (Flags.flags & 1)
    {
        if (spactor.p && spactor.p->pCombatController)
        {
            CombatDelegate_1409ba070 first;
            FUN_1409b3be0(&first, this);
            first.pFunction = &FUN_1409baea0;
            spactor.p->pCombatController->FUN_14087a350(DAT_145a5d178, &first);

            CombatDelegate_1409ba070 second;
            FUN_1409b3be0(&second, this);
            second.pFunction = &FUN_1409bae80;
            spactor.p->pCombatController->FUN_14087a350(DAT_145a5ccf0, &second);
        }
    }

    if (spactor.p)
    {
        RefCountedMember_1409ba070* obj = &spactor.p->pathRef;
        if ((_InterlockedDecrement(&obj->refCount) & 0x3ff) == 0)
            obj->DeleteThis();
    }
}
}   // namespace f4m_1409ba070

// @f4 0x1409ba250
namespace f4m_1409ba250 {
namespace ActionInput
{
    struct Data
    {
        Data(bool abData) : iUnknown00(abData) {}
        int iUnknown00;  // meaning unknown
    };
}

class CombatAnimation
{
public:
    enum ANIM {};
    static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
};

namespace BSRandom
{
    float Float(float afMin, float afMax);
}

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template<class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiUnknown00;  // meaning unknown
    BSHandleRefObject* pUnknown08;  // meaning unknown
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        const uint32_t uiIndexMask = 0x1fffff;
        const uint32_t uiAgeMask = 0x3e00000;
        const uint32_t uiInUseBit = 0x4000000;
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & uiIndexMask;
            uint32_t uiAge = uiHandle & uiAgeMask;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pUnknown08);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiUnknown00 & uiInUseBit) || (rEntry.uiUnknown00 & uiAgeMask) != uiAge
                || (aspObject.m_pObject->NiRefObject::GetRefCount() >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.m_pObject != 0;
    }
};

template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > aHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, spUnknown00);
        pUnknown08 = spUnknown00.m_pObject;
    }

    NiPointer<T> spUnknown00;  // meaning unknown
    T* pUnknown08;  // meaning unknown
};

class BSPathingNode
{
public:
    BSPathingLocation Unknown00;  // meaning unknown
    void* pUnknown30;  // meaning unknown
    NiPoint3 Unknown38;  // meaning unknown
};

class BSVirtualPathingNode;
template<> class BSTSmallArray<BSVirtualPathingNode, 2>
    : public BSTSmallArrayHeapAllocator<112>, public BSTArrayBase {};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};

template<class T, template<class> class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSPathingStart
{
    BSPathingLocation Unknown00;  // meaning unknown
    float fUnknown30;  // meaning unknown
};

struct BSPathingGoal
{
    NiPoint3 Unknown00;  // meaning unknown
    float fUnknown0C;  // meaning unknown
    BSPathingLocation Unknown10;  // meaning unknown
    float fUnknown40;  // meaning unknown
    float fUnknown44;  // meaning unknown
    float fUnknown48;  // meaning unknown
};

struct BSPathingRestrictions
{
    void* pUnknown00;  // meaning unknown
    NiPoint3 Unknown08;  // meaning unknown
    float fUnknown14;  // meaning unknown
};

struct BSPathingSearchParameters
{
    float fUnknown00;  // meaning unknown
    float fUnknown04;  // meaning unknown
    uint16_t usUnknown08;  // meaning unknown
    uint16_t usUnknown0A;  // meaning unknown
};

struct BSPathingActorAttributes
{
    float fUnknown00;  // meaning unknown
    float fUnknown04;  // meaning unknown
    float fUnknown08;  // meaning unknown
    void* pUnknown10;  // meaning unknown
    uint32_t uiUnknown18;  // meaning unknown
    uint8_t ucUnknown1C;  // meaning unknown
};

template<> class BSTSmallArray<unsigned int, 1>
    : public BSTSmallArrayHeapAllocator<4>, public BSTArrayBase {};

struct MovementActorAvoidanceParameters
{
    BSTSmallArray<unsigned int, 1> Unknown00;  // meaning unknown
    uint32_t uiUnknown18;  // meaning unknown
};

struct MeanderSettingsData
{
    uint32_t uiUnknown00;  // meaning unknown
    float fUnknown04;  // meaning unknown
    float fUnknown08;  // meaning unknown
    float fUnknown0C;  // meaning unknown
    float fUnknown10;  // meaning unknown
};

class IMovementParameters;

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

template<class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    ActorHandle hActor;
    CombatFlagsT<int> Flags;
};

class CombatObject : public NiRefObject {};
class CombatPathController : public CombatObject
{
    NiPointer<CombatPathController> spUnknown10;  // meaning unknown
};

class CombatPath : public CombatObject
{
public:
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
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
    virtual CombatPathingRequest* UnknownVirtual88() const;
    void Fail();
};

class CombatTargetSelector : public NiRefObject
{
public:
    enum PRIORITY {};
};

class CombatTargetSelectorPreferred : public CombatTargetSelector
{
public:
    CombatTargetSelectorPreferred(CombatController* apController, Actor* apTarget, PRIORITY aePriority);
};

extern SettingT<GameSettingCollection> fCombatPathingTunnelSpeed;
extern SettingT<GameSettingCollection> fCombatPathingTunnelTimeMin;
extern SettingT<GameSettingCollection> fCombatPathingTunnelTimeMax;
extern SettingT<GameSettingCollection> fCombatPathingTunnelMaximumTime;
extern float DAT_145ac7a08;

float FUN_14040f560(const TESObjectREFR* apReference, const NiPoint3& arPoint);
void FUN_140daa730(Actor* apActor, Actor* apTarget, bool abImmediate, float afTime);

class CombatTunnelPathController : public CombatPathController
{
    ActorHandle hActor;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    NiPointer<CombatTargetSelector> spTargetSelector;
    AITimer TunnelTimer;

protected:
    void EnterTunnel(Actor* apActor, CombatPath* apPath);
};

// src: PC_PDB_2019 0x1409ba250
void CombatTunnelPathController::EnterTunnel(Actor* apActor, CombatPath* apPath)
{
    if (CombatAnimation::Execute(apActor, static_cast<CombatAnimation::ANIM>(0x24), true))
    {
        const BSPathingSolution* pPath = spPath.pPtr;
        unsigned int uiNode = -1;
        for (int iNode = pPath ? static_cast<int>(pPath->CurrentPathingNodes.size) - 1 : -1;
             iNode >= 0 && uiNode == -1; --iNode)
        {
            if (static_cast<const BSPathingNode*>(pPath->CurrentPathingNodes.data)[iNode].Unknown00.uiClientData & 8)
                uiNode = iNode;
        }

        float fSpeed;
        float fDistance;
        if (uiNode < static_cast<unsigned int>(-1))
        {
            const BSPathingNode* pNodes = static_cast<const BSPathingNode*>(pPath->CurrentPathingNodes.data);
            fDistance = FUN_14040f560(apActor, pNodes[uiNode].Unknown00.Location);
            fSpeed = fCombatPathingTunnelSpeed.uValue.f;
        }
        else
        {
            fSpeed = fCombatPathingTunnelSpeed.uValue.f;
            fDistance = fSpeed;
        }
        const float fMaximumTime = fCombatPathingTunnelMaximumTime.uValue.f;
        const float fMin = fCombatPathingTunnelTimeMin.uValue.f;
        const float fMax = fCombatPathingTunnelTimeMax.uValue.f;
        const float fVariation = BSRandom::Float(fMin, fMax);
        float fTime = fVariation + fDistance / fSpeed;
        if (fTime >= fMaximumTime)
            fTime = fMaximumTime;

        AITimer& rTimer = TunnelTimer;
        rTimer.fStartTime = DAT_145ac7a08;
        rTimer.fTargetTime = fTime;
        apPath->UnknownVirtual88()->Flags.Flags |= 0xc0000000;

        CombatHandlePtr<Actor> sptarget(apActor->hCurrentCombatTarget);
        Actor* pTarget = sptarget.pUnknown08;
        if (pTarget && apActor->pCombatController)
        {
            FUN_140daa730(apActor, pTarget, false, fTime);
            void* pMemory = MemoryManager::Instance().Allocate(0x38, 0, false);
            spTargetSelector = pMemory
                ? new (pMemory) CombatTargetSelectorPreferred(apActor->pCombatController, pTarget,
                                                             static_cast<CombatTargetSelector::PRIORITY>(3))
                : 0;
        }
    }
    else
        apPath->Fail();
}
}   // namespace f4m_1409ba250
