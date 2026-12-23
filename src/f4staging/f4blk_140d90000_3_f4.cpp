// src/f4staging/f4blk_140d90000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueOwner.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140d93b00
namespace f4m_140d93b00 {
// src: PC_PDB_2019 0x140d93b00 (function name, parameters and local)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in
// types; untouched ranges are gaps named by their offset)

class BGSKeyword;
class TBO_InstanceData;
template <class TElement> class BSScrapArray;
class LipSynchAnim;
struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent
{
    struct Event;
}

namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}

namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator this function sets)
enum MEM_CONTEXT
{
    MC_AI_DIALOGUE = 0x72
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (class AutoMemContext: the member, the constructor, the destructor, Enter and Leave with their parameters)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine) { Enter(memContext, overridable, apFile, aiLine); }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

namespace BSResource
{
    template <class Traits>
    class EntryDB;

    template <class EntryType, class Database>
    class RHandleType;
}

namespace LipSynchAnimDB
{
    struct DBTraits;
}

// The lip-synch entry database's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised instance pointer of the database's singleton base (src: PDB 1.10.155), which the game
// reads where the code releases a handle.
extern BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    // src: PDB 1.10.155 (member, the destructor)
    struct EntryBase
    {
        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (member, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry<T, Args>* pNext;  // 18
        T Data;                 // 20
    };

    // src: PDB 1.10.155 (the nested notification class, its virtual destructor; the size, 0x100)
    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();

        private:
            uint8_t unknown008[0x10];
        };

    private:
        uint8_t unknown000[0x100];
    };

    // src: PDB 1.10.155 (the CArgs member type)
    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
        typedef Entry<typename Traits::DataType, CArgs> EntryType;
    };

    // src: PDB 1.10.155 (member, ReleaseEntryAction); a private stand-in until include/ has it
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);

        uint8_t unknown000[0x10];
    };

    // src: PDB 1.10.155 (member, Push); a private stand-in until include/ has it
    template <class EntryType>
    struct EntryQueue
    {
        void Push(EntryType* apEntry);

        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (members, Push and its parameters)
    template <class EntryType, unsigned int BucketCount>
    struct EntryBucketQueue
    {
        void Push(EntryType* apEntry, unsigned int auiStepDelay)
        {
            unsigned int uiIndex = uiStep + auiStepDelay;
            uiIndex &= (BucketCount - 1);
            Buckets[uiIndex].Push(apEntry);
        }

        EntryQueue<EntryType> Buckets[BucketCount];  // 000
        volatile unsigned int uiStep;
    };

    // src: PDB 1.10.155 (base, ReleaseQueue, Release and QueueRelease with their parameters)
    template <class Traits>
    struct EntryDBBase : protected EntryDBBaseUtil
    {
        void Release(typename Traits::EntryType* apEntry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
                QueueRelease(apEntry);
        }

        void QueueRelease(typename Traits::EntryType* apEntry) { ReleaseQueue.Push(apEntry, 1); }

        uint8_t unknown010[0x25f0];
        EntryBucketQueue<typename Traits::EntryType, 2> ReleaseQueue;  // 2600
    };

    // src: PDB 1.10.155 (bases, the handle type name is ours); a private stand-in until include/ has it
    template <class Traits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > >
    {
    public:
        typedef RHandleType<Entry<typename Traits::DataType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>, EntryDB<Traits> >
            HandleType;
    };

    // src: PDB 1.10.155 (members, the constructors, the destructor, GetPtr, Release and their parameters)
    template <class EntryType, class Database>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        RHandleType(RHandleType&& arHandle);
        ~RHandleType() { Release(pEntry); }

        static void Release(EntryType* apEntry)
        {
            if (apEntry)
                DAT_1458d0790->Release(apEntry);
        }

        EntryType* GetPtr() const { return pEntry; }
        bool operator!() const { return pEntry == 0; }
        EntryType* operator->() const { return pEntry; }

        EntryType* pEntry;
    };
}

namespace LipSynchAnimDB
{
    // src: PDB 1.10.155 (the data type name is ours)
    struct DBTraits
    {
        typedef LipSynchAnim* DataType;
        struct ArgsType;
    };

