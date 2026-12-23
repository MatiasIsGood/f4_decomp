// src/f4staging/f4blk_141610000_b_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>
#include "hkPlanarPrelude.h"

// @f4 0x14161b790
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14161b790 {
#define BSTARRAY_SPECIAL_MEMBERS

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The allocator of a BSTSmallArray: the items live in the local buffer while the top bit of the capacity is set.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    unsigned int uiCapacity;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[SIZE];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Event>
class BSTEventSink;

// src: modding community (member names)
template <class Event>
class BSTEventSource
{
public:
    BSTEventSource() : lock(), notifying(false) {}

    InitializedSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};

class BSIRagdollDriver
{
public:
    virtual ~BSIRagdollDriver();
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}

    T* m_pObject;
};

class BSFixedString
{
public:
    BSFixedString();

    const char* pString;
};

// Havok's character instance (0xD8 bytes); only its constructor is used here.
class hkbCharacter
{
public:
    hkbCharacter();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
};

class BSAnimationDBData;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
class BSMovementDataChangedEvent;
class BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BSFlattenedBoneRef;
class BShkNonTransformController;
class BSBoneLODSetting;
class hkbEventPayload : public hkReferencedObject
{
};

class hkbBehaviorGraph : public hkReferencedObject
{
};

class hkbGeneratorOutput;
class NiAVObject;
class BShkbAnimationGraphSwapData;
class bhkWorld;

namespace BShkbHkxDB
{
    struct DBTraits;
    struct ProjectDBData;
}

namespace BSResource
{
    template <class T_TRAITS>
    class EntryDB;

    template <class T_TRAITS, class T_DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T_DATA, class T_ARGS>
    class Entry;

    template <class T_ENTRY, class T_DB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}

        T_ENTRY* pEntry;
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> AnimationDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, AnimationDB>::CArgs> AnimationDBEntry;

class BShkbAnimationGraph : public BSIntrusiveRefCounted,
                            public BSIRagdollDriver,
                            public BSTEventSource<BSActiveGraphIfInactiveEvent>,
                            public BSTEventSource<BSAnimationGraphEvent>,
                            public BSTEventSource<BSMovementDataChangedEvent>,
                            public BSTEventSource<BSSubGraphActivationUpdate>,
                            public BSTEventSource<BSTransformDeltaEvent>
{
public:
    struct PushediStateInfo
    {
        void* unk00;
        void* unk08;
    };

    struct PushedSpeedContourInfo
    {
        void* unk00;
        void* unk08;
        void* unk10;
    };

    BShkbAnimationGraph(unsigned __int64 auiHolderID, bool abSetupBoneLOD);
    virtual ~BShkbAnimationGraph();

    hkbCharacter CharacterInstance;
    BSTArray<BSFlattenedBoneRef> BoneMappingA;
    BSTArray<BShkNonTransformController*> NonTransControllerA;
    BSTArray<BSBoneLODSetting> BoneLODA;
    BSTSmallArray<hkRefPtr<hkbEventPayload>, 1> LoadedEventPayloadA;
    BSTSmallArray<BSTTuple<int, PushediStateInfo>, 1> iStateQueueA;
    BSTSmallArray<PushedSpeedContourInfo, 1> SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    InitializedSpinLock SwapDataLock;
    BSFixedString ProjectName;
    BSResource::RHandleType<AnimationDBEntry, AnimationDB> ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
    unsigned __int64 uiHolderID;
    NiPointer<NiAVObject> spSkeletonRoot;
    hkbGeneratorOutput* pOutput;
    hkbGeneratorOutput* pLastOutput;
    BShkbAnimationGraphSwapData* pSwapData;
    float fTimestep;
    float fCurrentOutputWeight;
    float fPreviousOutputWeight;
    bhkWorld* pPhysicsWorld;
    unsigned short usNumBones;
    bool bDirtyNonTransTargets;
    bool bIsInLoad;
    bool bIsInActivate;
    bool bUpdate;
    bool bGenerate;
    bool bUseBoneLOD;
    bool bControlsGamebryoAnimation;
    bool bFootIKEnabled;
    bool bQueuedRelinkGlobalTransitions;
};

// src: PC_PDB_2019 0x14161b790
BShkbAnimationGraph::BShkbAnimationGraph(unsigned __int64 auiHolderID, bool abSetupBoneLOD)
    : SwapDataLock(),
      pProjectDBData(0),
      uiHolderID(auiHolderID),
      pOutput(0),
      pLastOutput(0),
      pSwapData(0),
      fTimestep(0.0f),
      fCurrentOutputWeight(0.0f),
      fPreviousOutputWeight(0.0f),
      pPhysicsWorld(0),
      usNumBones(0),
      bDirtyNonTransTargets(false),
      bIsInLoad(false),
      bIsInActivate(false),
      bUpdate(false),
      bGenerate(false),
      bUseBoneLOD(abSetupBoneLOD),
      bControlsGamebryoAnimation(false),
      bFootIKEnabled(false),
      bQueuedRelinkGlobalTransitions(false)
{
    for (int i = 0; i < 2; ++i)
        fInterpolationTimeOffsetA[i] = -FLT_MAX;
}
}   // namespace f4m_14161b790
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
