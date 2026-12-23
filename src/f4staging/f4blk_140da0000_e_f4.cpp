// src/f4staging/f4blk_140da0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140dae080
namespace f4m_140dae080 {
class NiAVObject;
class Actor;
class TESObjectREFR;
class TESNPC;
class AIProcess;
class TaskQueueInterface;

extern char DAT_1436e408c[];                 // empty BSTScatterTable sentinel
extern Actor* DAT_145aa4388;                 // PlayerCharacter singleton
extern TaskQueueInterface* DAT_145ac64f0;    // TaskQueueInterface singleton

// src: PC_PDB_2019 (class name). Typed wrapper over BSUntypedPointerHandle<21, 5>.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (template names). Reasoned layout for the empty scatter table constructed here.
struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits;

template <class Traits>
class BSTScatterTableBase {
protected:
    BSTScatterTableBase()
        : uiCapacity(0)
        , uiFree(0)
        , uiLastFree(0)
        , pSentinel(DAT_1436e408c)
        , pEntries(nullptr)
    {}

    ~BSTScatterTableBase();

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const void* pSentinel;
    void* pAllocator;
    void* pEntries;
};

struct BSTDefaultScatterTable;

struct BSTHashMapPadBase {
    uint64_t uiUnk00;
};

// src: PC_PDB_2019 (class name).
template <class K, class V, class Table = BSTDefaultScatterTable>
class BSTHashMap
    : public BSTHashMapPadBase
    , public BSTScatterTableBase<
        BSTScatterTableTraits<
            K,
            V,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<K>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >,
            8> > {
public:
    BSTHashMap() {}
};

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap;

// src: PC_PDB_2019 (class and member names).
class AIProcess {
public:
    BoneScaleMap* GetBoneScaleMap(Actor& arActor, bool abUseFaceGen, NiAVObject* apRoot) const;
};

// src: PC_PDB_2019 (class and member names).
class TESObjectREFR {
public:
    virtual void VirtualFunction000();
    ObjectRefHandle GetHandle();
};

// src: PC_PDB_2019 (class and member names).
class TESNPC {
public:
    void ScaleSkinBones(ObjectRefHandle ahRef, NiAVObject* apRoot, const BoneScaleMap* apScaleMap, bool abFirstPerson) const;
};

// src: PC_PDB_2019 (class and member names).
class TaskQueueInterface {
public:
    void QueueClothScaleSkinBones(NiAVObject& arRoot, Actor& arActor);
};

// src: PC_PDB_2019 (class and member names). Only the virtual slots and fields used here are named.
class Actor : public TESObjectREFR {
public:
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void VirtualFunction045();
    virtual void VirtualFunction046();
    virtual void VirtualFunction047();
    virtual void VirtualFunction048();
    virtual void VirtualFunction049();
    virtual void VirtualFunction050();
    virtual void VirtualFunction051();
    virtual void VirtualFunction052();
    virtual void VirtualFunction053();
    virtual void VirtualFunction054();
    virtual void VirtualFunction055();
    virtual void VirtualFunction056();
    virtual void VirtualFunction057();
    virtual void VirtualFunction058();
    virtual void VirtualFunction059();
    virtual void VirtualFunction060();
    virtual void VirtualFunction061();
    virtual void VirtualFunction062();
    virtual void VirtualFunction063();
    virtual void VirtualFunction064();
    virtual void VirtualFunction065();
    virtual void VirtualFunction066();
    virtual void VirtualFunction067();
    virtual void VirtualFunction068();
    virtual void VirtualFunction069();
    virtual void VirtualFunction070();
    virtual void VirtualFunction071();
    virtual void VirtualFunction072();
    virtual void VirtualFunction073();
    virtual void VirtualFunction074();
    virtual void VirtualFunction075();
    virtual void VirtualFunction076();
    virtual void VirtualFunction077();
    virtual void VirtualFunction078();
    virtual void VirtualFunction079();
    virtual void VirtualFunction080();
    virtual void VirtualFunction081();
    virtual void VirtualFunction082();
    virtual void VirtualFunction083();
    virtual void VirtualFunction084();
    virtual void VirtualFunction085();
    virtual void VirtualFunction086();
    virtual void VirtualFunction087();
    virtual void VirtualFunction088();
    virtual void VirtualFunction089();
    virtual void VirtualFunction090();
    virtual void VirtualFunction091();
    virtual void VirtualFunction092();
    virtual void VirtualFunction093();
    virtual void VirtualFunction094();
    virtual void VirtualFunction095();
    virtual void VirtualFunction096();
    virtual void VirtualFunction097();
    virtual void VirtualFunction098();
    virtual void VirtualFunction099();
    virtual void VirtualFunction100();
    virtual void VirtualFunction101();
    virtual void VirtualFunction102();
    virtual void VirtualFunction103();
    virtual void VirtualFunction104();
    virtual void VirtualFunction105();
    virtual void VirtualFunction106();
    virtual void VirtualFunction107();
    virtual void VirtualFunction108();
    virtual void VirtualFunction109();
    virtual void VirtualFunction110();
    virtual void VirtualFunction111();
    virtual void VirtualFunction112();
    virtual void VirtualFunction113();
    virtual void VirtualFunction114();
    virtual void VirtualFunction115();
    virtual void VirtualFunction116();
    virtual void VirtualFunction117();
    virtual void VirtualFunction118();
    virtual void VirtualFunction119();
    virtual void VirtualFunction120();
    virtual void VirtualFunction121();
    virtual void VirtualFunction122();
    virtual void VirtualFunction123();
    virtual void VirtualFunction124();
    virtual void VirtualFunction125();
    virtual void VirtualFunction126();
    virtual void VirtualFunction127();
    virtual void VirtualFunction128();
    virtual void VirtualFunction129();
    virtual void VirtualFunction130();
    virtual void VirtualFunction131();
    virtual void VirtualFunction132();
    virtual void VirtualFunction133();
    virtual void VirtualFunction134();
    virtual void VirtualFunction135();
    virtual void VirtualFunction136();
    virtual void VirtualFunction137();
    virtual void VirtualFunction138();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;