    // src: PC_PDB_2019 0x1401d6fb0, 0x1401d7210 (Request and Demand with their parameters); a private stand-in until include/ has it
    BSResource::ErrorCode Request(const char* apNameText, BSResource::RHandleType<BSResource::Entry<LipSynchAnim*,
                                                                                                       BSResource::EntryDBTraits<DBTraits,
                                                                                                                               BSResource::EntryDB<DBTraits> >::CArgs>,
                                                                                                     BSResource::EntryDB<DBTraits> >& arResult);
    BSResource::ErrorCode Demand(const char* apNameText, BSResource::RHandleType<BSResource::Entry<LipSynchAnim*,
                                                                                                      BSResource::EntryDBTraits<DBTraits,
                                                                                                      BSResource::EntryDB<DBTraits> >::CArgs>,
                                                                                                    BSResource::EntryDB<DBTraits> >& arResult);
}

// src: PDB 1.10.155 (class IMovementState: the virtual destructor)
class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PDB 1.10.155 (class ActorState: the base and the bit-field members; the size, 0x10)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
    unsigned int : 10;
};

// src: PDB 1.10.155 (class MagicTarget; the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (class IKeywordFormBase: the virtual slots)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const = 0;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const = 0;
};

// src: PDB 1.10.155 (class IPostAnimationChannelUpdateFunctor: the virtual destructor)
class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

// src: PDB 1.10.155 (class template BSTEventSource: the size)
template <class TEvent>
class BSTEventSource
{
public:
    uint8_t unknown000[0x58];
};

// src: PDB 1.10.155 (class AIProcess: SetLipAnim)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e3c270 (SetLipAnim with its parameter)
    void SetLipAnim(const BSResource::RHandleType<BSResource::Entry<LipSynchAnim*,
                                                                       BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,
                                                                                               BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,
                                                                     BSResource::EntryDB<LipSynchAnimDB::DBTraits> >& arhLipSynchAnim);
};

// src: PDB 1.10.155 (class TESObjectREFR: the bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    uint8_t unknown0b8[0x58];
};

// src: PDB 1.10.155 (class Actor: the bases; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent>
{
public:
    void LoadLipFile(const char* apSoundFile, bool abQue);

    uint8_t unknown2d0[0x30];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x188];
};

// the player reference (TESObjectREFR::pPlayerRefr, src: PDB 1.10.155); a global the shared map does not name
extern TESObjectREFR* DAT_1459d6fd0;

void Actor::LoadLipFile(const char* apSoundFile, bool abQue)
{
    if (apSoundFile == 0)
        return;

    AutoMemContext memContext(MC_AI_DIALOGUE, false, __FILE__, __LINE__);
    BSResource::EntryDB<LipSynchAnimDB::DBTraits>::HandleType hanim;
    if (abQue && this != DAT_1459d6fd0)
        LipSynchAnimDB::Request(apSoundFile, hanim);
    else
        LipSynchAnimDB::Demand(apSoundFile, hanim);

    pCurrentProcess->SetLipAnim(hanim);
}
}   // namespace f4m_140d93b00

// @f4 0x140d93cd0
namespace f4m_140d93cd0 {
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x18];
};

class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

class ObjectRefHandle
{
public:
    ObjectRefHandle(const ObjectRefHandle& arRHS) : raw(arRHS.raw) {}
    const unsigned int* GetBits() const { return &raw.iHandle; }

    BSUntypedPointerHandle raw;
};

__declspec(noalias) bool FUN_14000ac90(const unsigned int* apHandle, NiPointer<TESObjectREFR>& arSmartPointer);

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arRHS);

    void* pData;
};

class TESIdleForm
{
public:
    unsigned char pad00[0x50];
    BSFixedString AnimEventName;
    BSFixedString AnimFileName;
};

class Actor;

class AIProcess
{
public:
    bool FUN_140e6fb00() const;
    void SetPickNewIdle(bool abPickNewIdle);
    ObjectRefHandle FUN_140e45db0(int aeType) const;
    TESIdleForm* GetTalkIdle() const;
    bool FUN_140e35510(Actor& arActor, int aeDefaultObject, TESIdleForm* apIdle, bool abTestConditions,
                          TESObjectREFR* apTarget);
    bool GetPickNewIdle() const;
    unsigned short GetTryTalkAmount();
    void SetTryTalkTimer(float afTimer);
    void SetPlayingPCap(bool abPlaying);
    void FUN_140e39110(bool abValue);
    void FUN_140e39150(bool abValue);
};

namespace PowerArmor {
bool QActorInPowerArmor(const Actor& arActor);
}

const char* BSstristr(const char* apString, const char* apSearch);

