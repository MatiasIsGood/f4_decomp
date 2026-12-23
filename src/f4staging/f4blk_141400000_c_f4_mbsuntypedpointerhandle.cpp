// src/f4staging/f4blk_141400000_c_f4_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTEventSink.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include "NiPoint3.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x14140ca00
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_14140ca00 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14140ca00 (function name, parameters and the local)
// src: PDB 1.10.155 (class, member, method, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& aRhs);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& aRhs);

    void* pData;
};

// src: PDB 1.10.155 (base, IncRefCount, DecRefCount, QRefCount, IsHandleValid, QHandleEntryIndex, ClearHandleEntryIndex and
// SetHandleEntryIndex; a private stand-in because the shared header declares no QRefCount)
class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QRefCount() const { return m_uiRefCount & 0x3ff; }
    bool IsHandleValid() const { return QRefCount() != 0; }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
    void ClearHandleEntryIndex();
    void SetHandleEntryIndex(unsigned int auiIndex);
};

// src: PDB 1.10.155 (class template, base, the constructors and assignments; a private stand-in because the shared header declares no constructors)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int aiVal) : Handle()
    {
        this->iBits = aiVal;
    }

    const BSPointerHandle& operator=(const Handle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
    const BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

class BSAnimationGraphManager;
class BSAnimationGraphChannel;
class BShkbAnimationGraph;
class NiAVObject;
template <class T> class BSScrapArray;
template <class T, template <class> class TRefCountPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class, virtual slots, NotifyAnimationGraph and its parameter; a private stand-in because the shared header declares no NotifyAnimationGraph)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
protected:
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
public:
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>&) const;
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void DoFailedToLoadGraph() const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >&);
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ShouldUpdateAnimation() const;
    virtual unsigned int GetGraphVariableCacheSize() const;
private:
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, bool& arbOut) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, int& ariOut) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, float& arfOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, int& arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, float& arOut) const;
public:
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);

    bool NotifyAnimationGraph(const BSFixedString& arEventName) { return NotifyAnimationGraphImpl(arEventName); }
};

class TESObjectREFR;
class TrapData;
class HandleManager;

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), the invalid reference handle: a .rdata handle with no name in the shared map beyond its address
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

// src: PDB 1.10.155 (class template, GetHandle and CreateHandle with their parameters)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;

    static HandleType CreateHandle(T* apPtr);
    static HandleType GetHandle(T* apPtr)
    {
        if (apPtr && !apPtr->QRefCount())
            return DAT_1438cce04;
        return CreateHandle(apPtr);
    }
};

class ActorCause;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSLocation;
class BGSOutfit;
class BGSObjectInstance;
class BGSScene;
class BSFaceGenNiNode;
class DialogueResponse;
class ExtraDataList;
class MagicCaster;
class MagicTarget;
class TargetEntry;
class TESActorBase;
class TESBoundObject;
class TESPackage;
class TESTopicInfo;
class TrapEntry;
class BGSEquipIndex;
class BGSEquipSlot;
enum BIPED_OBJECT
{
};
enum RESET_3D_FLAGS
{
};
enum ITEM_REMOVE_REASON
{
};
namespace MagicSystem
{
    enum CastingSource
    {
    };
}
// src: PDB 1.10.155 (bases, virtual slots 74 to 112 in descending order for overload groups, GetHandle, the size, 0x110; a private
// stand-in because the shared header declares no virtual list)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool, BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() { return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(this); }

    uint8_t unknown0b8[0x58];
};

// src: PDB 1.10.155 (class, members, the constructor with its parameters)
class TrapData
{
public:
    TrapData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrap, float afDamage, float afPushBack,
             const hkVector4f& akPushbackVector, const hkVector4f& akHitLocation, unsigned int aeMaterial, float afStagger)
        : hTrap(ahTrap), fDamage(afDamage), fLeveledDamage(0.0f), fMinVelocity(0.0f), fPushBack(afPushBack), fDeathPushback(0.0f),
          fStagger(afStagger), bContinuous(false), kPushbackVector(akPushbackVector), kHitLocation(akHitLocation), eMaterial(aeMaterial)
    {
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTrap;    // 00
    float fDamage;                                                           // 04
    float fLeveledDamage;                                                    // 08
    float fMinVelocity;                                                      // 0c
    float fPushBack;                                                         // 10
    float fDeathPushback;                                                    // 14
    float fStagger;                                                          // 18
    bool bContinuous;                                                        // 1c
    hkVector4f kPushbackVector;                                              // 20
    hkVector4f kHitLocation;                                                 // 30
    unsigned int eMaterial;                                                  // 40
    uint8_t unknown044[0xc];
};

// src: PDB 1.10.155 (member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

namespace BSScript
{
    // src: PDB 1.10.155 (enumeration)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3
        };
    };

    // src: PDB 1.10.155 (class, virtual slots)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (class template, members)
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            T Message;                             // 08
            mutable BSFixedString sCachedValue;    // 10
        };
    }

    // src: PDB 1.10.155 (class, virtual slots; the PostCachedErrorToLogger overloads are declared in descending slot order)
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();    // 000
        virtual void unknown008();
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
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage&, ErrorLogger::Severity) const;    // 1e8
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage&, unsigned int, ErrorLogger::Severity) const;    // 1e0
    };
}

namespace GameScript
{
    namespace
    {
        void mem_ObjectReference_ProcessTrapHit(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, TESObjectREFR* arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9, int arg10, float arg11);
    }
}

namespace GameScript
{
    namespace
    {
        void mem_ObjectReference_ProcessTrapHit(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, TESObjectREFR* arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9, int arg10, float arg11)
        {
            if (arg1)
            {
                TrapData kdata(arg1->GetHandle(), arg2, arg3, hkVector4f(arg4, arg5, arg6, 0.0f), hkVector4f(arg7, arg8, arg9, 0.0f), arg10, arg11);
                apSelf->DoTrap(kdata);
            }
            else
            {
                apVM->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot process a None trap"), auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
        }
    }
}
}   // namespace f4m_14140ca00
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