    void ScaleSkinBones(NiAVObject* apRoot, const BoneScaleMap* apScaleMap);

    uint8_t pad08[0xd8];
    TESNPC* pBaseObject;         // 0xe0
    uint8_t padE8[0x218];
    AIProcess* pCurrentProcess;  // 0x300
};

void Actor::ScaleSkinBones(NiAVObject* apRoot, const BoneScaleMap* apScaleMap)
{
    Actor* pActor = this;
    const BoneScaleMap* pScaleMap = apScaleMap
        ? apScaleMap
        : (pActor->pCurrentProcess ? pActor->pCurrentProcess->GetBoneScaleMap(*pActor, true, nullptr) : nullptr);

    if (pScaleMap) {
        if (apRoot) {
            TESNPC* pNPC = pActor->pBaseObject;
            pNPC->ScaleSkinBones(pActor->GetHandle(), apRoot, pScaleMap, false);
            DAT_145ac64f0->QueueClothScaleSkinBones(*apRoot, *pActor);
        } else if (pActor == DAT_145aa4388) {
            NiAVObject* pThirdPerson = pActor->Get3D(false);
            TESNPC* pNPC = pActor->pBaseObject;
            pNPC->ScaleSkinBones(pActor->GetHandle(), pThirdPerson, pScaleMap, false);
            if (pThirdPerson) {
                DAT_145ac64f0->QueueClothScaleSkinBones(*pThirdPerson, *pActor);
            }

            // First-person skeleton uses an empty scale map so body bone scales do not distort first-person arms.
            BoneScaleMap kEmptyScaleMap;
            NiAVObject* pFirstPerson = pActor->Get3D(true);
            pNPC = pActor->pBaseObject;
            pNPC->ScaleSkinBones(pActor->GetHandle(), pFirstPerson, &kEmptyScaleMap, true);
            if (pFirstPerson) {
                DAT_145ac64f0->QueueClothScaleSkinBones(*pFirstPerson, *pActor);
            }
        } else {
            NiAVObject* p3D = pActor->Get3D();
            TESNPC* pNPC = pActor->pBaseObject;
            pNPC->ScaleSkinBones(pActor->GetHandle(), p3D, pScaleMap, false);
            if (p3D) {
                DAT_145ac64f0->QueueClothScaleSkinBones(*p3D, *pActor);
            }
        }
    }
}
}   // namespace f4m_140dae080