template <unsigned int N>
class BSStaticStringT
{
public:
    BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}

    const char* c_str() const { return pString ? pString : ""; }
    unsigned int length() const { return sLen == 0xffff ? (unsigned int)strlen(pString) : sLen; }

    char Buffer[N];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace FilePathUtilities {
bool FUN_141b458a0(const char* apPath, BSStaticStringT<260>& arPath, BSStaticStringT<260>& arExt);
}

// The data folder prefix stripped from voice file paths, and the lip file extension.
extern const char* DAT_143792c40;
extern const char* DAT_143792c48;
// The talk retry limit and the retry delays.
extern int DAT_14372c570;
extern float DAT_14372c558;
extern const float DAT_142c4b1f0;

class IAnimationGraphManagerHolder
{
public:
    bool GetGraphVariableBool(int aeVariable, bool& abValue)
    {
        typedef bool (*Fn)(IAnimationGraphManagerHolder*, int, bool&);
        return (*(Fn*)(*(char**)this + 0x88))(this, aeVariable, abValue);
    }

    void* pVTable;
};

class Actor
{
public:
    bool PlayTalkIdle(TESIdleForm* apResponseSpeakerIdle, const char* arSoundFile);
    bool IsTalkingToPlayer()
    {
        typedef bool (*Fn)(Actor*);
        return (*(Fn*)(*(char**)this + 0x270))(this);
    }

    void* pVTable;
    unsigned char pad08[0x40];
    IAnimationGraphManagerHolder AnimGraphHolder;
    unsigned char pad50[0x2b0];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d93cd0
bool Actor::PlayTalkIdle(TESIdleForm* apResponseSpeakerIdle, const char* arSoundFile)
{
    bool bResult = false;
    if (!pCurrentProcess->FUN_140e6fb00()) {
        pCurrentProcess->SetPickNewIdle(true);
        const unsigned int* pHandle = pCurrentProcess->FUN_140e45db0(3).GetBits();
        NiPointer<TESObjectREFR> ptarget;
        FUN_14000ac90(pHandle, ptarget);
        TESIdleForm* pTalkIdle = pCurrentProcess->GetTalkIdle();
        if (!apResponseSpeakerIdle) {
            if (pTalkIdle && arSoundFile && *arSoundFile) {
                if (!PowerArmor::QActorInPowerArmor(*this)) {
                    const char* pFile = BSstristr(arSoundFile, DAT_143792c40);
                    if (pFile && pFile == arSoundFile)
                        arSoundFile += strlen(DAT_143792c40);
                    BSStaticStringT<260> filePath;
                    BSStaticStringT<260> fileExt;
                    if (FilePathUtilities::FUN_141b458a0(arSoundFile, filePath, fileExt)) {
                        char panimationFilename[260] = { 0 };
                        strcpy_s(panimationFilename, 260, filePath.c_str());
                        if (filePath.length() + strlen(DAT_143792c48) < 260) {
                            strcat_s(panimationFilename, 260, DAT_143792c48);
                            pTalkIdle->AnimFileName = BSFixedString(panimationFilename);
                            pTalkIdle->AnimEventName = BSFixedString("dyn_Talk");
                            bool bflavoreplaying = false;
                            AnimGraphHolder.GetGraphVariableBool(0x1c, bflavoreplaying);
                            if (!pCurrentProcess->FUN_140e35510(*this, 0x53, pTalkIdle, true, ptarget)) {
                                if (pCurrentProcess->GetPickNewIdle() && !bflavoreplaying)
                                    pCurrentProcess->FUN_140e35510(*this, 0x53, 0, true, ptarget);
                                int iLimit = DAT_14372c570;
                                if (pCurrentProcess->GetTryTalkAmount() <= iLimit)
                                    pCurrentProcess->SetTryTalkTimer(DAT_14372c558);
                                else
                                    pCurrentProcess->SetTryTalkTimer(DAT_142c4b1f0);
                                pCurrentProcess->FUN_140e39150(true);
                            } else {
                                bResult = true;
                            }
                        }
                    }
                } else {
                    pCurrentProcess->FUN_140e35510(*this, 0x53, pTalkIdle, true, ptarget);
                }
            }
        } else {
            pCurrentProcess->FUN_140e35510(*this, 0x53, apResponseSpeakerIdle, true, ptarget);
            if (!IsTalkingToPlayer())
                pCurrentProcess->SetPlayingPCap(false);
        }
    }
    pCurrentProcess->FUN_140e39110(bResult);
    return bResult;
}
}   // namespace f4m_140d93cd0
