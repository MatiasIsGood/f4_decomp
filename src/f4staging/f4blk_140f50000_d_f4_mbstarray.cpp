// src/f4staging/f4blk_140f50000_d_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140f5d220
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f5d220 {
#define BSTARRAY_SPECIAL_MEMBERS

struct Actor;
struct DetectionState;
struct DetectionListener;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&ms_uiObjects)); }
    virtual ~NiRefObject();
protected:
    virtual void DeleteThis();
public:
    static unsigned int ms_uiObjects;
    unsigned int m_uiRefCount;
    unsigned char pad_000c[4];
};

struct ActorHandle {
    unsigned int iBits;
    ActorHandle() : iBits(0) {}
};

template <class T>
struct NiPointer {
    T* ptr;
    NiPointer() : ptr(0) {}
};

struct ActorKnowledgeLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    ActorKnowledgeLock() : owningThread(0), lockCount(0) {}
};

enum FIGHT_REACTION {
    FIGHT_REACTION_NEUTRAL = 4
};

typedef float AITimeStamp;

class DetectionListenerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class ActorKnowledge : public NiRefObject {
public:
    ActorKnowledge();
    virtual ~ActorKnowledge();

    ActorHandle hOwner;
    ActorHandle hTarget;
    FIGHT_REACTION eFactionFightReaction;
    AITimeStamp fShouldAttackTargetTimeStamp;
    float fDamagePerSecond;
    NiPointer<DetectionState> spDetectionState;
    DetectionListenerArray ListenerArray;
    int iFlags;
    AITimeStamp fDetectionQueuedTimeStamp;
    ActorKnowledgeLock Lock;
};

// src: PC_PDB_2019 0x140f5d220
ActorKnowledge::ActorKnowledge()
    : hOwner()
    , hTarget()
    , eFactionFightReaction(FIGHT_REACTION_NEUTRAL)
    , fShouldAttackTargetTimeStamp(-FLT_MAX)
    , fDamagePerSecond(-FLT_MAX)
    , spDetectionState()
    , ListenerArray()
    , iFlags(0)
    , fDetectionQueuedTimeStamp(-FLT_MAX)
    , Lock()
{
}
}   // namespace f4m_140f5d220
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f5d2b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f5d2b0 {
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

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

extern long DAT_145c08e70;   // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    long m_uiRefCount;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

class Actor;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }
    Handle kHandle;
};

extern const BSPointerHandle<Actor> DAT_1438cce04;   // the null handle

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class Actor
{
public:
    char cUnk00[0x28];
    unsigned int uiRefCount;   // +0x28: BSHandleRefObject's count, the handle index above its low ten bits
};

// A handle for an object: the null handle for an object that is being destroyed (no references left).
inline BSPointerHandle<Actor> MakeActorHandle(Actor* apActor)
{
    if (apActor && !(apActor->uiRefCount & 0x3FF))
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

struct ActorKnowledgeEntry;

class ActorKnowledge : public NiRefObject
{
public:
    ActorKnowledge(Actor* apActor, Actor* apTarget);

    BSPointerHandle<Actor> hActor;          // +0x10
    BSPointerHandle<Actor> hTarget;         // +0x14
    unsigned int uiUnk18;
    float fUnk1C;
    float fUnk20;
    void* pUnk28;
    BSTArray<ActorKnowledgeEntry*, BSTArrayHeapAllocator> kEntries;   // +0x30
    unsigned int uiUnk48;
    float fUnk4C;
    InitializedSpinLock kLock;              // +0x50
};

// src: PC_PDB_2019 0x140f5d2b0
ActorKnowledge::ActorKnowledge(Actor* apActor, Actor* apTarget) :
    uiUnk18(4),
    fUnk1C(-FLT_MAX),
    fUnk20(-FLT_MAX),
    pUnk28(0),
    uiUnk48(0),
    fUnk4C(-FLT_MAX)
{
    hActor = MakeActorHandle(apActor);
    hTarget = MakeActorHandle(apTarget);
}
}   // namespace f4m_140f5d2b0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