// @f4 0x140dae240
namespace f4m_140dae240 {
// src: PC_PDB_2019 0x140dae240
// Sets the actor's pathfinding goal from a pathing location.

class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;

// The pathing cell of a location; the game's concrete cells extend it.
class PathingCell
{
public:
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetCell() const;
};

class BSPathingCell : public PathingCell
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// A point together with the pathing cell it was resolved against.
class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location; // 0x00
};

class ActorMover
{
public:
    bool SetGoal(const NiPoint3& aLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace,
        float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes);
};

class Actor
{
public:
    ActorMover* GetCurrentActorMover() const;
    bool SetPathfindingGoal(BSPathingLocation& aGoalLocation, float afTargetRadius,
        BSPathingAvoidNodeArray* apAvoidNodes);
};

// Selects the thread's memory context for the duration of a scope and puts the
// previous one back when the scope ends.
struct ThreadMemoryContextScope
{
    explicit ThreadMemoryContextScope(uint32_t aContext) : m_savedContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aContext;
    }
    ~ThreadMemoryContextScope() { DAT_146a8c9c0 = m_savedContext; }

    uint32_t m_savedContext;
};

bool Actor::SetPathfindingGoal(BSPathingLocation& aGoalLocation, float afTargetRadius,
    BSPathingAvoidNodeArray* apAvoidNodes)
{
    ThreadMemoryContextScope l_contextScope(0x4a);

    BSPathingCell* l_pCell = aGoalLocation.GetCell().pPtr;
    TESWorldSpace* l_pWorldSpace = l_pCell->GetWorldSpace();
    TESObjectCELL* l_pCellObj = l_pCell->GetCell();
    return GetCurrentActorMover()->SetGoal(aGoalLocation.Location, l_pCellObj, l_pWorldSpace,
        afTargetRadius, apAvoidNodes);
}
}   // namespace f4m_140dae240

// @f4 0x140dae310
namespace f4m_140dae310 {
// addr: 0x140dae310
// src: reasoned; PC_PDB_2019 0x140dae310 (Actor::SetPathfindingGoal)

extern __declspec(thread) unsigned int DAT_146a8c9c0;

struct Scope140dae310
{
    Scope140dae310(unsigned int c) : saved(DAT_146a8c9c0) /* enter */ { DAT_146a8c9c0 = c; }
    ~Scope140dae310() /* leave */ { DAT_146a8c9c0 = saved; }
    unsigned int saved;
};

struct AvoidArray140dae310
{
    char Array[0x18];
    volatile long iRefCount;
};

struct Request140dae310
{
    char Unk00[0x98];
    AvoidArray140dae310* spAvoidNodeArray;
};

struct Ref140dae310
{
    Request140dae310* pPtr;
};

struct Mover140dae310;
struct Ref140dae310;
bool FUN_1406d84d0(AvoidArray140dae310* p);

struct Actor140dae310
{
    char Unk000[0x300];
    void* pCurrentProcess;
};

Mover140dae310* FUN_140dadfb0(Actor140dae310* self);
bool FUN_140f1ed70(Mover140dae310* mover, const Ref140dae310& req);

bool FUN_140dae310(Actor140dae310* self, const Ref140dae310& aspPathingRequest)
{
    Scope140dae310 scope(0x4a);
    if (aspPathingRequest.pPtr && self->pCurrentProcess)
    {
        AvoidArray140dae310* p = aspPathingRequest.pPtr->spAvoidNodeArray;
        if (p)
            _InterlockedIncrement(&p->iRefCount);
        Request140dae310* req = aspPathingRequest.pPtr;
        AvoidArray140dae310* old = req->spAvoidNodeArray;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->iRefCount);
            req->spAvoidNodeArray = p;
            if (old)
                FUN_1406d84d0(old);
        }
        if (p)
            FUN_1406d84d0(p);
    }
    return FUN_140f1ed70(FUN_140dadfb0(self), aspPathingRequest);
}
}   // namespace f4m_140dae310

// @f4 0x140dae740
namespace f4m_140dae740 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void Deallocate(void* memory, bool aligned);

    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

enum MEM_CONTEXT { kPathingContext = 0x4a };

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* object) { object->IncRefCount(); }
    template <class T> static void Release(T* object) { object->DecRefCount(); }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& other)
    {
        T* object = other.pointer;
        if (object)
            Policy::Acquire(object);
        pointer = object;
    }
    ~BSTSmartPointer()
    {
        if (pointer)
            Policy::Release(pointer);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pointer;
        if (previous != other.pointer) {
            if (other.pointer)
                Policy::Acquire(other.pointer);
            pointer = other.pointer;
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator>
class BSTArrayRefCounted : public Allocator, public BSTArrayBase {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount();

private:
    uint32_t arrayPadding;
    long refCount;
};

class BSPathingAvoidNode;
class BSPathingRestrictions {
public:
    typedef BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> AvoidNodes;
    BSTSmartPointer<AvoidNodes> GetAvoidNodes() const { return avoidNodes; }
    void SetAvoidNodes(const BSTSmartPointer<AvoidNodes>& nodes) { avoidNodes = nodes; }

private:
    BSTSmartPointer<AvoidNodes> avoidNodes;
};

class BSPathingRequest {
public:
    BSPathingRestrictions& GetRestrictions() { return restrictions; }

private:
    char beforeRestrictions[0x98];
    BSPathingRestrictions restrictions;
};

class BSPathingSolution {
public:
    ~BSPathingSolution();
    void SpliceStart(float progress, const BSTSmartPointer<BSPathingSolution>& oldSolution, bool keepStart);
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~BSPathingSolution();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }

private:
    long refCount;
};

class BSFixedString;
extern "C" const BSFixedString DAT_1465948e0;

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

class IMovementQueryPathFollowing : public IMovementInterface {
public:
    virtual bool IsFinished() const = 0;
    virtual void Slot02() const = 0;
    virtual float GetPathProgress() const = 0;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(const BSFixedString&, IMovementInterface*);
    virtual IMovementInterface* GetMutableInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class ActorMover {
public:
    bool GetCurrentSolution(BSTSmartPointer<BSPathingSolution>& solution) const;
    bool SetRequestAndPath(const BSTSmartPointer<BSPathingRequest>& request,
                           const BSTSmartPointer<BSPathingSolution>& solution);
};

class AIProcess;
class Actor {
public:
    bool SetPathfindingRequestAndPath(const BSTSmartPointer<BSPathingRequest>& request,
                                      BSTSmartPointer<BSPathingSolution>& solution, bool spliceStart);
    ActorMover* GetCurrentActorMover() const;

private:
    char beforeProcess[0x300];
    AIProcess* currentProcess;
    char beforeMovementController[0x318 - 0x308];
    const IMovementControllerRegisterInterface* movementController;
};

// src: PC_PDB_2019 0x140dae740
bool Actor::SetPathfindingRequestAndPath(const BSTSmartPointer<BSPathingRequest>& request,
                                        BSTSmartPointer<BSPathingSolution>& solution, bool spliceStart)
{
    AutoMemContext context(kPathingContext);
    if (request && solution && currentProcess)
        request->GetRestrictions().SetAvoidNodes(request->GetRestrictions().GetAvoidNodes());

    if (spliceStart) {
        BSTSmartPointer<BSPathingSolution> oldSolution;
        if (GetCurrentActorMover()->GetCurrentSolution(oldSolution) && movementController) {
            const IMovementQueryPathFollowing* path =
                static_cast<const IMovementQueryPathFollowing*>(movementController->GetInterface(DAT_1465948e0));
            if (path)
                solution->SpliceStart(path->GetPathProgress(), oldSolution, false);
        }
    }
    return GetCurrentActorMover()->SetRequestAndPath(request, solution);
}
}   // namespace f4m_140dae740
